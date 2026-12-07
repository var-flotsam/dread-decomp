// CMeleeComponent unit: whether any listed owner's linked object has a flag set.
// Names and layouts are placeholders.
#include "types.h"

struct UnkMeleeFlagSource_l92b68c {
    u8 pad_0x0[0x19b];
    u8 flag;
};

struct UnkMeleeLink_l92b68c {
    u8 pad_0x0[0x1610];
    UnkMeleeFlagSource_l92b68c* source;
};

struct UnkMeleeOwner_l92b68c {
    u8 pad_0x0[0x240];
    UnkMeleeLink_l92b68c* link;
};

struct UnkMeleeComponent_l92b68c {
    u8 pad_0x0[0x164];
    u32 count;
    UnkMeleeOwner_l92b68c* owners[1];
};

bool fn_710092b68c(UnkMeleeComponent_l92b68c* self) {
    bool result = false;
    for (UnkMeleeOwner_l92b68c **it = self->owners, **end = it + self->count; it != end; ++it) {
        UnkMeleeLink_l92b68c* link = (*it)->link;
        if (link)
            result |= link->source->flag != 0;
    }
    return result;
}
