// UnkTU2523 (tools/tu_map.py unit 2523): inserts a copy of a callback set at an index of a
// base::global::CRntVector of them, moving the later entries up one place (growing the array first when it
// is full); inserting at the end appends through fn_7100d8865c. Names and layouts are placeholders.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CDemolitionBlockComponent.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkOwnedSet_ld8865c {
    virtual ~UnkOwnedSet_ld8865c();
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                       // 0x30
    base::CountedRef owner;        // 0x38

    // Makes this (just constructed) a copy of `other`.
    void CopyFrom(const UnkOwnedSet_ld8865c& other) {
        state = 0;
        *reinterpret_cast<char**>(this) = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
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
};
static_assert(sizeof(UnkOwnedSet_ld8865c) == 0x40, "layout");

void fn_7100d8896c(base::global::CRntVector<UnkEntry_b43a3>* vector, const UnkEntry_b43a3* entry, u32 index) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkOwnedSet_ld8865c>*>(vector);
    auto* value = reinterpret_cast<const UnkOwnedSet_ld8865c*>(entry);
    u32 n = self->count;
    if (n == index) {
        fn_7100d8865c(vector, entry);
        return;
    }
    if (self->capacity <= n && self->step != 0) {
        u32 capacity = self->GrownCapacity(n);
        if (self->capacity < capacity) {
            UnkOwnedSet_ld8865c* fresh = static_cast<UnkOwnedSet_ld8865c*>(
                self->allocator->Allocate((u64)capacity * sizeof(UnkOwnedSet_ld8865c), 8, self->flags));
            if (UnkOwnedSet_ld8865c* src = self->data) {
                UnkOwnedSet_ld8865c* dst = fresh;
                for (u32 i = 0; i < self->count; ++i) {
                    fn_71007b1928(dst, src);
                    (src++)->~UnkOwnedSet_ld8865c();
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
        UnkOwnedSet_ld8865c* from = &self->data[i];
        fn_71007b1928(from + 1, from);
        self->data[i].~UnkOwnedSet_ld8865c();
        if (i == 0)
            break;
    }
    UnkOwnedSet_ld8865c* e = &self->data[index];
    new (e) UnkOwnedSet_ld8865c;
    e->CopyFrom(*value);
    ++self->count;
}
