// UnkTU180: copies up to `count` words into the uniform range at `location` of one stage's table, in
// the current frame's buffer, and marks the block, its table and the global flag changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU172.h"
#include "game/UnkTU180.h"
#include "game/UnkUniformTables.h"
#include "types.h"

extern "C" void* memcpy(void* dst, const void* src, u64 n);

static inline UnkUniformTable* TableForStage(UnkUniformTables* self, u32 stage) {
    switch (stage) {
    case 0:
        return self->tables[0];
    case 1:
        return self->tables[1];
    case 2:
        return self->tables[2];
    }
    return nullptr;
}

static inline void CopyRange(UnkUniformTables* self, u32 stage, u32 index, u32 count,
                             const s32* values) {
    if (!self)
        return;
    UnkUniformTable* table = TableForStage(self, stage);
    UnkUniformRange* range = &table->ranges[index];
    UnkUniformBlock* blocks = table->blocks;
    u32 blockIndex = range->block;
    if (!blocks[blockIndex].field_0x38)
        return;
    u8* target = static_cast<u8*>(blocks[blockIndex].buffers[fn_7100153da0()]) + range->offset;
    u32 bytes = count * 4;
    u32 limit = range->size;
    memcpy(target, values, bytes < limit ? bytes : limit);
    blocks[blockIndex].field_0xd0 = 1;
    table->field_0xb8 = 1;
    g_unk_716e2a3450 = 1;
}

void fn_710015e110(UnkUniformTables* state, u32 stage, u64 location, u32 count, const s32* values) {
    if (!location)
        return;
    CopyRange(state, stage, location - 15, count, values);
}
