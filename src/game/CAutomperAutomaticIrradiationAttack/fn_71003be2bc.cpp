// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CAutomperAutomaticIrradiationAttack.h"
#include "reflected/CAutomperAutomaticIrradiationAttack.h"
#include "types.h"

void fn_71003be2bc(char* self, const char* other) {
    auto* dst = reinterpret_cast<CAutomperAutomaticIrradiationAttack*>(self);
    auto* src = reinterpret_cast<const CAutomperAutomaticIrradiationAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&dst->owner, &src->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a2c478[2];
    __builtin_memcpy(dst->pad_0x28, src->pad_0x28, 24);
}
