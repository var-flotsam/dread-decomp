// CScorpiusMovingPoisonousGasAttack's constructor: base part (fn_7100689a80), own vtable, a cleared
// flag at +0x30 and the listener (+0x78) set up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CScorpiusMovingPoisonousGasAttack.h"
#include "game/CScorpiusPoisonousGasAttack.h"
#include "types.h"

struct UnkMovingGasAttack_7100688f48 {
    void** vtable;
    u8 pad_0x8[0x28];
    u8 field_0x30;
    u8 pad_0x31[0x47];
    void** listenerVtable;  // 0x78
    u64 field_0x80;
    u64 field_0x88;
    u64 field_0x90;
};

void fn_7100688f48(UnkMovingGasAttack_7100688f48* self) {
    fn_7100689a80((char*)self);
    self->vtable = g_unk_7101a60790 + 2;
    self->field_0x80 = 0;
    self->field_0x88 = 0;
    self->listenerVtable = g_unk_7101a22d48 + 2;
    self->field_0x90 = 0;
    self->field_0x30 = 0;
}
