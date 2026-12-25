// UnkTU211: true when any child in the first list, or else any in the second list, is flagged.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFlagChildA {
    u8 pad_0x0[0x94];
    bool flag_0x94;
};

struct UnkFlagChildB {
    u8 pad_0x0[0x390];
    u32 flag_0x390;
};

struct UnkFlagOwner {
    u8 pad_0x0[0x20];
    u32 countB_0x20;
    u8 pad_0x24[8];
    u32 countA_0x2c;
    u8 pad_0x30[8];
    UnkFlagChildB** childrenB_0x38;
    u8 pad_0x40[0x38];
    UnkFlagChildA** childrenA_0x78;
    u8 pad_0x80[0x1d8];
    bool enabled_0x258;
};

bool fn_71001932dc(UnkFlagOwner* self) {
    bool active = false;
    if (self->enabled_0x258) {
        for (u32 i = 0; i < self->countA_0x2c && !active; ++i)
            active = self->childrenA_0x78[i]->flag_0x94;
    }
    for (u32 i = 0; i < self->countB_0x20 && !active; ++i)
        active = self->childrenB_0x38[i]->flag_0x390 != 0;
    return active;
}
