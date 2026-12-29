// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CChozoCommanderKiStrikeAttack.h"
#include "game/CChozoCommanderKiStrikeAttackLayout.h"
#include "types.h"

void fn_7100436f70(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderKiStrikeAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderKiStrikeAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a356c8[2];
    attack->chozo_commander_ground_char_class = source->chozo_commander_ground_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35d30[2];
    __builtin_memcpy(&attack->strike_char_class, &source->strike_char_class, 28);
    __builtin_memcpy(self + 0x6c, other + 0x6c, 4);
    __builtin_memcpy(self + 0x70, other + 0x70, 4);
    __builtin_memcpy(self + 0x74, other + 0x74, 4);
    __builtin_memcpy(self + 0x78, other + 0x78, 4);
    __builtin_memcpy(self + 0x7c, other + 0x7c, 4);
    __builtin_memcpy(self + 0x80, other + 0x80, 4);
    attack->active = source->active;
}
