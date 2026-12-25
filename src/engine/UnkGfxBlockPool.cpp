// The device layer's pool of memory-block records (tools/tu_map.py unit 174, 0x7100153f40-
// 0x7100154538): 0x4000 records of 0x68 bytes in one allocation, and a table of pointers to them
// whose first g_unk_716e29ab40 entries are the live ones (src/game_lo/fn_71001541a0.cpp returns a
// record to the pool). fn_7100153f40 creates the pool during the device set-up (fn_71001587f0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU174.h"
#include "types.h"

// A record: only its flags are cleared here (bit 0 says which heap its block came from).
struct UnkGfxBlock {
    u8 unk_0x0[0x1c];
    u32 flags;  // 0x1c
    u8 unk_0x20[0x48];
};
static_assert(sizeof(UnkGfxBlock) == 0x68, "UnkGfxBlock layout");

constexpr u32 kGfxBlockCount = 0x4000;

// The record as src/game_lo/fn_71001541a0.cpp sees it, and the globals both files use.
struct UnkObj_71001541a0;
extern UnkGfxBlock* g_unk_716e29ab38;          // the records

// Creates the pool: every record cleared, every table entry pointing at its record, none live. The
// default allocator's free size is read before and after (the results are unused).
void fn_7100153f40() {
    GetDefaultAllocator()->GetFreeSize();
    auto* blocks = static_cast<UnkGfxBlock*>(AllocateArray(kGfxBlockCount * sizeof(UnkGfxBlock), 0x45));
    for (UnkGfxBlock *p = blocks, *end = blocks + kGfxBlockCount; p != end; ++p)
        p->flags = 0;
    g_unk_716e29ab38 = blocks;
    for (u32 i = 0; i < kGfxBlockCount; ++i)
        g_unk_716e27ab38[i] = reinterpret_cast<UnkObj_71001541a0*>(&blocks[i]);
    g_unk_716e29ab40 = 0;
    GetDefaultAllocator()->GetFreeSize();
}
