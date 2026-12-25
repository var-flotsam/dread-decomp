// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAbilitySpeedBooster.h"
#include "types.h"

struct UnkUnit435Self;

struct UnkUnit435Other {
    u8 unk_0x0[0xc8];
    const base::global::CStrId* id;
};

void fn_710033e41c(UnkUnit435Self* self, UnkUnit435Other* other) {
    if (other) {
        if (__builtin_expect(*other->id == fn_7100308c74(), 0))
            fn_710033cd50(self, 1);
    }
}
