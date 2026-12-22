// Unit 2612 of tools/tu_map.py: an array of nine string ids built from a list of ids: every id starts
// empty, then, when the list fits, each of its ids is copied in order. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;
using base::global::StrIdBase;

// An empty id, creating the pool first when there is none.
static inline void MakeEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

// The nine ids.
struct UnkStrIds_lfadb10 {
    CStrId field_0x0[9];
};
static_assert(sizeof(UnkStrIds_lfadb10) == 0x48, "nine ids");

void fn_7100fadb10(void* self, const StrIdBase* ids, u64 count) {
    UnkStrIds_lfadb10* out = static_cast<UnkStrIds_lfadb10*>(self);
    for (CStrId& slot : out->field_0x0)
        MakeEmpty(&slot);
    if (static_cast<u32>(count) / 2 < 5) {
        u32 index = 0;
        for (u64 i = 0; i < count; ++i) {
            CStrId id = static_cast<const CStrId&>(ids[i]);
            out->field_0x0[index++] = id;
        }
    }
}
