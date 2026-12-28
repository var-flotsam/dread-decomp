// Unit 181: copies `count` matrices for each of `arrayCount` array elements into the current frame's
// buffer of the uniform at `location` of one stage's table, and marks it changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "game/UnkTU172.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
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
static inline void SetMatrices(UnkUniformTables* state, u32 stage, u32 index, u32 count, u32 arrayCount,
                               const base::math::Matrix44* values) {
    if (!state)
        return;
    UnkUniformTable* table = TableOf(state, stage);
    UnkUniformRange* range = &table->ranges[index];
    UnkUniformBlock* blocks = table->blocks;
    u32 blockIndex = range->block;
    if (blocks[blockIndex].field_0x38) {
        UnkUniformBlock* block = &blocks[blockIndex];
        u8* target = static_cast<u8*>(block->buffers[fn_7100153da0()]) + range->offset;
        u32 bytes = count * arrayCount * 16;
        u32 limit = range->size * arrayCount;
        memcpy(target, values, bytes < limit ? bytes : limit);
        block->field_0xd0 = 1;
        table->field_0xb8 = 1;
        g_unk_716e2a3450 = 1;
    }
}

void fn_710015e4b0(UnkUniformTables* state, u32 stage, u64 location, u32 count, u32 arrayCount,
                   const base::math::Matrix44* values, u32 unused) {
    if (location)
        SetMatrices(state, stage, location - 15, count, arrayCount, values);
}
