// CGroundShockerAIComponent's unit: fn_71005a514c tells whether a hit by an object counts: the shocker must be
// vulnerable, and while it is not held frozen the object's collision id decides.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCollisionComponent.h"
#include "game/CFrozenComponent.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkFrostbiteComponent;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e88e0[2];
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726e88f0;

struct UnkShockerOwner_l5a514c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[0x2c8 - 0x2a8];
    UnkFrostbiteComponent* frostbite;  // 0x2c8
};

struct UnkShockerAI_l5a514c {
    u8 pad_0x0[0x30];
    UnkShockerOwner_l5a514c* owner;
    u8 pad_0x38[0x14738 - 0x38];
    f32 vulnerable_time;  // 0x14738
};

static inline bool IsVulnerable(UnkShockerAI_l5a514c* self) {
    UnkAnimationComponent* animation = self->owner->animation;
    UnkFrostbiteComponent* frostbite = self->owner->frostbite;
    if (animation) {
        if (self->vulnerable_time > 0.001f || fn_710117b348(animation, fn_7100c368d8()))
            return true;
    }
    if (frostbite)
        return fn_71007f9f20(frostbite) && !fn_71007f9fd0(frostbite);
    return false;
}

static inline bool IsThawed(UnkFrostbiteComponent* frostbite) {
    if (frostbite && fn_71007f9f20(frostbite))
        return fn_71007f9fd0(frostbite);
    return true;
}

bool fn_71005a514c(UnkShockerAI_l5a514c* self, void* object) {
    bool vulnerable = IsVulnerable(self);
    UnkFrostbiteComponent* frostbite = self->owner->frostbite;
    UnkCollisionContainer* collision = self->owner->collision;
    const bool thawed = IsThawed(frostbite);
    if (vulnerable) {
        const bool hit = object && thawed;
        if (collision && hit) {
            const CStrId* id = fn_7100864018(collision, object);
            if (!(*id == g_unk_71726e88e0[0]) && !(*id == g_unk_71726e88e0[1]) && !(*id == g_unk_71726e88f0))
                vulnerable = false;
        }
    }
    return vulnerable;
}
