// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderZeroLaserBaseAttack.h"
#include "reflected/CChozoCommanderZeroLaserBaseAttack.h"
#include "types.h"

void fn_71004462dc(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderZeroLaserBaseAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderZeroLaserBaseAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a36600[2];
    attack->chozo_commander_zero_laser_base_char_class = source->chozo_commander_zero_laser_base_char_class;
}
