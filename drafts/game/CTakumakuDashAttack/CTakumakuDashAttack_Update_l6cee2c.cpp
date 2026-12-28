// CTakumakuDashAttack's unit (tools/tu_map.py): counts the delay at +0x60 down and, once it is spent, plays
// the attack's action when the flag at +0x64 is set, the target is dead or it is out of the range its life
// component gives.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/CLifeComponent.h"
#include "game/UnkActionSend.h"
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
    u8 forced;
};

f32 fn_71006cfea0(UnkTakumakuDashAttack* self, f32 distance);
UnkTakumakuDashId** fn_71006d3e54(void* object);

// Whether a measure (-1 for none) is over the range.
static inline bool IsBeyond(f32 range, f32 measure) {
    return measure > -1.0f && range < measure;
}

// Whether the target's life component has yet to say if the attack ends.
static inline bool IsUndecided(const UnkTakumakuDashLife* life, bool ends) {
    return life && !ends;
}

// The part of an attack that plays its action.
struct UnkTakumakuAction_l6cee2c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x20];
    void* ai;  // 0x30
};

// Whether the attack ends now: `ends` says so already, or the target is dead or out of range.
static inline bool ShouldEnd(UnkTakumakuDashAttack* self, UnkActor* target, bool ends) {
    auto* life = reinterpret_cast<UnkTakumakuDashLife*>(target->field_0x1c0);
    if (IsUndecided(life, ends))
        ends |= !fn_7101161088(life);
    if (IsUndecided(life, ends)) {
        f32 x = self->owner->field_0x44;
        f32 range = life->range;
        f32 distance = fabsf(target->field_0x44 - x) - self->owner->field_0x37c;
        ends |= IsBeyond(range, fn_71006cfea0(self, distance));
    }
    return ends;
}

// Plays the attack's action on its owner. True when it was sent.
static inline bool Play(const UnkTakumakuAction_l6cee2c* self) {
    void* animation = self->owner ? self->owner->field_0x220 : nullptr;
    if (!animation || !self->ai)
        return false;
    return UnkSendAction(animation, (*fn_71006d3e54(self->ai))->hash, 0xf4061ff25a2163d6, 0,
                         base::global::timeline::AllLayers().bits);
}

bool fn_71006cee2c(UnkTakumakuDash_ovb0135* attack, f32 dt) {
    auto* self = reinterpret_cast<UnkTakumakuDashAttack*>(attack);
    if (self->delay > 0.001f) {
        self->delay -= dt;
        return false;
    }
    bool ends = self->forced != 0;
    UnkActor* target = self->owner ? fn_7100d7c990(self->owner) : nullptr;
    if (target)
        ends = ShouldEnd(self, target, ends);
    if (!ends)
        return false;
    return Play(reinterpret_cast<const UnkTakumakuAction_l6cee2c*>(attack));
}
