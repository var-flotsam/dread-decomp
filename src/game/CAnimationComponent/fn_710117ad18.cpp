// CAnimationComponent's unit: writes a float and a flag into the object at +0x70 of every entry of the list at +0xc8
// of the owner at +0x40.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "types.h"

struct UnkAnimTarget_l17ad18 {
    u8 pad_0x0[0x164];
    f32 field_0x164;
    u8 field_0x168;
};

struct UnkAnimEntry_l17ad18 {
    u8 pad_0x0[0x70];
    UnkAnimTarget_l17ad18* target;  // 0x70
};

struct UnkAnimList_l17ad18 {
    u8 pad_0x0[0xc8];
    UnkAnimEntry_l17ad18** data;  // 0xc8
    u8 pad_0xd0[8];
    u32 count;  // 0xd8
};

struct UnkActionSwitcherAnimation_b48 {
    u8 pad_0x0[0x40];
    UnkAnimList_l17ad18* list;  // 0x40
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710117ad18(UnkActionSwitcherAnimation_b48* self, bool flag, f32 value) {
    for (UnkAnimEntry_l17ad18** it = self->list->data; it != self->list->data + self->list->count; ++it) {
        UnkAnimTarget_l17ad18* target = (*it)->target;
        target->field_0x164 = value;
        target->field_0x168 = flag;
    }
}
