// UnkTU2523 (tools/tu_map.py unit 2523): inserts a copy of a callback set at an index of a
// base::global::CRntVector of them, moving the later entries up one place (growing the array first when it
// is full); inserting at the end appends through fn_7100d8865c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CDemolitionBlockComponent.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU341.h"
#include "types.h"

// A callback set (0x40 bytes). Its vtable is the callback base's (g_unk_7101a20998) while the base part is
// built and the set's own (g_unk_7101a33fa0) after; the first slot of either is the destructor.
struct UnkOwnedSet_ld8896c {
    void** vtable;                     // 0x0
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                         // 0x30
    base::CountedRef owner;            // 0x38

    // Builds the base part: the callback base's vtable and an empty callback vector.
    UnkOwnedSet_ld8896c() : vtable(&g_unk_7101a20998[2]) {}

    // Makes this (just constructed) a copy of `other`, with the set's own vtable.
    void CopyFrom(const UnkOwnedSet_ld8896c& other) {
        state = 0;
        vtable = &g_unk_7101a33fa0[2];
        owner.ptr = nullptr;
        if (base::RefCounted* p = other.owner.ptr) {
            ++p->ref_count;
            if (base::RefCounted* old = owner.ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            owner.ptr = p;
        }
        state = other.state;
        fn_710023b29c(&callbacks, &other.callbacks);
    }

    // Destroys this through its vtable.
    void Destroy() { reinterpret_cast<void (*)(UnkOwnedSet_ld8896c*)>(vtable[0])(this); }
};
static_assert(sizeof(UnkOwnedSet_ld8896c) == 0x40, "layout");

void fn_7100d8896c(base::global::CRntVector<UnkEntry_b43a3>* vector, const UnkEntry_b43a3* entry, u32 index) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkOwnedSet_ld8896c>*>(vector);
    auto* value = reinterpret_cast<const UnkOwnedSet_ld8896c*>(entry);
    u32 n = self->count;
    if (n == index) {
        fn_7100d8865c(vector, entry);
        return;
    }
    if (self->capacity <= n && self->step != 0) {
        u32 capacity = self->GrownCapacity(n);
        if (self->capacity < capacity) {
            UnkOwnedSet_ld8896c* fresh = static_cast<UnkOwnedSet_ld8896c*>(
                self->allocator->Allocate((u64)capacity * sizeof(UnkOwnedSet_ld8896c), 8, self->flags));
            if (UnkOwnedSet_ld8896c* src = self->data) {
                UnkOwnedSet_ld8896c* dst = fresh;
                for (u32 i = 0; i < self->count; ++i) {
                    fn_71007b1928(dst, src);
                    (src++)->Destroy();
                    ++dst;
                }
                self->allocator->Free(self->data);
            }
            n = self->count;
            self->data = fresh;
            self->capacity = capacity;
        }
    }
    // The entries from the last down to the index move up one place (the index runs through -1 when it is 0).
    for (u32 i = n - 1; i >= index; --i) {
        UnkOwnedSet_ld8896c* from = &self->data[i];
        fn_71007b1928(from + 1, from);
        self->data[i].Destroy();
        if (i == 0)
            break;
    }
    UnkOwnedSet_ld8896c* e = &self->data[index];
    new (e) UnkOwnedSet_ld8896c;
    e->CopyFrom(*value);
    ++self->count;
}
