// CCharClassCooldownXBossDamageShapesTrack's unit: replaces the track's list of string ids with the
// ids of the comma-separated parts of one string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkStrIdSplit.h"
#include "UnkLeftoverReg.h"

using base::global::CStrId;

// The first argument is not read.
struct UnkUpdateFn : UnkLeftoverReg {};

// The id at `index`, growing the ids to hold it (new ones empty) when they may grow.
static inline CStrId& GrowAt(base::UnkStrIdVec* ids, u32 index) {
    if (ids->field_0x14 && ids->count <= index) {
        u32 cap = ids->capacity;
        if (cap <= index && ids->step != 0)
            cap = (index / ids->step + 1) * ids->step;
        ids->Reserve(cap);
        ids->Reserve(index + 1);
        for (u32 k = ids->count; k < index + 1; ++k)
            new (&ids->data[k]) CStrId();
        ids->count = index + 1;
    }
    return ids->data[index];
}

void fn_7100c12c00(UnkUpdateFn, const CStrId* id, void* next) {
    base::UnkStrIdVec* ids = static_cast<base::UnkStrIdVec*>(next);

    UnkStrPieceList pieces;
    pieces.count = 0;
    pieces.head = nullptr;
    pieces.tail = nullptr;
    pieces.allocator = GetDefaultAllocator();
    pieces.flags = 0x13;
    pieces.vtable = g_unk_7101a74458 + 0x10;
    pieces.pool_vtable = g_block_pool_vtable + 0x10;
    pieces.pool_parent = nullptr;
    BlockFreeList_Construct(&pieces.blocks);
    pieces.field_0x68 = 0;
    pieces.field_0x6c = false;
    if (id->data != &g_string_pool->empty)
        fn_71007fcdf4(base::reflection::refl_RntStringOf(*id).data, ",", &pieces);

    for (u32 i = 0; i < ids->count; ++i)
        ids->data[i].Reset();
    ids->count = 0;

    u32 n = pieces.count;
    if (n != 0) {
        fn_71007fd04c(ids, n);
        for (u32 i = 0; i < n; ++i) {
            UnkStrPiece* piece = pieces.At(i);
            alignas(8) u8 raw[sizeof(CStrId)];
            CStrId* built = reinterpret_cast<CStrId*>(raw);
            CStrId_ConstructFromRntString(built, *reinterpret_cast<const base::global::CRntString*>(piece), true);
            CStrId& slot = GrowAt(ids, i);
            slot.Reset();
            slot.data = built->data;  // moved in; the built id is never destroyed
        }
    }
    fn_71007fd1dc(&pieces);
}
