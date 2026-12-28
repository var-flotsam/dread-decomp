// True when the owner's attack has less than three of its counter left after the elapsed value for
// the ultimate recharge hash is taken off: (fn_7101177da8 count) - (fn_7101177ea0 elapsed) < 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkSelf.h"
#include "types.h"

using UnkAttack = UnkAnimationComponent;

struct UnkOwner {
    u8 pad_0x0[0x38];
    u8 field_0x38[1];
    u8 pad_0x39[0x1e7];
    UnkAttack* field_0x220;
};

bool fn_7100474ca8(UnkSelf* self) {
    if (self->field_0x30->field_0x220) {
        f32 elapsed = fn_7101177ea0(self->field_0x30->field_0x220, 0xf4061ff25a2163d6ull);
        s32 count = fn_7101177da8(self->field_0x30->field_0x220, 0xf4061ff25a2163d6ull);
        if ((f32)count - elapsed < 3.0f)
            return true;
    }
    return false;
}
