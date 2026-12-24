// CTakumakuDashAttack's unit (tools/tu_map.py): counts the delay at +0x60 down and, once it is spent, sends
// the owner's character class the attack's id when the flag at +0x64 is set, the target's life component is
// gone, or the target is out of the range the life component gives.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/reflection/UnkReflStatics.h"
#include "game/CLifeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkTakumakuDash_ovb0135;

struct UnkTakumakuDashId {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkTakumakuDashLife {
    u8 pad_0x0[0x68];
    f32 range;
};

struct UnkTakumakuDashAttack {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x20];
    void* field_0x30;
    u8 pad_0x38[0x28];
    f32 delay;
    bool forced;
};

f32 fn_71006cfea0(UnkTakumakuDashAttack* self, f32 distance);
UnkTakumakuDashId** fn_71006d3e54(void* object);

// Whether the target is out of the range its life component gives, in the attack's own measure.
static inline bool IsOutOfRange(UnkTakumakuDashAttack* self, UnkActor* target, const UnkTakumakuDashLife* life) {
    f32 range = life->range;
    f32 d = fn_71006cfea0(self, fabsf(target->field_0x44 - self->owner->field_0x44) - self->owner->field_0x37c);
    return d > -1.0f && range < d;
}

// Whether the attack ends now: `ends` says so already, the target is dead or it is out of range.
static inline bool ShouldEnd(UnkTakumakuDashAttack* self, bool ends) {
    UnkActor* target = self->owner ? fn_7100d7c990(self->owner) : nullptr;
    if (target) {
        auto* life = reinterpret_cast<UnkTakumakuDashLife*>(target->field_0x1c0);
        if (life && !ends)
            ends |= !fn_7101161088(life);
        if (life && !ends)
            ends |= IsOutOfRange(self, target, life);
    }
    return ends;
}

bool fn_71006cee2c(UnkTakumakuDash_ovb0135* attack, f32 dt) {
    auto* self = reinterpret_cast<UnkTakumakuDashAttack*>(attack);
    if (self->delay > 0.001f) {
        self->delay -= dt;
        return false;
    }
    if (!ShouldEnd(self, self->forced))
        return false;
    if (!self->owner)
        return false;
    void* anim = self->owner->field_0x220;
    if (!anim || !self->field_0x30)
        return false;
    return base::reflection::refl_EmitU32(anim, (*fn_71006d3e54(self->field_0x30))->hash, 0xf4061ff25a2163d6, 0,
                                          &g_action_blend_time_default, &g_anim_time_ref_start);
}
