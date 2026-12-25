// CFXComponent unit: calls vf_0x158 on every effect of the list at +0x50 and, for an effect of kind 4, hands
// its part at +0x20 to fn_7100206e84; then the base step.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CComponent.h"
#include "types.h"

struct UnkFXPart_l15021c;
void fn_7100206e84(UnkFXPart_l15021c* part);

struct UnkFXObject_l15021c {
    void** vtable;
    u8 pad_0x8[3];
    u8 kind;  // 0xb
    u8 pad_0xc[0x14];

    void vf_0x158() { reinterpret_cast<void (*)(UnkFXObject_l15021c*)>(vtable[0x158 / 8])(this); }
};

struct UnkFXPart_l15021c {
    u8 field_0x0[8];
};

// An effect of kind 4: one with a part.
struct UnkFXPartObject_l15021c : UnkFXObject_l15021c {
    UnkFXPart_l15021c part;  // 0x20
};

struct UnkFXEntry_l15021c {
    UnkFXObject_l15021c* object;
    u8 pad_0x8[0x18];
};

// The entry of an effect with a part.
struct UnkFXPartEntry_l15021c {
    UnkFXPartObject_l15021c* object;
    u8 pad_0x8[0x18];
};

struct UnkFXList_l15021c {
    u8 pad_0x0[0x50];
    UnkFXEntry_l15021c* entries;  // 0x50
    u8 pad_0x58[8];
    u32 count;  // 0x60
};

void fn_710115021c(UnkFXList_l15021c* self) {
    for (UnkFXEntry_l15021c* it = self->entries; it != self->entries + self->count; ++it) {
        it->object->vf_0x158();
        if (it->object->kind == 4) {
            UnkFXPartObject_l15021c* effect = reinterpret_cast<UnkFXPartEntry_l15021c*>(it)->object;
            if (effect)
                fn_7100206e84(&effect->part);
        }
    }
    fn_71010c422c(reinterpret_cast<UnkMorphBallLauncher_b57*>(self));
}
