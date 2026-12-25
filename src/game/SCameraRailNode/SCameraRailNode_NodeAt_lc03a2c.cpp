// SCameraRailNode's unit: the 0x58-byte rail node at an index of an array of them, growing the array
// up to it with default nodes when the index is past the end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/SCameraRailNode.h"
#include "game/UnkCallbackBase.h"
#include "game/UnkTU341.h"
#include "types.h"

// The callback set a node holds (game/UnkCallbackSet_7101a20950.h's layout): a base with the callbacks,
// and the counted owner.
struct UnkRailCallbackBase_lc03a2c {
    void** vtable;
    OwnedErasedValueVector callbacks;
    u32 field_0x30;

    UnkRailCallbackBase_lc03a2c() : vtable(&g_unk_7101a20998[2]), field_0x30(0) {}
};

struct UnkRailCallbacks_lc03a2c : UnkRailCallbackBase_lc03a2c {
    UnkRefCounted* owner;

    UnkRailCallbacks_lc03a2c() {
        vtable = &g_unk_7101a20950[2];
        owner = nullptr;
    }
};
static_assert(sizeof(UnkRailCallbacks_lc03a2c) == 0x40, "UnkRailCallbacks_lc03a2c layout");

struct UnkRailNode_lc03a2c;

struct UnkRailNodeVtbl_lc03a2c {
    void* vf_0x0;
    void (*Destroy)(UnkRailNode_lc03a2c* self);
};

struct UnkRailNode_lc03a2c {
    const UnkRailNodeVtbl_lc03a2c* vtable =
        reinterpret_cast<const UnkRailNodeVtbl_lc03a2c*>(g_unk_7101aa2888 + 0x10);
    u32 field_0x8 = 0;
    u32 field_0xc = 0;
    u32 field_0x10 = 0;
    UnkRailCallbacks_lc03a2c set;

    UnkRailNode_lc03a2c() {}

    // Moves this node into the unused storage at `to`; the set moves with its own move constructor.
    void MoveTo(UnkRailNode_lc03a2c* to) {
        to->vtable = reinterpret_cast<const UnkRailNodeVtbl_lc03a2c*>(g_unk_7101aa2888 + 0x10);
        to->field_0x8 = field_0x8;
        to->field_0xc = field_0xc;
        to->field_0x10 = field_0x10;
        new (&to->set) UnkHalf_cu(reinterpret_cast<UnkHalf_cu&&>(set));
    }
};
static_assert(sizeof(UnkRailNode_lc03a2c) == 0x58, "UnkRailNode_lc03a2c layout");

using UnkRailNodes_lc03a2c = base::global::CRntVector<UnkRailNode_lc03a2c>;

// Moves the nodes into a new array of `n` and frees the old one.
static inline void Reallocate(UnkRailNodes_lc03a2c* self, u32 n) {
    auto* p = static_cast<UnkRailNode_lc03a2c*>(
        self->allocator->Allocate((u64)n * sizeof(UnkRailNode_lc03a2c), 8, self->flags));
    if (self->data) {
        UnkRailNode_lc03a2c* src = self->data;
        UnkRailNode_lc03a2c* dst = p;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
            src->MoveTo(dst);
            src->vtable->Destroy(src);
        }
        self->allocator->Free(self->data);
    }
    self->data = p;
    self->capacity = n;
}

// Appends default nodes until the array holds `n`; the capacity is there already.
static inline void FillTo(UnkRailNodes_lc03a2c* self, u32 n) {
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkRailNode_lc03a2c;
    self->count = n;
}

void* fn_7100c03a2c(void* target, u32 index) {
    auto* self = static_cast<UnkRailNodes_lc03a2c*>(target);
    if (self->grow_on_access && self->count <= index) {
        // First to the next multiple of the step, then to exactly index + 1 nodes.
        u32 cap = self->capacity;
        if (cap <= index && self->step != 0) {
            u32 grown = self->GrownCapacity(index);
            if (cap < grown) {
                Reallocate(self, grown);
                cap = grown;
            }
        }
        u32 n = index + 1;
        if (cap < n)
            Reallocate(self, n);
        FillTo(self, n);
    }
    return &self->data[index];
}
