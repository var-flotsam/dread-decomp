// build-flags: debug-info
// CDoorLifeComponent's unit (tools/tu_map.py unit 1376): blends the door's slot colour towards the colour at
// +0x6e8, brightened by the target level, over a time from the level difference and speed (at once when zero).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "game/UnkSlots.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU253.h"
#include "game/UnkTU39.h"
#include "game/UnkV4_b47.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector4D;

struct UnkDoorModel_l8d0c24 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;  // 0x138
};

struct UnkDoorRender_l8d0c24 {
    u8 pad_0x0[0x50];
    UnkDoorModel_l8d0c24* model;  // 0x50
};

struct UnkDoorActor_l8d0c24 {
    u8 pad_0x0[0x228];
    UnkDoorRender_l8d0c24* render;  // 0x228
};

struct UnkDoorState_l8d0c24 {
    u8 pad_0x0[0x10];
    u32 id;
};

struct UnkDoorLife_l8d0c24 {
    u8 pad_0x0[0x30];
    UnkDoorActor_l8d0c24* actor;  // 0x30
    u8 pad_0x38[0x430 - 0x38];
    UnkDoorState_l8d0c24* current;  // 0x430
    u8 pad_0x438[0x63c - 0x438];
    f32 timer;  // 0x63c
    f32 level;  // 0x640
    u8 pad_0x644[0x6e8 - 0x644];
    CColor4F colour;  // 0x6e8
    u8 pad_0x6f8[0xa10 - 0x6f8];
    u32 slot;  // 0xa10

    void SetLevel(f32 target, f32 time) {
        level = target;
        if (target > 0.0f)
            timer = time;
    }
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d0c24, colour) == 0x6e8, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d0c24, slot) == 0xa10, "layout");

inline UnkV4_b47 operator*(const UnkV4_b47& a, f32 s) { return fn_7100030830(&a, s); }

// `from` at t < 0, 1 at t >= 1, the linear blend in between.
inline f32 Brighten_l8d0c24(f32 from, f32 t) {
    if (t >= 1.0f)
        return 1.0f;
    if (t < 0.0f)
        return from;
    return t + (1.0f - t) * from;
}

// Whether state 3 is current already and a level is asked for at once.
inline bool Stays_l8d0c24(const UnkDoorLife_l8d0c24* self, f32 target, f32 speed) {
    return self->current && self->current->id == 3 && target != 0.0f && speed == 0.0f;
}

void fn_71008d0c24(UnkDoorLifeA5_b61* door, f32 target, f32 speed) {
    UnkDoorLife_l8d0c24* self = reinterpret_cast<UnkDoorLife_l8d0c24*>(door);
    if (Stays_l8d0c24(self, target, speed))
        return;
    UnkDoorModel_l8d0c24* model = self->actor->render->model;
    CColor4F colour(1.0f, 1.0f, 1.0f, 1.0f);
    if (model->slots->info->count <= self->slot)
        return;
    fn_71001c287c(model->slots, self->slot, 0, reinterpret_cast<CVector4D*>(&colour), 1);
    f32 span = fabsf(target - colour.a) * speed;
    f32 time = span * span;
    colour = self->colour;

    f32 capped = !(target >= 1.0f) ? target : 1.0f;
    f32 above = (capped - 0.5f) * 2.0f;
    const bool over_half = !(target <= 0.5f);
    f32 bright = over_half ? above : 0.0f;
    UnkV4_b47 scaled = reinterpret_cast<const UnkV4_b47&>(colour) * Brighten_l8d0c24(0.75f, bright);
    colour = reinterpret_cast<const CColor4F&>(scaled);
    colour.a = target <= 0.0f ? 0.0f : target;

    const u32 slot = self->slot;
    UnkSlots* slots = model->slots;
    if (time > 0.0f) {
        fn_71001c2ec0(slots, slot, 0, reinterpret_cast<CVector4D*>(&colour), time, 1);
        self->SetLevel(target, time);
    } else {
        fn_71001c2764(slots, slot, 0, reinterpret_cast<const CVector4D*>(&colour), 1, true);
        if (speed > 0.0f)
            self->SetLevel(target, 0.001f);
    }
}
