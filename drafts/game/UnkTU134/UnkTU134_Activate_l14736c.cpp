// tools/tu_map.py unit 134: marks a switch object busy and records the state it should take: off when
// the owner's member is set, on otherwise. Names and layouts are placeholders.
#include "game/UnkTU285.h"
#include "types.h"

struct UnkMember134_l14736c {
    u8 pad_0x0[0x258];
    bool field_0x258;
};

struct UnkOwner134_l14736c {
    u8 pad_0x0[0x78];
    UnkMember134_l14736c* field_0x78;
};

struct UnkSwitch134_l14736c {
    u8 pad_0x0[0x28];
    u8 field_0x28[0xf9];
    bool field_0x121;
    u8 pad_0x122[0x3e];
    UnkOwner134_l14736c* field_0x160;
    u8 pad_0x168[0xd8];
    bool field_0x240;
    u8 pad_0x241[3];
    u32 field_0x244;
};

void fn_710014736c(UnkSwitch134_l14736c* self) {
    u32 state;
    if (!self->field_0x121) {
        state = 1;
    } else {
        state = !self->field_0x160->field_0x78->field_0x258;
        if (!self->field_0x240)
            fn_7100208bb4(self->field_0x28, false);
    }
    self->field_0x240 = true;
    self->field_0x244 = state;
}
