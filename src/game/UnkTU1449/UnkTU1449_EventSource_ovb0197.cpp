// Unit 1449 of tools/tu_map.py (no name hint): the destructor and deleting destructor of an event source
// (vtable g_unk_7101a85bd8: a weak-link listener at +0x258, three callback-slot groups at +0xe0, +0x150 and
// +0x1c0, a record at +0x30, then the base with the reflected value at +0x18; the same shape as
// src/game/UnkUnit1452/UnkEventHolder_Dtor_A4_b74.cpp), and the constructor of a string-id vector from an
// array of ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkAnimationListenerView.h"
#include "game/UnkTU1449.h"
#include "game/UnkValueEventBase.h"
#include "game/UnkVtableRecord_0x28.h"
#include "game_s2/WeakHandle.h"

#include "base/global/CStrId.h"
#include "types.h"

namespace {

struct UnkSlots_b0197 : UnkValueEventBase {
    void* slots[8];

    void Destroy(void** vt) {
        slots[7] = nullptr;
        slots[6] = nullptr;
        slots[5] = nullptr;
        slots[4] = nullptr;
        slots[3] = nullptr;
        slots[0] = nullptr;
        slots[1] = nullptr;
        slots[2] = nullptr;
        DestroyBase(vt);
    }
};

}  // namespace

struct UnkEventHolder_b0197 : UnkValueEventBase {
    UnkVtableRecord_0x28 field_0x30;
    u8 pad_0x58[0x88];
    UnkSlots_b0197 field_0xe0;
    UnkSlots_b0197 field_0x150;
    UnkSlots_b0197 field_0x1c0;
    u8 pad_0x230[0x28];
    UnkAnimationListenerView listener_0x258;
};
static_assert(__builtin_offsetof(UnkEventHolder_b0197, listener_0x258) == 0x258, "layout");

static inline void Destroy_b0197(UnkEventHolder_b0197* self) {
    self->vtable = g_unk_7101a85bd8 + 2;
    UnkAnimationListenerView* listener = &self->listener_0x258;
    listener->vtable = g_unk_7101a22d48 + 2;
    WeakHandle* link = listener->link;
    if (link) {
        if (UnkWeakTarget* owner = link->target) {
            fn_710117b3f0(owner, listener);
            link = listener->link;
        }
        if (link && --link->ref_count == 0)
            link->vf_0x10();
    }
    self->field_0x1c0.Destroy(g_unk_7101a85d58);
    self->field_0x150.Destroy(g_unk_7101a85d58);
    self->field_0xe0.Destroy(g_unk_7101a85d58);
    self->field_0x30.Destroy(g_unk_7101a85db0);
    self->DestroyBase(g_unk_7101a85c80);
}

void fn_710097e4d8(UnkEventHolder_b0197* self) {
    Destroy_b0197(self);
}

void fn_710097e5ec(UnkEventHolder_b0197* self) {
    Destroy_b0197(self);
    fn_7100083c00(self);
}


// The string-id vector built from an array of ids (an initializer list: pointer and size), a
// growth step, an allocator (the default one when none is given) and the allocation flags.
void ConstructStrIdVectorFromIdArray(base::UnkStrIdVec* self, const base::global::CStrId* ids, u64 size, u32 step,
                   base::IAllocator* allocator, u32 flags) {
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = step;
    self->field_0x14 = step != 0;
    self->flags = flags;
    self->allocator = allocator ? allocator : GetDefaultAllocator();
    self->Reserve(size);
    for (const base::global::CStrId *p = ids, *end = ids + size; p != end; ++p) {
        base::global::CStrId id = *p;
        self->PushBack(id);
    }
}
