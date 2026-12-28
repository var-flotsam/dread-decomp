// SCameraRailNode's unit: erase the 0x58-byte camera-rail node an index iterator names from a vector: destroy it,
// move each later node down one and destroy the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/SCameraRailNode.h"
#include "game/UnkTU341.h"
#include "types.h"

// The node's vtable-bearing view, used to destroy it.
struct UnkRailNode_lc08b48 {
    virtual void vf_0x0();
    virtual void vf_0x8();  // destroys
    u64 field_0x8;
    u32 field_0x10;
    u32 pad_0x14;
    UnkHalf_cu set;  // 0x18
};

// The same node as plain data, used to move it.
struct UnkRailNodeRaw_lc08b48 {
    void* vtable;
    u64 field_0x8;
    u32 field_0x10;
    u32 pad_0x14;
    UnkHalf_cu set;  // 0x18
};

static inline void MoveNode(UnkRailNodeRaw_lc08b48* d, UnkRailNodeRaw_lc08b48* s) {
    d->vtable = g_unk_7101aa2888 + 0x10;
    d->field_0x8 = s->field_0x8;
    d->field_0x10 = s->field_0x10;
    new (&d->set) UnkHalf_cu(static_cast<UnkHalf_cu&&>(s->set));
}

static inline void EraseAt_lc08b48(base::global::CRntVector<UnkRailNode_lc08b48>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].vf_0x8();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkRailNode_lc08b48* src = &self->data[i] + 1;
        MoveNode(reinterpret_cast<UnkRailNodeRaw_lc08b48*>(src - 1), reinterpret_cast<UnkRailNodeRaw_lc08b48*>(src));
        (&self->data[i] + 1)->vf_0x8();
    }
    self->count = self->count - 1;
}

void fn_7100c08b48(base::global::CRntVector<UnkRailNode_lc08b48>* self, const u32* it) {
    UnkRailNode_lc08b48* base = reinterpret_cast<UnkRailNode_lc08b48*>(self);
    u64 offset = (u64)*it * sizeof(UnkRailNode_lc08b48);
    UnkRailNode_lc08b48* p = reinterpret_cast<UnkRailNode_lc08b48*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_lc08b48(self, (u32)(p - base));
}
