// Unit 811 (CEmmyAIComponent hint): whether the E.M.M.I. may proceed: not while the owner's movement is in
// mode 4, and not while the movement is tracked, the timer at +0x29418 runs or the flag at +0x29f26 is
// clear.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkEmmyAI_551470 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x29418 - 0x38];
    u8 timer[0xb0e];
    u8 flag;
};

bool fn_7100551470(UnkEmmyAI_551470* self) {
    const bool inMode4 = self->owner->field_0x218 ? fn_71010cc3a4(self->owner->field_0x218) == 4 : false;
    const bool tracked = self->owner->field_0x218 ? fn_7100979ef0(self->owner->field_0x218) : false;
    if (!inMode4) {
        const bool idle = !fn_710002fb70(self->timer) && !self->flag;
        const bool rejected = tracked || idle;
        if (!rejected)
            return true;
    }
    return false;
}
