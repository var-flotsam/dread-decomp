// CTakumakuDashAttack's unit (tools/tu_map.py): counts the delay at +0x60 down and, once it is spent, sends
// the owner's character class the attack's id when the flag at +0x64 is set, the target's life component is
// gone, or the target is out of the range the life component gives. Names and layouts are placeholders.
#include "base/reflection/UnkReflStatics.h"
#include "game/CLifeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU1730.h"
#include "types.h"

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

bool fn_71006cee2c(UnkTakumakuDashAttack* self, f32 dt) {
    if (self->delay > 0.001f) {
        self->delay -= dt;
        return false;
    }
    bool forced = self->forced;
    bool trigger = forced;
    if (self->owner) {
        if (UnkActor* target = fn_7100d7c990(self->owner)) {
            CLifeComponent* life = target->field_0x1c0;
            if (life && !forced)
                trigger = !fn_7101161088(life);
            if (life && !trigger) {
                f32 range = reinterpret_cast<UnkTakumakuDashLife*>(life)->range;
                UnkActor* owner = self->owner;
                f32 d = fn_71006cfea0(self, __builtin_fabsf(target->field_0x44 - owner->field_0x44) -
                                                owner->field_0x37c);
                if (!trigger && !(d > -1.0f && range < d))
                    return false;
                trigger = true;
            }
        }
    }
    if (!trigger)
        return false;
    UnkActor* owner = self->owner;
    if (!owner)
        return false;
    void* anim = owner->field_0x220;
    if (!anim || !self->field_0x30)
        return false;
    return base::reflection::refl_EmitU32(anim, (*fn_71006d3e54(self->field_0x30))->hash, 0xf4061ff25a2163d6, 0,
                                          &g_action_blend_time_default, &g_anim_time_ref_start);
}
