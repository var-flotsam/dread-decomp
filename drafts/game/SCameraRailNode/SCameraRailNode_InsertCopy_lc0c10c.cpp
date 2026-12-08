// SCameraRailNode's unit (tools/tu_map.py): inserts a copy of a camera-rail node (0x58 bytes: vtable,
// three words, a callback set) at an index of an array of them, moving the later nodes up one place
// (growing the array first when it is full); inserting at the end appends. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "game/SCameraRailNode.h"
#include "game/UnkCallbackSet_7101a20950.h"
#include "game/UnkRailNode_b43a3.h"
#include "game/UnkTU341.h"
#include "types.h"

// A node as its move constructor builds it: the vtable, the three words and the callback set moved over.
struct UnkRailNodeRaw_lc0c10c {
    void* vtable;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 pad_0x14;
    UnkHalf_cu set;
};

// A node as its copy constructor builds it.
struct UnkRailNodeCopy_lc0c10c {
    void* vtable;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 pad_0x14;
    UnkCallbackSet_7101a20950 set;
};

using UnkRailNodes_lc0c10c = base::global::CRntVector<UnkRailNode_b43a3>;

// Builds `dst` by moving `src` into it.
static inline void MoveNode(UnkRailNode_b43a3* dst, UnkRailNode_b43a3* src) {
    UnkRailNodeRaw_lc0c10c* d = reinterpret_cast<UnkRailNodeRaw_lc0c10c*>(dst);
    d->vtable = g_unk_7101aa2888 + 0x10;
    d->field_0x8 = src->field_0x8;
    d->field_0xc = src->field_0xc;
    d->field_0x10 = src->field_0x10;
    new (&d->set) UnkHalf_cu(static_cast<UnkHalf_cu&&>(src->set));
}

// Builds `dst` as a copy of `src`.
static inline void CopyNode(UnkRailNode_b43a3* dst, const UnkRailNode_b43a3* src) {
    UnkRailNodeCopy_lc0c10c* d = reinterpret_cast<UnkRailNodeCopy_lc0c10c*>(dst);
    const UnkRailNodeCopy_lc0c10c* s = reinterpret_cast<const UnkRailNodeCopy_lc0c10c*>(src);
    d->vtable = g_unk_7101aa2888 + 0x10;
    d->field_0x8 = s->field_0x8;
    d->field_0xc = s->field_0xc;
    d->field_0x10 = s->field_0x10;
    new (&d->set) UnkCallbackSet_7101a20950(s->set);
}

void fn_7100c0c10c(UnkInsertTarget* target, const UnkArgObj* obj, u32 value) {
    UnkRailNodes_lc0c10c* self = reinterpret_cast<UnkRailNodes_lc0c10c*>(target);
    const UnkRailNode_b43a3* node = reinterpret_cast<const UnkRailNode_b43a3*>(obj);
    u32 index = value;
    u32 n = self->count;
    if (n == index) {
        fn_7100c090cc(self, node);
        return;
    }
    if (self->capacity <= n && self->step != 0) {
        u32 grown = self->GrownCapacity(n);
        if (self->capacity < grown) {
            UnkRailNode_b43a3* fresh = static_cast<UnkRailNode_b43a3*>(
                self->allocator->Allocate((u64)grown * sizeof(UnkRailNode_b43a3), 8, self->flags));
            if (UnkRailNode_b43a3* src = self->data) {
                UnkRailNode_b43a3* dst = fresh;
                for (u32 i = 0; i < self->count; ++i) {
                    MoveNode(dst, src);
                    src->vf_0x8();
                    ++src;
                    ++dst;
                }
                self->allocator->Free(self->data);
            }
            n = self->count;
            self->data = fresh;
            self->capacity = grown;
        }
    }
    // The nodes from the last down to the index move up one place (the index runs through -1 when it is 0).
    for (u32 i = n - 1; i >= index; --i) {
        UnkRailNode_b43a3* q = &self->data[i];
        MoveNode(q + 1, q);
        self->data[i].vf_0x8();
        if (i == 0)
            break;
    }
    CopyNode(&self->data[index], node);
    ++self->count;
}
