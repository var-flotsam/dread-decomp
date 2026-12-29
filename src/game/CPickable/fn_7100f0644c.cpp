// CPickable unit: a constructor. Base constructor, vtable, cleared fields, a copy of the empty string id,
// then the object's own vtable slot 3.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CGameObject.h"
#include "game/CPickable.h"
#include "game/UnkPickable_7101caa410.h"
#include "types.h"

struct UnkPickable_lf0644c;

static void Clear(u8* p, int n) {
    for (int i = 0; i < n; i++) p[i] = 0;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
void fn_7100f0644c(UnkPickable_lf0644c* pickable) {
    auto* self = reinterpret_cast<UnkPickable_7101caa410*>(pickable);
    fn_7101043904(self);
    self->vtable = g_unk_7101caa410 + 2;
    self->field_0x30 = 0;
    self->field_0x10 = 0;
    self->field_0x18 = 0;
    self->field_0x38 = 0;
    self->field_0x40 = 0;
    self->field_0x76 = 1;
    self->field_0x34 = 0;
    self->field_0x58 = 0;
    self->field_0x60 = 0;
    Clear(self->field_0x64, 18);
    self->field_0x98 = 0;
    self->field_0x9c = 0;
    Clear(self->field_0x88, 13);
    self->field_0xa0 = 1.0f;
    self->field_0xa4 = 1.0f;
    self->field_0xa8 = 0;
    self->field_0xa9 = 1;
    self->field_0x48 = 0;
    self->field_0x50 = 0;
    self->field_0x78 = 0;
    self->field_0x80 = 0;
    self->field_0xaa = 0;
    self->field_0xb0 = 0;
    new (&self->field_0xb8) base::global::CStrId(base::global::CStrId::Empty());
    Clear(self->field_0xc0, 13);
    Clear(self->field_0xd0, 13);
    self->field_0xe0 = 0;
    self->field_0xe8 = -1;
    reinterpret_cast<void (*)(UnkPickable_7101caa410*)>(self->vtable[3])(self);
}
