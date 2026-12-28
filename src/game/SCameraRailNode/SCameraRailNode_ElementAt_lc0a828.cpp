// SCameraRailNode's unit: the 0x50-byte element at an index of an array of them, growing the array up
// to it with default elements when the index is past the end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/SCameraRailNode.h"
#include "types.h"

struct UnkRailElem_lc0a828;

struct UnkRailElemVtbl_lc0a828 {
    void* vf_0x0;
    void (*Destroy)(UnkRailElem_lc0a828* self);
};

// Moving an element takes over its array; the words at 0x34 start at zero again.
struct UnkRailElem_lc0a828 {
    const UnkRailElemVtbl_lc0a828* vtable = reinterpret_cast<const UnkRailElemVtbl_lc0a828*>(&g_unk_7101aa28d8[2]);
    base::global::CRntVector<void*> field_0x8{0xf};
    bool field_0x30 = true;
    u32 field_0x34[6];

    UnkRailElem_lc0a828() : field_0x34() {}
    UnkRailElem_lc0a828(UnkRailElem_lc0a828&& other)
        : field_0x8(static_cast<base::global::CRntVector<void*>&&>(other.field_0x8)), field_0x30(other.field_0x30),
          field_0x34() {}
    ~UnkRailElem_lc0a828() { vtable->Destroy(this); }
};
static_assert(sizeof(UnkRailElem_lc0a828) == 0x50, "UnkRailElem_lc0a828 layout");

using UnkRailElems_lc0a828 = base::global::CRntVector<UnkRailElem_lc0a828>;

struct UnkIndexedEntry;
struct UnkIndexedTable;

// Appends default elements until the array holds `n`; the capacity is there already.
static inline void FillTo(UnkRailElems_lc0a828* self, u32 n) {
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkRailElem_lc0a828;
    self->count = n;
}

UnkIndexedEntry* fn_7100c0a828(UnkIndexedTable* table, u32 index) {
    auto* self = reinterpret_cast<UnkRailElems_lc0a828*>(table);
    if (self->grow_on_access && self->count <= index) {
        // First to the next multiple of the step, then to exactly index + 1 elements.
        u32 cap = self->capacity;
        if (cap <= index && self->step != 0) {
            u32 grown = self->GrownCapacity(index);
            if (cap < grown) {
                self->Reserve(grown);
                cap = grown;
            }
        }
        u32 n = index + 1;
        if (cap < n)
            self->Reserve(n);
        FillTo(self, n);
    }
    return reinterpret_cast<UnkIndexedEntry*>(&self->data[index]);
}
