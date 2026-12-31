// CDredhedDiveAttack's unit (tools/tu_map.py): the attack's per-frame update. Runs the base update, steps the
// dive's states (2: turn to the target, 3: wait on the dive track, 4: close in) and blends a value into the
// owner's animation's property bag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../../src/game_s7/PropertyBagS7.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71726da330 __attribute__((visibility("hidden")));

struct UnkDredhedDiveAttackStart;
void fn_71004e4a38(UnkDredhedDiveAttackStart* self, u32 value);

struct UnkDredhedSend_b57;
void fn_71004e5c60(UnkDredhedSend_b57* self, u64 hash, const u32* value);

struct UnkDredhedDive_l4e5448;
bool fn_71004e58d4(UnkDredhedDive_l4e5448* self);
struct UnkDredhedDiveAttack_l4e59e0;
bool fn_71004e59e0(UnkDredhedDiveAttack_l4e59e0* self);

struct UnkDredhedAIComponent_l4e5448 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x5f8];
    u32 phase;  // 0x600
};

struct UnkDredhedAI_l4e5448 {
    u8 pad_0x0[0x121e];
    bool field_0x121e;
    u8 pad_0x121f[0x3f1];
    base::reflection::ReflectedObject* field_0x1610;
};
static_assert(__builtin_offsetof(UnkDredhedAI_l4e5448, field_0x1610) == 0x1610, "placeholder layout");

struct UnkDredhedSource_l4e5448 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkDredhedBagHolder_l4e5448 {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkDredhedDiveDef_l4e5448 {
    u8 pad_0x0[0xec];
    f32 blend_time;  // 0xec
};

inline f32 Sign_l4e5448(f32 x) { return (f32)((x > 0.0f) - (x < 0.0f)); }

// Whether `a` and `b` are at most `tolerance` apart.
inline bool IsNear_l4e5448(f32 a, f32 b, f32 tolerance) {
    bool above_low = a - tolerance <= b;
    bool below_high = a + tolerance >= b;
    return above_low && below_high;
}

struct UnkDredhedDiveState_l4e5448 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkDredhedDiveDef_l4e5448* def;  // 0x28
    u32 state;                       // 0x30
    u8 pad_0x34;
    bool keep_away;  // 0x35
    u8 pad_0x36[2];
    f32 timer;        // 0x38
    u32 blend_mode;   // 0x3c
    bool blending;    // 0x40
    u8 pad_0x41[3];
    f32 blend;       // 0x44
    f32 blend_time;  // 0x48
    u8 pad_0x4c[4];
    bool field_0x50;
    u8 pad_0x51[7];
    bool field_0x58;

    void SetState(u32 value) { fn_71004e4a38(reinterpret_cast<UnkDredhedDiveAttackStart*>(this), value); }

    bool IsFacingTarget() {
        f32 heading = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38)).m[2];
        f32 side = Sign_l4e5448(fn_7100d7c990(owner)->field_0x44 - owner->field_0x44);
        return IsNear_l4e5448(side, Sign_l4e5448(heading), 0.1f);
    }

    // Whether it may turn back for the target: always, unless told to keep away from a near one.
    bool CanTurnBack() {
        return !keep_away || !(fabsf(fn_7100d7c990(owner)->field_0x44 - owner->field_0x44) < 400.0f);
    }

    void SetBlendMode(u32 mode) {
        blend_mode = mode;
        blending = true;
        blend_time = 0.0f;
    }

    // Starts blending the value out when wanted and not barred, else back in, unless it already goes that way.
    void BlendOut(bool wanted, const bool& barred) {
        const u32 mode = blend_mode;
        bool out = wanted && !barred;
        if (out) {
            if (mode != 1)
                SetBlendMode(1);
        } else if (mode != 0) {
            SetBlendMode(0);
        }
    }
};

void fn_71004e5448(UnkDredhedDiveState_l4e5448* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    UnkDredhedAI_l4e5448* ai = static_cast<UnkDredhedAI_l4e5448*>(self->owner->field_0x240);
    void* animation = self->owner->field_0x220;
    self->timer -= dt;

    switch (self->state) {
    case 2:
        if (self->timer < 0.0f)
            self->SetState(3);
        if (!ai->field_0x121e) {
            self->SetState(8);
            return;
        }
        if (!self->IsFacingTarget()) {
            self->SetState(0);
            return;
        }
        if (fn_71004e58d4(reinterpret_cast<UnkDredhedDive_l4e5448*>(self))) {
            self->SetState(1);
            return;
        }
        break;
    case 3: {
        if (self->field_0x50)
            break;
        const u64 track = 0xf4061ff25a2163d6;
        if (!CAnimationComponent_FindTrackByNameHash(animation, track))
            break;
        f32 end = fn_710070d850(CAnimationComponent_FindTrackByNameHash(animation, track));
        f32 now = fn_710070d890(CAnimationComponent_FindTrackByNameHash(animation, track));
        if (end - now < self->def->blend_time + 0.05f)
            self->field_0x50 = true;
        UnkActor* target = fn_7100d7c990(self->owner);
        self->BlendOut(target->field_0x210, static_cast<UnkDredhedSource_l4e5448*>(target->field_0x1f0)->field_0xf9);
        break;
    }
    case 4: {
        UnkDredhedAIComponent_l4e5448* dredhed = nullptr;
        if (base::reflection::ReflectedObject* component =
                static_cast<UnkDredhedAI_l4e5448*>(self->owner->field_0x240)->field_0x1610) {
            if (fn_710009d50c(component->refl_GetDynamicClass(), fn_71004e6770()))
                dredhed = static_cast<UnkDredhedAIComponent_l4e5448*>(component);
        }
        if (dredhed && dredhed->phase == 1 && !self->IsFacingTarget() && self->CanTurnBack()) {
            self->field_0x58 = true;
            self->SetState(7);
            return;
        }
        f32 distance;
        fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(ai), &distance);
        f32 limit = dredhed && dredhed->phase == 1 ? 50.0f : 100.0f;
        if (distance < limit && !fn_710117b348(static_cast<UnkAnimationComponent*>(animation), fn_7100d2b3a8())) {
            if (dredhed && dredhed->phase == 1) {
                self->SetState(7);
                return;
            }
            self->state = 5;
            u32 value = 0;
            fn_71004e5c60(reinterpret_cast<UnkDredhedSend_b57*>(self), 0x317068fdf2cccc9d, &value);
            return;
        }
        if (fn_71004e59e0(reinterpret_cast<UnkDredhedDiveAttack_l4e59e0*>(self)))
            self->SetState(6);
        break;
    }
    }

    if (self->blending) {
        f32 elapsed = self->blend_time + dt;
        self->blend_time = elapsed;
        f32 duration = self->def->blend_time;
        if (elapsed >= duration) {
            elapsed = duration;
            self->blend_time = duration;
            self->blending = false;
        }
        if (void* holder = self->owner->field_0x220) {
            f32 to = self->blend_mode == 1 ? 0.0f : 1.0f;
            f32 from = self->blend;
            f32 ratio = elapsed / self->def->blend_time;
            f32 blend;
            if (ratio >= 1.0f) {
                blend = to;
            } else {
                if (ratio < 0.0f)
                    blend = from;
                else
                    blend = from * (1.0f - ratio) + to * ratio;
            }
            self->blend = blend;
            fn_710033187c(&static_cast<UnkDredhedBagHolder_l4e5448*>(holder)->bag, g_unk_71726da330, self->blend);
        }
    }
}
