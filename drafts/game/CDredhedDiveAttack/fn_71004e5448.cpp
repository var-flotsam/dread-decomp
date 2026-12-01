// CDredhedDiveAttack's unit (tools/tu_map.py): the attack's per-frame update. Runs the base update, steps
// the dive's states (2: turn to the target, 3: wait on the dive track, 4: close in) and blends a value
// into the owner's property bag. Names and layouts are placeholders.
#include <math.h>

#include "../../../src/game_s7/UnkPropBagS7.h"
#include "base/UnkMatrix44.h"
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

extern base::global::CStrId g_unk_71726da330 __attribute__((visibility("hidden")));

struct UnkDredhedSend_b57;
void fn_71004e5c60(UnkDredhedSend_b57* self, u64 hash, const u32* value);

struct UnkDredhedAIComponent_l4e5448 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x5f8];
    u32 field_0x600;
};

struct UnkDredhedAI_l4e5448 {
    u8 pad_0x0[0x121e];
    bool field_0x121e;
    u8 pad_0x121f[0x3f1];
    UnkDredhedAIComponent_l4e5448* field_0x1610;
};
static_assert(__builtin_offsetof(UnkDredhedAI_l4e5448, field_0x1610) == 0x1610, "placeholder layout");

struct UnkDredhedSource_l4e5448 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkDredhedBagHolder_l4e5448 {
    u8 pad_0x0[0x80];
    unk_prop_bag::UnkPropBag field_0x80;
};

struct UnkDredhedDiveDef_l4e5448 {
    u8 pad_0x0[0xec];
    f32 field_0xec;
};

inline f32 Sign_l4e5448(f32 x) { return (f32)((x > 0.0f) - (x < 0.0f)); }

struct UnkDredhedDive_l4e5448 {
    void** vtable;
    UnkActor* owner;
    u8 pad_0x10[0x18];
    UnkDredhedDiveDef_l4e5448* def;
    u32 state;
    u8 pad_0x34;
    bool field_0x35;
    u8 pad_0x36[2];
    f32 timer;
    u32 field_0x3c;
    bool field_0x40;
    u8 pad_0x41[3];
    f32 field_0x44;
    f32 field_0x48;
    u8 pad_0x4c[4];
    bool field_0x50;
    u8 pad_0x51[7];
    bool field_0x58;

    bool IsFacingTarget() {
        f32 heading = fn_710002614c(reinterpret_cast<const UnkMatrix44*>(owner->field_0x38)).m[2];
        f32 toTarget = fn_7100d7c990(owner)->field_0x44 - owner->field_0x44;
        f32 side = Sign_l4e5448(toTarget);
        f32 facing = Sign_l4e5448(heading);
        f32 lo = side - 0.1f;
        f32 hi = side + 0.1f;
        return !(lo > facing || hi < facing);
    }

    bool IsTargetNear() {
        return field_0x35 && fabsf(fn_7100d7c990(owner)->field_0x44 - owner->field_0x44) < 400.0f;
    }

    void SetBlendMode(u32 mode) {
        field_0x3c = mode;
        field_0x40 = true;
        field_0x48 = 0.0f;
    }
};

void fn_71004e4a38(UnkDredhedDive_l4e5448* self, u32 state);
bool fn_71004e58d4(UnkDredhedDive_l4e5448* self);
bool fn_71004e59e0(UnkDredhedDive_l4e5448* self);

void fn_71004e5448(UnkDredhedDive_l4e5448* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    UnkDredhedAI_l4e5448* ai = static_cast<UnkDredhedAI_l4e5448*>(self->owner->field_0x240);
    void* anim = self->owner->field_0x220;
    self->timer -= dt;

    switch (self->state) {
    case 2:
        if (self->timer < 0.0f)
            fn_71004e4a38(self, 3);
        if (!ai->field_0x121e) {
            fn_71004e4a38(self, 8);
            return;
        }
        if (!self->IsFacingTarget()) {
            fn_71004e4a38(self, 0);
            return;
        }
        if (fn_71004e58d4(self)) {
            fn_71004e4a38(self, 1);
            return;
        }
        break;
    case 3: {
        if (self->field_0x50)
            break;
        const u64 track = 0xf4061ff25a2163d6;
        if (!CAnimationComponent_FindTrackByNameHash(anim, track))
            break;
        f32 end = fn_710070d850(CAnimationComponent_FindTrackByNameHash(anim, track));
        f32 now = fn_710070d890(CAnimationComponent_FindTrackByNameHash(anim, track));
        if (end - now < self->def->field_0xec + 0.05f)
            self->field_0x50 = true;
        UnkActor* target = fn_7100d7c990(self->owner);
        u32 mode = self->field_0x3c;
        if (!target->field_0x210 || static_cast<UnkDredhedSource_l4e5448*>(target->field_0x1f0)->field_0xf9) {
            if (mode != 0)
                self->SetBlendMode(0);
        } else if (mode != 1) {
            self->SetBlendMode(1);
        }
        break;
    }
    case 4: {
        UnkDredhedAIComponent_l4e5448* dredhed =
            static_cast<UnkDredhedAI_l4e5448*>(self->owner->field_0x240)->field_0x1610;
        if (dredhed && !fn_710009d50c(dredhed->refl_GetDynamicClass(), fn_71004e6770()))
            dredhed = nullptr;
        if (dredhed && dredhed->field_0x600 == 1 && !self->IsFacingTarget() && !self->IsTargetNear()) {
            self->field_0x58 = true;
            fn_71004e4a38(self, 7);
            return;
        }
        f32 distance;
        fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(ai), &distance);
        f32 limit = dredhed && dredhed->field_0x600 == 1 ? 50.0f : 100.0f;
        if (distance < limit &&
            !fn_710117b348(static_cast<UnkAnimationComponent*>(anim), fn_7100d2b3a8())) {
            if (dredhed && dredhed->field_0x600 == 1) {
                fn_71004e4a38(self, 7);
                return;
            }
            self->state = 5;
            u32 value = 0;
            fn_71004e5c60(reinterpret_cast<UnkDredhedSend_b57*>(self), 0x317068fdf2cccc9d, &value);
            return;
        }
        if (fn_71004e59e0(self))
            fn_71004e4a38(self, 6);
        break;
    }
    }

    if (self->field_0x40) {
        f32 elapsed = self->field_0x48 + dt;
        self->field_0x48 = elapsed;
        f32 duration = self->def->field_0xec;
        if (elapsed >= duration) {
            elapsed = duration;
            self->field_0x48 = duration;
            self->field_0x40 = false;
        }
        if (void* bag = self->owner->field_0x220) {
            f32 ratio = elapsed / self->def->field_0xec;
            f32 to = self->field_0x3c == 1 ? 0.0f : 1.0f;
            f32 blend;
            if (ratio >= 1.0f) {
                blend = to;
            } else {
                f32 from = self->field_0x44;
                if (ratio < 0.0f)
                    blend = from;
                else
                    blend = from * (1.0f - ratio) + to * ratio;
            }
            self->field_0x44 = blend;
            unk_prop_bag::fn_710033187c(&static_cast<UnkDredhedBagHolder_l4e5448*>(bag)->field_0x80,
                                        g_unk_71726da330, self->field_0x44);
        }
    }
}
