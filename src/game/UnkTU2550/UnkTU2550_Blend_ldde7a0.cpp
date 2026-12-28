// Unit 2550: per-frame update of the object that dims a render value: it starts when the sub-area, the value or
// the player's position changes, blends between its two levels with a timer, and hands the scaled result to the
// render manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2550.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkRenderTimer_dde7a0 {
    u8 pad_0x0[0x88];
    f32 elapsed;  // 0x88
};

f32 fn_710021a0e8(UnkRenderManager* self);
u32 fn_71002197f4(UnkRenderManager* self);
UnkRenderTimer_dde7a0* fn_71002197fc(UnkRenderManager* self, s32 index);
void fn_710021a0c4(UnkRenderManager* self, f32 value);

struct UnkSubarea_dde7a0 {
    CStrId name;
};

struct UnkSubareaManager_dde7a0 {
    u8 pad_0x0[0x3f0];
    UnkSubarea_dde7a0* current;  // 0x3f0

    const CStrId& CurrentName() { return current ? current->name : g_empty_str_id; }
};

static inline UnkSubareaManager_dde7a0* SubareaManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubareaManager_dde7a0*>(manager);
}

struct UnkGameObject_0x60 {
    Vector3 position;  // 0x0: the player's, last seen
    u8 pad_0xc[0x4];
    u64 subarea;             // 0x10: the key of the sub-area last seen
    f32 blend_time;          // 0x18
    f32 move_delay;          // 0x1c
    f32 subarea_delay;       // 0x20
    f32 to;                  // 0x24
    f32 from;                // 0x28
    f32 blend_left;          // 0x2c
    f32 level;               // 0x30
    f32 value;               // 0x34: the render manager's, last seen
    f32 active_level;        // 0x38
    f32 idle_level;          // 0x3c
    f32 move_delay_left;     // 0x40
    f32 subarea_delay_left;  // 0x44
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    f32 move_distance;  // 0x54
    u8 active;          // 0x58
    bool watches_move;  // 0x59
    bool enabled;       // 0x5a
    u8 pad_0x5b[0x5];

    void StartBlend(f32 level_) {
        blend_left = blend_time;
        to = level_;
        from = level;
    }
};
static_assert(sizeof(UnkGameObject_0x60) == 0x60, "layout");

static inline f32 Ratio(f32 part, f32 whole) {
    return whole > 0.0f ? part / whole : 0.0f;
}

void fn_7100dde7a0(UnkGameObject_0x60* self, f32 dt) {
    f32 value = fn_710021a0e8(g_unk_7101d47300);
    if (!self->enabled) {
        if (self->level < 1.0f) {
            self->active = 1;
            self->level = 1.0f;
            fn_710021a0c4(g_unk_7101d47300, value);
        }
    }
    if (!self->enabled)
        return;
    if (!fn_71002197f4(g_unk_7101d47300))
        return;
    if (!fn_7100defcec(g_unk_7101d47310))
        return;

    f32 active_rate = self->field_0x48;
    f32 length = self->field_0x50;
    f32 idle_rate = self->field_0x4c;
    f32 elapsed = fn_71002197fc(g_unk_7101d47300, 0)->elapsed;
    u64 subarea = SubareaManager()->CurrentName().data->Key();

    bool subarea_changed = self->subarea != subarea;
    if (subarea_changed)
        self->subarea_delay_left = self->subarea_delay;
    u8 was_active = self->active;
    if (subarea_changed || fabsf(self->value - value) > 0.1f)
        self->active = 1;
    if (self->move_delay_left <= 0.0f)
        self->watches_move = true;

    Vector3 position = *static_cast<const Vector3*>(fn_71010e537c(fn_7100defcec(g_unk_7101d47310)));
    f32 dx = self->position.x - position.x;
    f32 dy = self->position.y - position.y;
    f32 dz = self->position.z - position.z;
    f32 distance = sqrtf(dx * dx + dy * dy + dz * dz);
    self->position = position;
    if (self->watches_move && distance > self->move_distance)
        self->active = 1;

    bool idle = self->active == 0;
    if (was_active != 1 && !idle) {
        self->StartBlend(self->active_level);
        elapsed = 0.0f;
        self->watches_move = false;
        self->move_delay_left = self->move_delay;
    }
    self->value = value;
    self->subarea = subarea;

    if (!idle) {
        if (elapsed > active_rate * length) {
            if (self->subarea_delay_left < 0.0f) {
                self->StartBlend(self->idle_level);
                self->move_delay_left = self->move_delay;
                self->active = 0;
            } else {
                self->subarea_delay_left -= dt;
            }
        }
    } else if (elapsed < length * idle_rate && self->blend_left < 0.0f) {
        self->move_delay_left -= dt;
    } else {
        self->move_delay_left = self->move_delay;
    }

    if (self->blend_left >= 0.0f) {
        self->blend_left -= dt;
        f32 t = Ratio(fmaxf(self->blend_left, 0.0f), self->blend_time);
        self->level = self->from * t + self->to * (1.0f - t);
    }
    fn_710021a0c4(g_unk_7101d47300, value * self->level);
}
