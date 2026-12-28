// Unit 2523 (CEntity): constructs the entity's state like its sibling constructor, then applies the
// reflected default values and returns the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/core/CBaseObject.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU341.h"
#include "game/UnkTU604.h"
#include "game/UnkTU63.h"
#include "types.h"

struct UnkEntityInitDefaults {
    void** vtable;
    u8 pad_0x8[0x8];
    void** vtable_0x10;
    u8 pad_0x18[0x1b8 - 0x18];
    u8 block_0x1b8[0x158];
    bool field_0x310;
    bool field_0x311;
    bool field_0x312;
    u8 pad_0x313[5];
    void** list_vtable;
    u32 list_count;
    void* list_head;
    void* list_tail;
    base::IAllocator* list_allocator;
    u32 list_flags;
    u8 pad_0x344[4];
    void** paths_vtable;
    u32 paths_count;
    void* paths_head;
    void* paths_tail;
    base::IAllocator* paths_allocator;
    u32 paths_flags;
    u32 field_0x374_pad;
    u32 field_0x378;
    u8 field_0x37c[0x28];
    u8 field_0x3a4;
    u8 pad_0x3a5[3];
    u64 field_0x3a8;
    bool field_0x3b0;
    u8 pad_0x3b1[3];
    u32 field_0x3b4;
    u32 field_0x3b8;
    u32 field_0x3bc;
    bool field_0x3c0;
    u8 pad_0x3c1[3];
    u32 field_0x3c4;
    u32 field_0x3c8;
    u32 field_0x3cc;
    u16 field_0x3d0;
    u8 field_0x3d2;
};
static_assert(__builtin_offsetof(UnkEntityInitDefaults, field_0x3d2) == 0x3d2, "");
static_assert(__builtin_offsetof(UnkEntityInitDefaults, list_vtable) == 0x318, "");
static_assert(__builtin_offsetof(UnkEntityInitDefaults, paths_vtable) == 0x348, "");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100d822c0(UnkEntityInitDefaults* self) {
    fn_7100231cf8(reinterpret_cast<char*>(self), const_cast<char*>(g_empty_str_id.Text()));
    self->field_0x312 = false;
    self->field_0x310 = false;
    self->field_0x311 = true;
    self->vtable = g_unk_7101aa8e80 + 2;
    self->vtable_0x10 = g_unk_7101aa8e80 + 45;
    self->list_vtable = g_unk_7101a32680 + 2;
    self->list_count = 0;
    self->list_head = nullptr;
    self->list_tail = nullptr;
    self->list_allocator = GetDefaultAllocator();
    self->list_flags = 0x13;
    self->paths_vtable = g_unk_7101a1b030 + 2;
    self->paths_count = 0;
    self->paths_head = nullptr;
    self->paths_tail = nullptr;
    self->paths_allocator = GetDefaultAllocator();
    self->paths_flags = 0x13;

    self->field_0x3b0 = true;
    memset(self->field_0x37c, 0, sizeof(self->field_0x37c));
    self->field_0x3a4 = 0;
    self->field_0x3a8 = 0xbf80000000000000ull;
    self->field_0x3d0 = 0;
    self->field_0x3d2 = 0;
    self->field_0x3b0 = true;
    self->field_0x3b4 = 0;
    self->field_0x3b8 = 0;
    self->field_0x3bc = 0;
    self->field_0x3c0 = true;
    self->field_0x3c4 = 0;
    self->field_0x3c8 = 0;
    self->field_0x3cc = 0;
    self->field_0x378 = 1;
    memset(self->block_0x1b8, 0, sizeof(self->block_0x1b8));
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
