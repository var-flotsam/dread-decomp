// CSluggerSpitAttack unit: a second default constructor (CAttack base, vtable, listener, zeroed members).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CSluggerSpitAttack.h"
#include "game/UnkSluggerListener.h"
#include "game/UnkSluggerSpitAttack.h"
#include "types.h"

void fn_71006c3bcc(UnkSluggerSpitAttack* self) {
    fn_710036069c(self);
    self->vtable = g_unk_7101a64db0 + 2;
    self->field_0x28 = 0;
    self->field_0x30 = 0;
    self->field_0x38.vtable = g_unk_7101a22d48 + 2;
    self->field_0x38.field_0x8 = 0;
    self->field_0x48[0] = 0;
    self->field_0x48[1] = 0;
    self->field_0x58 = -1.0f;
    self->field_0x88[1] = 0;
    for (int i = 0; i < 9; ++i)
        self->field_0x5c[i] = 0;
    self->field_0x98 = -1;
    for (int i = 0; i < 12; ++i)
        self->field_0x9c[i] = 0;
    self->field_0x88[0] = 0;
    self->field_0xe0 = 0;
}
