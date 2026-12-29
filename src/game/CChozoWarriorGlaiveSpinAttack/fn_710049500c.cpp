// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoWarriorAttack.h"
#include "game/CChozoWarriorGlaiveSpinAttack.h"
#include "game/UnkRefObj.h"
#include "reflected/CAttack.h"
#include "types.h"


void fn_710049500c(char* self, const char* other) {
    auto* attack = reinterpret_cast<CAttack*>(self);
    auto* source = reinterpret_cast<const CAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a3c6c8[2];
    __builtin_memcpy(self + 0x28, other + 0x28, 8);
    __builtin_memcpy(self + 0x30, other + 0x30, 4);
    __builtin_memcpy(self + 0x34, other + 0x34, 4);
    __builtin_memcpy(self + 0x38, other + 0x38, 4);
    *reinterpret_cast<void***>(self) = &g_unk_7101a3c8b8[2];
    __builtin_memcpy(self + 0x40, other + 0x40, 8);
}
