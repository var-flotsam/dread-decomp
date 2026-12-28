// CRinkaUnitComponent (tools/tu_map.py unit 981): advances the preparation timer, tints the model from white
// towards a bright colour as it goes, and once the tunable's fPreparationTime has passed asks the state
// machine for state 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "game/CRinkaUnitComponent.h"
#include "game/UnkSlots.h"
#include "game/UnkSmMachine_b61.h"
#include "game/UnkSmState_b61.h"
#include "game/UnkTU253.h"
#include "game/UnkTU39.h"
#include "game/UnkV4_b47.h"
#include "reflected/CCharClassRinkaUnitComponent/CTunableCharClassRinkaUnitComponent.h"
#include "types.h"

extern CCharClassRinkaUnitComponent::CTunableCharClassRinkaUnitComponent g_tunable_char_class_rinka_unit_component;

struct UnkRinkaModel_l6604a8 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;  // 0x138
};

struct UnkRinkaRender_l6604a8 {
    u8 pad_0x0[0x50];
    UnkRinkaModel_l6604a8* model;  // 0x50
};

struct UnkRinkaActor_l6604a8 {
    u8 pad_0x0[0x228];
    UnkRinkaRender_l6604a8* render;  // 0x228
};

struct UnkRinkaUnit_l6604a8 {
    u8 pad_0x0[0x30];
    UnkRinkaActor_l6604a8* actor;  // 0x30
    u8 pad_0x38[0x170];
    UnkSmMachine_b61 machine;  // 0x1a8
    f32 timer;                 // 0x258
};
static_assert(__builtin_offsetof(UnkRinkaUnit_l6604a8, machine) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkRinkaUnit_l6604a8, timer) == 0x258, "layout");

static inline UnkV4_b47 operator*(const UnkV4_b47& a, f32 s) { return fn_7100030830(&a, s); }
static inline UnkV4_b47 operator+(const UnkV4_b47& a, const UnkV4_b47& b) { return AddVec4ClampedNonNegative(&a, &b); }

// `from` at t < 0, `to` at t >= 1, the clamped linear blend in between.
static inline UnkV4_b47 Blend_l6604a8(const UnkV4_b47& from, const UnkV4_b47& to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return from * (1.0f - t) + to * t;
}

// Switches to state `id` unless the machine is busy; `None` is the id meaning no state.
template <u32 None>
static inline void RequestState_l6604a8(UnkSmMachine_b61* self, u32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkSmState_b61* cur = self->current;
    if (!cur || cur->id != id) {
        if (UnkSmState_b61* next = base::FindState(self->states, id)) {
            if (cur) {
                cur->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : None);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = None;
}

void fn_71006604a8(UnkRinkaUnit_l6604a8* self, f32 dt) {
    self->timer += dt;
    UnkRinkaRender_l6604a8* render = self->actor->render;
    if (render && render->model) {
        base::color::CColor4F colour(1.0f, 1.0f, 1.0f, 1.0f);
        fn_71001c287c(render->model->slots, 0, 0, reinterpret_cast<base::math::CVector4D*>(&colour), 1);
        UnkV4_b47 blended = Blend_l6604a8(reinterpret_cast<const UnkV4_b47&>(colour), reinterpret_cast<const UnkV4_b47&>(g_unk_7101647634) * 10.0f, dt);
        colour = reinterpret_cast<const base::color::CColor4F&>(blended);
        fn_71001c2764(self->actor->render->model->slots, 0, 0, reinterpret_cast<base::math::CVector4D*>(&colour), 1,
                      true);
    }
    if (self->timer >= g_tunable_char_class_rinka_unit_component.fPreparationTime) {
        RequestState_l6604a8<4>(&self->machine, 3);
    }
}
