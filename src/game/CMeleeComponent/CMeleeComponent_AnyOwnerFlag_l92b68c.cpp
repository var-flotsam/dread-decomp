// CMeleeComponent unit: whether any listed owner's linked object has its flag set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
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
    base::FixedVector<UnkMeleeOwner_l92b68c*, 1> owners;  // capacity unknown
};

bool fn_710092b68c(UnkMeleeComponent_l92b68c* self) {
    bool result = false;
    UnkMeleeOwner_l92b68c** items = self->owners.items();
    for (UnkMeleeOwner_l92b68c **it = items, **end = items + self->owners.count; it != end; ++it) {
        if (UnkMeleeLink_l92b68c* link = (*it)->link)
            result |= link->source->flag != 0;
    }
    return result;
}
