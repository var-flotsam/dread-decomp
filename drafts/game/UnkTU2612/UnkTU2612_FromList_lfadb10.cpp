// Unit 2612 of tools/tu_map.py: a fixed array of nine string ids built from a list of ids: every id starts
// empty, then, when the list fits, each of its ids is copied in order. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

// An empty id, creating the pool first when there is none.
static inline void MakeEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

// The nine ids.
struct UnkStrIds_lfadb10 {
    CStrId field_0x0;
    CStrId field_0x8;
    CStrId field_0x10;
    CStrId field_0x18;
    CStrId field_0x20;
    CStrId field_0x28;
    CStrId field_0x30;
    CStrId field_0x38;
    CStrId field_0x40;

    CStrId& operator[](u32 index) { return (&field_0x0)[index]; }
};
static_assert(sizeof(UnkStrIds_lfadb10) == 0x48, "nine ids");

void fn_7100fadb10(UnkStrIds_lfadb10* self, const CStrId* ids, u64 count) {
    MakeEmpty(&self->field_0x0);
    MakeEmpty(&self->field_0x8);
    MakeEmpty(&self->field_0x10);
    MakeEmpty(&self->field_0x18);
    MakeEmpty(&self->field_0x20);
    MakeEmpty(&self->field_0x28);
    MakeEmpty(&self->field_0x30);
    MakeEmpty(&self->field_0x38);
    MakeEmpty(&self->field_0x40);
    if (count <= 9) {
        for (u64 i = 0; i < count; ++i) {
            CStrId id = ids[i];
            (*self)[i] = id;
        }
    }
}
