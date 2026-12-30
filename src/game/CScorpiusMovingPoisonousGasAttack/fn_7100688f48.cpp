// CScorpiusMovingPoisonousGasAttack's constructor: base part (fn_7100689a80), own vtable, a cleared
// flag at +0x30 and the listener (+0x78) set up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CScorpiusMovingPoisonousGasAttack.h"
#include "game/CScorpiusPoisonousGasAttack.h"
#include "game/UnkScorpiusMovingPoisonousGasAttack_7101a60790.h"

struct UnkMovingGasAttack_7100688f48;
void fn_7100688f48(UnkMovingGasAttack_7100688f48* attack) {
    auto* self = reinterpret_cast<UnkScorpiusMovingPoisonousGasAttack_7101a60790*>(attack);
    fn_7100689a80((char*)self);
    self->vtable = g_unk_7101a60790 + 2;
    self->field_0x80 = 0;
    self->field_0x88 = 0;
    self->vtable_0x78 = g_unk_7101a22d48 + 2;
    self->field_0x90 = 0;
    self->field_0x30 = 0;
}
