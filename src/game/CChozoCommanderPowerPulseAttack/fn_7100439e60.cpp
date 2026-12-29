// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CChozoCommanderPowerPulseAttack.h"
#include "reflected/CChozoCommanderPowerPulseAttack.h"
#include "types.h"

void fn_7100439e60(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderPowerPulseAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderPowerPulseAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a356c8[2];
    attack->chozo_commander_ground_char_class = source->chozo_commander_ground_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35f60[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 38);
}
