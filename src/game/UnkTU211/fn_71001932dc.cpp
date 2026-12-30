// UnkTU211: fn_71001932dc is true when any child in the first list, or else any in the second list, is flagged;
// fn_71001931dc passes every child of the second list on with the argument when that holds and the owner's second
// flag is set, else without it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEmitter_16fd48;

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
    bool flag_0x259;
};

char* fn_710016f79c(char* p0);
void fn_710016fd48(UnkEmitter_16fd48* self, const void* matrix);
bool fn_71001932dc(UnkFlagOwner* self);

void fn_71001931dc(UnkFlagOwner* self, const void* matrix) {
    if (fn_71001932dc(self) && self->flag_0x259) {
        for (u32 i = 0; i < self->countB_0x20; ++i)
            fn_710016fd48(reinterpret_cast<UnkEmitter_16fd48*>(self->childrenB_0x38[i]), matrix);
    } else {
        for (u32 i = 0; i < self->countB_0x20; ++i)
            fn_710016f79c(reinterpret_cast<char*>(self->childrenB_0x38[i]));
    }
}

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
