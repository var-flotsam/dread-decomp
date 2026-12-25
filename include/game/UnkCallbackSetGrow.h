#pragma once

// CRntVector's GrowAt for the arrays of callback sets (0x40 bytes: game/UnkCallbackBase.h's base and a counted
// owner). The set classes differ in their vtable and in their out-of-line move constructor, which are the
// template arguments.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/ErasedValueVector.h"
#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "game/UnkArrayFill.h"
#include "game/UnkTU341.h"
#include "types.h"

// The part every callback set shares: its vtable (the base's while this part is built), the callbacks and a
// state.
struct UnkGrownSetBase {
    void** vtable;
    OwnedErasedValueVector callbacks;
    u32 field_0x30;

    UnkGrownSetBase() : vtable(&g_unk_7101a20998[2]), field_0x30(0) {}
};

template <void* (&Vtable)[]>
struct UnkGrownSet : UnkGrownSetBase {
    base::RefCounted* owner;

    UnkGrownSet() {
        vtable = &Vtable[2];
        owner = nullptr;
    }

    // The virtual destructor (slot 0).
    void Destroy() { reinterpret_cast<void (*)(UnkGrownSet*)>(vtable[0])(this); }
};

// Moves the sets into a new array of `n` and frees the old one.
template <void (*Move)(void* to, void* from), class Set>
static inline void ReallocateSets(base::global::CRntVector<Set>* self, u32 n) {
    static_assert(sizeof(Set) == 0x40, "callback set layout");
    auto* p = static_cast<Set*>(self->allocator->Allocate((u64)n * sizeof(Set), 8, self->flags));
    if (self->data) {
        Set* src = self->data;
        Set* dst = p;
        for (u32 i = 0; i < self->count; ++i) {
            Move(dst, src);
            (src++)->Destroy();
            ++dst;
        }
        self->allocator->Free(self->data);
    }
    self->data = p;
    self->capacity = n;
}

// The set at `index`; an index past the end first grows the array up to it with default sets.
template <void (*Move)(void* to, void* from), class Set>
static inline Set* SetAt(base::global::CRntVector<Set>* self, u32 index) {
    if (self->grow_on_access && self->count <= index) {
        // First to the next multiple of the step, then to exactly index + 1 sets.
        u32 cap = self->capacity;
        if (cap <= index && self->step != 0) {
            u32 grown = self->GrownCapacity(index);
            if (cap < grown) {
                ReallocateSets<Move>(self, grown);
                cap = grown;
            }
        }
        u32 n = index + 1;
        if (cap < n)
            ReallocateSets<Move>(self, n);
        FillTo(self, n);
    }
    return &self->data[index];
}
