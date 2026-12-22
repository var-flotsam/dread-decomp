// SCameraRailNode's unit: the 0x50-byte element at an index of an array of them, growing the array up
// to it with default elements when the index is past the end. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/SCameraRailNode.h"
#include "types.h"

using base::math::CVector3D;

// Two points an element works out for itself: they start at zero and do not move with it.
struct UnkRailPoints_lc0a828 {
    CVector3D point0 = {};
    CVector3D point1 = {};

    UnkRailPoints_lc0a828() {}
};

struct UnkRailElem_lc0a828;

struct UnkRailElemVtbl_lc0a828 {
    void* vf_0x0;
    void (*Destroy)(UnkRailElem_lc0a828* self);
};

struct UnkRailElem_lc0a828 {
    const UnkRailElemVtbl_lc0a828* vtable = reinterpret_cast<const UnkRailElemVtbl_lc0a828*>(&g_unk_7101aa28d8[2]);
    base::global::CRntVector<void*> field_0x8{0xf};
    bool field_0x30 = true;
    UnkRailPoints_lc0a828 field_0x34;

    UnkRailElem_lc0a828() {}
    UnkRailElem_lc0a828(UnkRailElem_lc0a828&& other)
        : field_0x8(static_cast<base::global::CRntVector<void*>&&>(other.field_0x8)), field_0x30(other.field_0x30) {}
    ~UnkRailElem_lc0a828() { vtable->Destroy(this); }
};
static_assert(sizeof(UnkRailElem_lc0a828) == 0x50, "UnkRailElem_lc0a828 layout");

struct UnkIndexedEntry;
struct UnkIndexedTable;

UnkIndexedEntry* fn_7100c0a828(UnkIndexedTable* table, u32 index) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkRailElem_lc0a828>*>(table);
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
        for (u32 i = self->count; i < n; ++i)
            new (&self->data[i]) UnkRailElem_lc0a828;
        self->count = n;
    }
    return reinterpret_cast<UnkIndexedEntry*>(&self->data[index]);
}
