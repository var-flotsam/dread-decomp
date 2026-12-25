// Unit 2553 of tools/tu_map.py (no reliable name; hint CGameManager::CTunableGameManager): resetting a
// string-id keyed map and its block pool.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::global::CStrId;

// ---- fn_7100de7c70: the map's nodes released and freed, its buckets cleared, then the block pool reset.
struct UnkIdMapOwner_o0312 {
    base::global::CRntDictionary<CStrId, u64> map;  // 0x0
    void* pool_vtable;         // 0x48
    base::IAllocator* pool_allocator;  // 0x50
    u8 pool_list[0x20];                  // 0x58
    void* pool_block;                    // 0x78
    u8 pad_0x80[4];
    u8 field_0x84;
};
static_assert(__builtin_offsetof(UnkIdMapOwner_o0312, field_0x84) == 0x84, "layout");

void fn_7100e05f58(char* self);

void fn_7100de7c70(char* self_) {
    UnkIdMapOwner_o0312* self = reinterpret_cast<UnkIdMapOwner_o0312*>(self_);
    self->field_0x84 = 1;
    self->map.Clear();
    self->map.allocator = nullptr;
    void* block = self->pool_block;
    self->pool_vtable = g_block_pool_vtable + 0x10;
    if (block) {
        BlockFreeList_Reset(reinterpret_cast<BlockFreeList*>(self->pool_list));
        self->pool_allocator->Free(block);
        self->pool_allocator = nullptr;
    }
    fn_7100e05f58(self_);
}
