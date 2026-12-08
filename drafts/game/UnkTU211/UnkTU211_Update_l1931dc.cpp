// Unit 211: updates every child, through one path when any part or child is active and the owner allows
// it, through another otherwise. Names and layouts are placeholders.
#include "types.h"

struct UnkPart_71001931dc {
    u8 pad_0x0[0x94];
    bool active;  // 0x94
};

struct UnkChild_71001931dc {
    u8 pad_0x0[0x390];
    u32 state;  // 0x390
};

struct UnkArg_71001931dc;

struct Unk_71001931dc {
    u8 pad_0x0[0x20];
    u32 child_count;  // 0x20
    u8 pad_0x24[0x8];
    u32 part_count;  // 0x2c
    u8 pad_0x30[0x8];
    UnkChild_71001931dc** children;  // 0x38
    u8 pad_0x40[0x38];
    UnkPart_71001931dc** parts;  // 0x78
    u8 pad_0x80[0x1d8];
    bool parts_enabled;  // 0x258
    bool forward_enabled;  // 0x259

    bool AnyPartActive() const {
        u8 found = 0;
        for (u64 i = 0; i < part_count && !found; ++i)
            found = parts[i]->active;
        return found != 0;
    }

    bool AnyChildBusy() const {
        bool found = false;
        for (u64 i = 0; i < child_count && !found; ++i)
            found = children[i]->state != 0;
        return found;
    }
};

char* fn_710016f79c(char* p0);
void fn_710016fd48(UnkChild_71001931dc* child, UnkArg_71001931dc* arg);

void fn_71001931dc(Unk_71001931dc* self, UnkArg_71001931dc* arg) {
    bool busy = false;
    if (self->parts_enabled)
        busy = self->AnyPartActive();
    if (!busy)
        busy = self->AnyChildBusy();
    if (busy && self->forward_enabled) {
        for (u64 i = 0; i < self->child_count; ++i)
            fn_710016fd48(self->children[i], arg);
    } else {
        for (u64 i = 0; i < self->child_count; ++i)
            fn_710016f79c((char*)self->children[i]);
    }
}
