// In CFrozenComponent's unit (unit 1260 of tools/tu_map.py, the name from reflection): whether the
// component counts as frozen. Its state is the word at +0x10 of the object at +0x238 (5 without
// one): states 2 and 3 count, and state 4 does unless the owner's animation (the owner at +0x30,
// its animation component at +0x220) is playing a CCharClassIgnoreRecoveryFrozenTrack.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CFrozenComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"

struct UnkFrozenState {
    u8 pad_0x0[0x10];
    u32 state;
};

struct UnkFrozenComponent_7f9f20 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x200];
    UnkFrozenState* field_0x238;
};

bool fn_71007f9f20(void* component) {
    UnkFrozenComponent_7f9f20* self = static_cast<UnkFrozenComponent_7f9f20*>(component);
    u32 state = self->field_0x238 ? self->field_0x238->state : 5;
    UnkActor* owner = self->owner;
    UnkAnimationComponent* animation = owner ? static_cast<UnkAnimationComponent*>(owner->field_0x220) : nullptr;
    if (animation && state == 4 && fn_710117b348(animation, fn_7100c33128()))
        return false;
    return state == 4 || (state & ~1u) == 2;
}
