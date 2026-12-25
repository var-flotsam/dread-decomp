// UnkTU180: copies `count` words of each of `stride` elements into a uniform range of the current
// frame's buffer (clamped to the range's size times `stride`) and marks the block, its table and
// the global flag changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "game/UnkTU172.h"
#include "game/UnkTU180.h"
#include "game/UnkUniformTables.h"
#include "types.h"

// The table of stage 0, 1 or 2; none for any other stage.
static inline UnkUniformTable* TableOf(UnkUniformTables* state, u32 stage) {
    switch (stage) {
    case 0:
        return state->tables[0];
    case 1:
        return state->tables[1];
    case 2:
        return state->tables[2];
    }
    return nullptr;
}

// Sets range `index` of the stage's table, up to the range's size.
static inline void SetWords(UnkUniformTables* state, u32 stage, u32 index, u32 count, u32 stride, const void* data) {
    if (!state)
        return;
    UnkUniformTable* table = TableOf(state, stage);
    UnkUniformRange* range = &table->ranges[index];
    UnkUniformBlock* blocks = table->blocks;
    u32 blockIndex = range->block;
    if (blocks[blockIndex].field_0x38) {
        UnkUniformBlock* block = &blocks[blockIndex];
        u8* target = static_cast<u8*>(block->buffers[fn_7100153da0()]) + range->offset;
        u32 bytes = count * stride * 4;
        u32 limit = range->size * stride;
        memcpy(target, data, bytes < limit ? bytes : limit);
        block->field_0xd0 = 1;
        table->field_0xb8 = 1;
        g_unk_716e2a3450 = 1;
    }
}

void fn_710015e2d0(UnkUniformTables* self, u32 kind, u64 handle, u32 count, u32 stride, const void* data) {
    if (handle)
        SetWords(self, kind, handle - 15, count, stride, data);
}
