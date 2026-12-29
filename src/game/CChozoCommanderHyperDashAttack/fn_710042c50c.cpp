// Copy constructor of a layered class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CChozoCommanderHyperDashAttack.h"
#include "reflected/CChozoCommanderHyperDashAttack.h"
#include "types.h"

void fn_710042c50c(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderHyperDashAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderHyperDashAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a356c8[2];
    attack->chozo_commander_ground_char_class = source->chozo_commander_ground_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a357e0[2];
    attack->chozo_commander_hyper_dash_char_class = source->chozo_commander_hyper_dash_char_class;
}
