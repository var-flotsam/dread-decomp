// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CAutomperAutomaticIrradiationAttack.h"
#include "types.h"

void fn_71003be300(char* self, const char* other) {
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(self + 0x8, other + 0x8, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a2c478[2];
    __builtin_memcpy(self + 0x28, other + 0x28, 24);
}
