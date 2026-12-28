// UnkTU180: writes a bool as a 0 or all-ones word into the uniform range at `location` of one stage's
// table, in the current frame's buffer, and marks the block, its table and the global flag changed.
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

static inline void SetBool(UnkUniformTables* state, u32 stage, u32 index, bool value) {
    if (!state)
        return;
    UnkUniformTable* table = TableForStage(state, stage);
    UnkUniformRange* range = &table->ranges[index];
    UnkUniformBlock* blocks = table->blocks;
    u32 blockIndex = range->block;
    if (!blocks[blockIndex].field_0x38)
        return;
    s32 setWord = -1;
    s32 clearWord = 0;
    const s32* source = value ? &setWord : &clearWord;
    u8* target = static_cast<u8*>(blocks[blockIndex].buffers[fn_7100153da0()]) + range->offset;
    u32 size = range->size;
    memcpy(target, source, size > 4 ? size : 4);
    blocks[blockIndex].field_0xd0 = 1;
    table->field_0xb8 = 1;
    g_unk_716e2a3450 = 1;
}

void fn_710015e020(UnkUniformTables* state, u32 stage, u64 location, bool value) {
    if (!location)
        return;
    SetBool(state, stage, location - 15, value);
}
