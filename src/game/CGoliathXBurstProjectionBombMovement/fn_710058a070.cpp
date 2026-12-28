// CGoliathXBurstProjectionBombMovement's unit: builds a pair of string ids from a short list of
// ids (at most two are taken).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

#include <stddef.h>

using base::global::CStrId;
using base::global::StrIdBase;

struct UnkStrIdPair_l58a070 {
    CStrId ids[2];
};

// An empty string id: the default constructor, inlined.
static inline void InitEmptyStrId(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710058a070(void* self, const StrIdBase* ids, size_t count) {
    UnkStrIdPair_l58a070* pair = static_cast<UnkStrIdPair_l58a070*>(self);
    for (u32 i = 0; i < 2; ++i)
        InitEmptyStrId(&pair->ids[i]);
    u64 n = static_cast<u32>(count);
    if (n < 3) {
        u32 i = 0;
        for (const StrIdBase* it = ids; it != ids + count; ++it, ++i) {
            CStrId id(static_cast<const CStrId&>(*it));
            pair->ids[i] = id;
        }
    }
}
