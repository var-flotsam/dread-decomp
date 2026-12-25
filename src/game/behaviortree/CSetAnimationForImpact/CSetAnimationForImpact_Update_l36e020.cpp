// behaviortree::CSetAnimationForImpact unit: updates the node. 6 until started; 2 while the owner plays the node's
// animation unfinished, or while the owner is frozen if that is waited for; else 5.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CFrozenComponent.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkImpactOwner_l36e020 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0xa0];
    void* frozen;  // 0x2c8
};

struct UnkSetAnimationForImpact_l36e020 {
    u8 pad_0x0[0x18];
    UnkImpactOwner_l36e020* owner;  // 0x18
    u8 pad_0x20[0x20];
    CStrId animation_name;  // 0x40
    bool wait_animation;    // 0x48
    bool wait_frozen;       // 0x49
    bool started;           // 0x4a
};

// The pooled string of an id, counting the read as StrIdBase::Text does.
static inline const CRntString& Str(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

static inline bool IsFrozen_l36e020(UnkImpactOwner_l36e020* owner) {
    return owner && owner->frozen && fn_71007f9f20(owner->frozen);
}

u32 fn_710036e020(UnkSetAnimationForImpact_l36e020* self) {
    if (!self->started)
        return 6;
    if (self->wait_animation) {
        if (self->owner && self->owner->animation) {
            UnkAnimationComponent* animation = self->owner->animation;
            const u64 track = 0xf4061ff25a2163d6;
            const CRntString& current = Str(*fn_7101177ae8(animation, track));
            const CRntString& wanted = Str(self->animation_name);
            if (current.key == wanted.key && !fn_71011782ec(animation, track))
                return 2;
        }
        if (self->wait_frozen)
            return IsFrozen_l36e020(self->owner) ? 2 : 5;
    }
    return 5;
}
