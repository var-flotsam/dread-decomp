// Constructor of a 0xb0-byte state object: three allocator handles, counters and flags set to
// their defaults, and an embedded sub-object at +0x58.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/file/UnkFileDevice.h"
#include "game/UnkState_0xb0.h"
#include "types.h"

using base::IAllocator;

void fn_710008b88c(UnkState_0xb0* self) {
    self->alloc_0x0 = GetDefaultAllocator();
    self->field_0x8 = 3;
    self->field_0xc = 0;
    self->field_0x10 = 0;
    self->field_0x14 = 0;
    self->field_0x18 = 0;
    self->field_0x1c = 0;
    self->field_0x20 = 10;
    self->field_0x24 = 1;
    self->field_0x28 = 3;
    self->alloc_0x30 = GetDefaultAllocator();
    self->field_0x38 = nullptr;
    self->field_0x40 = nullptr;
    self->vtable_0x48 = g_block_pool_vtable + 0x10;
    self->field_0x50 = nullptr;
    BlockFreeList_Construct(&self->sub_0x58);
    self->field_0x80 = 0;
    self->field_0x84 = 0;
    self->field_0x88 = nullptr;
    self->field_0x90 = nullptr;
    self->field_0x98 = 10;
    self->field_0x9c = 1;
    self->field_0xa0 = 3;
    self->alloc_0xa8 = GetDefaultAllocator();
}
