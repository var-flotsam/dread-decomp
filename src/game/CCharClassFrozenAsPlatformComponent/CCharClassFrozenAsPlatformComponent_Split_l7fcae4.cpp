// CCharClassFrozenAsPlatformComponent's unit: replaces a list of string ids with the ids of the
// comma-separated parts of one string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkStrIdSplit.h"
#include "UnkLeftoverReg.h"

using base::global::CStrId;

// The first argument is not read.
struct UnkUpdateFn : UnkLeftoverReg {};

// The id at `index`, growing the ids to hold it (new ones empty) when they may grow.
static inline CStrId& GrowAt(base::UnkStrIdVec* v, u32 index) {
    if (v->field_0x14 && v->count <= index) {
        u32 cap = v->capacity;
        if (cap <= index && v->step != 0)
            cap = (index / v->step + 1) * v->step;
        v->Reserve(cap);
        v->Reserve(index + 1);
        for (u32 k = v->count; k < index + 1; ++k)
            new (&v->data[k]) CStrId();
        v->count = index + 1;
    }
    return v->data[index];
}

// One text for fn_71007fcae4 and its exact copies fn_7100cfca0c, fn_7100d1f764, the same code at other addresses:
#define COPIES_OF_FN_71007FCAE4(addr)                                                                                  \
    void fn_##addr(UnkUpdateFn, const CStrId* name, void* next) {                                                      \
        base::UnkStrIdVec* out = static_cast<base::UnkStrIdVec*>(next);                                                \
                                                                                                                       \
        UnkStrPieceList list;                                                                                          \
        list.count = 0;                                                                                                \
        list.head = nullptr;                                                                                           \
        list.tail = nullptr;                                                                                           \
        list.allocator = GetDefaultAllocator();                                                                        \
        list.flags = 0x13;                                                                                             \
        list.vtable = g_unk_7101a74458 + 0x10;                                                                         \
        list.pool_vtable = g_block_pool_vtable + 0x10;                                                                 \
        list.pool_parent = nullptr;                                                                                    \
        BlockFreeList_Construct(&list.blocks);                                                                         \
        list.field_0x68 = 0;                                                                                           \
        list.field_0x6c = false;                                                                                       \
        if (name->data != &g_string_pool->empty)                                                                       \
            fn_71007fcdf4(base::reflection::refl_RntStringOf(*name).data, ",", &list);                                 \
                                                                                                                       \
        for (u32 i = 0; i < out->count; ++i)                                                                           \
            out->data[i].Reset();                                                                                      \
        out->count = 0;                                                                                                \
                                                                                                                       \
        u32 n = list.count;                                                                                            \
        if (n != 0) {                                                                                                  \
            fn_71007fd04c(out, n);                                                                                     \
            for (u32 i = 0; i < n; ++i) {                                                                              \
                UnkStrPiece* piece = list.At(i);                                                                       \
                alignas(8) u8 raw[sizeof(CStrId)];                                                                     \
                CStrId* built = reinterpret_cast<CStrId*>(raw);                                                        \
                CStrId_ConstructFromRntString(built, *reinterpret_cast<const base::global::CRntString*>(piece), true); \
                CStrId& slot = GrowAt(out, i);                                                                         \
                slot.Reset();                                                                                          \
                slot.data = built->data; /* moved in; the built id is never destroyed */                               \
            }                                                                                                          \
        }                                                                                                              \
        fn_71007fd1dc(&list);                                                                                          \
    }
COPIES_OF_FN_71007FCAE4(71007fcae4)
COPIES_OF_FN_71007FCAE4(7100cfca0c)
COPIES_OF_FN_71007FCAE4(7100d1f764)
