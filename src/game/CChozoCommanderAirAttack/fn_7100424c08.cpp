// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoCommanderAirAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "reflected/CChozoCommanderAirAttack.h"
#include "types.h"

void fn_7100424c08(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderAirAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderAirAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35018[2];
    attack->chozo_commander_air_char_class = source->chozo_commander_air_char_class;
}
