// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "reflected/CChozoCommanderAttack.h"
#include "types.h"

void fn_71004276c0(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
}
