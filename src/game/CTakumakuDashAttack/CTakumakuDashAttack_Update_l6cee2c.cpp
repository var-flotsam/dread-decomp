// CTakumakuDashAttack's unit (tools/tu_map.py): counts the delay at +0x60 down and, once it is spent, plays
// the attack's action when the flag at +0x64 is set, the target is dead, or the value at +0x68 of its life
// component is under the time fn_71006cfea0 gives for the distance to it (-1 for none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "game/CLifeComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTU1730.h"
#include "types.h"

using base::global::CStrId;

struct UnkTakumakuAI_ovb0135;
struct UnkTakumakuDash_l6cfea0;
struct UnkTakumakuDash_ovb0135;

struct UnkTakumakuLife_l6cee2c {
    u8 pad_0x0[0x68];
    f32 field_0x68;
};

struct UnkTakumakuDash_l6cee2c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x20];
    UnkTakumakuAI_ovb0135* ai;  // 0x30
    u8 pad_0x38[0x28];
    f32 delay;  // 0x60
    u8 field_0x64;
};

f32 fn_71006cfea0(UnkTakumakuDash_l6cfea0* self, f32 time);
const CStrId* fn_71006d3e54(UnkTakumakuAI_ovb0135* ai);

// Whether a time (-1 for none) is over the limit.
static inline bool IsOver(f32 limit, f32 time) {
    return time > -1.0f && limit < time;
}

// Whether there is a life component left to ask.
static inline bool IsUndecided(const UnkTakumakuLife_l6cee2c* life, bool ends) {
    return life && !ends;
}

// Whether the delay's end starts the action: `ends` says so already, or the target's life component does.
static inline bool ShouldEnd(UnkTakumakuDash_l6cee2c* self, UnkActor* target, bool ends) {
    auto* life = reinterpret_cast<UnkTakumakuLife_l6cee2c*>(target->field_0x1c0);
    if (IsUndecided(life, ends))
        ends |= !fn_7101161088(life);
    if (IsUndecided(life, ends)) {
        f32 x = self->owner->field_0x44;
        f32 limit = life->field_0x68;
        f32 distance = fabsf(target->field_0x44 - x) - self->owner->field_0x37c;
        ends |= IsOver(limit, fn_71006cfea0(reinterpret_cast<UnkTakumakuDash_l6cfea0*>(self), distance));
    }
    return ends;
}

// Whether the attack's action is to start: by the flag at +0x64 or by the target.
static inline bool IsDue(UnkTakumakuDash_l6cee2c* self) {
    const bool forced = self->field_0x64 != 0;
    UnkActor* target = self->owner ? fn_7100d7c990(self->owner) : nullptr;
    if (!target) {
        if (!forced)
            return false;
    } else if (!ShouldEnd(self, target, forced)) {
        return false;
    }
    return true;
}

// Plays the attack's action on the owner.
static inline bool Play(UnkTakumakuDash_l6cee2c* self) {
    void* animation = self->owner ? self->owner->field_0x220 : nullptr;
    if (!animation || !self->ai)
        return false;
    return UnkSendAction(animation, fn_71006d3e54(self->ai)->data->Key(), 0xf4061ff25a2163d6, 0,
                         base::global::timeline::AllLayers().bits);
}

bool fn_71006cee2c(UnkTakumakuDash_ovb0135* attack, f32 dt) {
    auto* self = reinterpret_cast<UnkTakumakuDash_l6cee2c*>(attack);
    if (self->delay > 0.001f) {
        self->delay -= dt;
        return false;
    }
    if (!IsDue(self))
        return false;
    if (!Play(self))
        return false;
    return true;
}
