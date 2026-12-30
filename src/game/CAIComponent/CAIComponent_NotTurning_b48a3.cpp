// CAIComponent unit (tools/tu_map.py): true when the owner (+0x30) has an animation component (+0x220)
// that is not playing a CCharClassTurnTrack; false without one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkTurnComponent_b48a3 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
};

bool fn_71010fe6d4(UnkTurnComponent_b48a3* self) {
    if (!self->owner)
        return false;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!animation)
        return false;
    return !fn_710117b348(animation, fn_7100d2b3a8());
}
