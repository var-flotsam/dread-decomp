// UnkTU180: copies up to `maxSize` bytes of `data` into the current frame's buffer of one uniform block
// and marks it changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU172.h"
#include "game/UnkTU180.h"
#include "game/UnkUniformTables.h"
#include "types.h"

extern "C" void* memcpy(void* dst, const void* src, u64 n);

void fn_710015dd00(UnkUniformTables* self, u32 kind, u64 handle, const void* data, u32 maxSize) {
    if (!handle)
        return;
    u32 index = static_cast<u32>(handle - 0xffff);
    if (!self)
        return;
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
    UnkUniformBlock* blocks = table->blocks;
    u64 size = blocks[index].field_0x38;
    if (!size)
        return;
    u32 count = static_cast<u32>(size);
    if (count > maxSize)
        count = maxSize;
    memcpy(blocks[index].buffers[fn_7100153da0()], data, count);
    blocks[index].field_0xd0 = 1;
    g_unk_716e2a3450 = 1;
}
