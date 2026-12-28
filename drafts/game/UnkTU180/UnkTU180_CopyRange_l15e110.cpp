// UnkTU180: copies up to `count` words of `data` into a sub-range of one uniform block's current frame
// buffer, marking the block, its table and the global flag changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU172.h"
#include "game/UnkTU180.h"
#include "types.h"

extern "C" void* memcpy(void* dst, const void* src, u64 n);

struct UnkUniformBlock {
    u8 pad_0x00[0x38];
    u64 field_0x38;     // size in bytes
    void* buffers[10];  // one per frame
    u8 pad_0x90[0x40];
    u8 field_0xd0;      // changed
    u8 pad_0xd1[7];
};
static_assert(sizeof(UnkUniformBlock) == 0xd8);

struct UnkUniformRange {
    u8 pad_0x00[0x30];
    u32 offset;
    u32 size;
    u32 block;
    u8 pad_0x3c[4];
};
static_assert(sizeof(UnkUniformRange) == 0x40);

struct UnkUniformTable {
    u8 pad_0x00[0xa8];
    UnkUniformRange* ranges;
    UnkUniformBlock* blocks;
    u8 field_0xb8;  // changed
};

struct UnkUniformTables {
    UnkUniformTable* tables[3];
};

void fn_710015e110(UnkUniformTables* self, u32 kind, u64 handle, u32 count, const void* data) {
    if (!self || !handle)
        return;
    u32 index = (u32)(handle - 15);
    UnkUniformTable* table;
    switch (kind) {
    case 0:
        table = self->tables[0];
        break;
    case 1:
        table = self->tables[1];
        break;
    case 2:
        table = self->tables[2];
        break;
    default:
        table = nullptr;
        break;
    }
    UnkUniformRange* range = &table->ranges[index];
    UnkUniformBlock* blocks = table->blocks;
    u32 blockIndex = range->block;
    if (!blocks[blockIndex].field_0x38)
        return;
    u8* buffer = (u8*)blocks[blockIndex].buffers[fn_7100153da0()];
    u32 bytes = count * 4;
    memcpy(buffer + range->offset, data, bytes < range->size ? bytes : range->size);
    blocks[blockIndex].field_0xd0 = 1;
    table->field_0xb8 = 1;
    g_unk_716e2a3450 = 1;
}
