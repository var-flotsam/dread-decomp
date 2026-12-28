// Unit 2523 (CEntity): constructs the entity's state: base init from the empty id's text, vtables, two empty
// lists and flag defaults.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>
#include <new>

#include "base/UnkFilePathList.h"
#include "base/global/CStrId.h"
#include "game/UnkList_71011199cc.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkVec3_ld77e38 {
    UnkVec3_ld77e38() : x(0.0f), y(0.0f), z(0.0f) {}
    f32 x;
    f32 y;
    f32 z;
};

// A position and three flags about it.
struct UnkMark_ld77e38 {
    UnkVec3_ld77e38 position;  // 0x0
    bool field_0xc;            // 0xc
    bool field_0xd;            // 0xd
    bool field_0xe;            // 0xe
};

struct UnkEntityState_ld77e38 {
    void** vtable;
    u8 pad_0x8[0x8];
    void** vtable_0x10;
    u8 pad_0x18[0x1b8 - 0x18];
    u8 block_0x1b8[0x158];
    bool field_0x310;
    bool field_0x311;
    bool field_0x312;
    u8 pad_0x313[5];
    UnkList_71011199cc list_0x318;
    UnkFilePathList list_0x348;
    u32 field_0x378;
    u8 field_0x37c[0x29];
    u8 pad_0x3a5[3];
    f32 field_0x3a8;
    f32 field_0x3ac;
    bool field_0x3b0;
    u8 pad_0x3b1[3];
    UnkVec3_ld77e38 field_0x3b4;
    bool field_0x3c0;
    u8 pad_0x3c1[3];
    UnkMark_ld77e38 mark;  // 0x3c4
};
static_assert(__builtin_offsetof(UnkEntityState_ld77e38, list_0x318) == 0x318, "");
static_assert(__builtin_offsetof(UnkEntityState_ld77e38, list_0x348) == 0x348, "");
static_assert(__builtin_offsetof(UnkEntityState_ld77e38, mark) == 0x3c4, "");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100d77e38(UnkEntityState_ld77e38* self) {
    fn_7100231cf8(reinterpret_cast<char*>(self), const_cast<char*>(g_empty_str_id.Text()));
    self->vtable = g_unk_7101aa8e80 + 2;
    self->vtable_0x10 = g_unk_7101aa8e80 + 45;
    self->field_0x310 = false;
    self->field_0x311 = true;
    self->field_0x312 = false;
    new (&self->list_0x318) UnkList_71011199cc();
    new (&self->list_0x348) UnkFilePathList();
    self->field_0x3a8 = 0.0f;
    self->field_0x3ac = -1.0f;
    memset(self->field_0x37c, 0, sizeof(self->field_0x37c));
    self->mark.field_0xc = false;
    self->mark.field_0xd = false;
    self->mark.field_0xe = false;
    self->field_0x3b0 = true;
    new (&self->field_0x3b4) UnkVec3_ld77e38();
    self->field_0x3c0 = true;
    new (&self->mark.position) UnkVec3_ld77e38();
    self->field_0x378 = 1;
    memset(self->block_0x1b8, 0, sizeof(self->block_0x1b8));
}
