// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CChozoCommanderKiStrikeAttack.h"
#include "game/UnkRefObj.h"
#include "types.h"

void fn_7100436f70(char* self, const char* other) {
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(self + 0x8, other + 0x8, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(self + 0x28, other + 0x28, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a356c8[2];
    __builtin_memcpy(self + 0x48, other + 0x48, 8);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35d30[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 28);
    __builtin_memcpy(self + 0x6c, other + 0x6c, 4);
    __builtin_memcpy(self + 0x70, other + 0x70, 4);
    __builtin_memcpy(self + 0x74, other + 0x74, 4);
    __builtin_memcpy(self + 0x78, other + 0x78, 4);
    __builtin_memcpy(self + 0x7c, other + 0x7c, 4);
    __builtin_memcpy(self + 0x80, other + 0x80, 4);
    __builtin_memcpy(self + 0x84, other + 0x84, 1);
}
