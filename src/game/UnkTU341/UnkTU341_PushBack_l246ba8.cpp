// UnkTU341 (tools/tu_map.py unit 341): appends a copy of a callback set (0x40 bytes: vtable, callback vector,
// state, refcounted owner) to a base::global::CRntVector of them, growing the array by moving the entries
// (fn_71002458a4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU341.h"
#include "types.h"

// The entry as a callback set (0x40 bytes). Its vtable is the callback base's (g_unk_7101a20998) while the base
// part is built and the set's own (g_unk_7101a20950) after.
struct UnkOwnedSet_l246ba8 {
    void** vtable;                     // 0x0
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                         // 0x30
    base::CountedRef owner;            // 0x38

    // Builds the base part: the callback base's vtable and an empty callback vector.
    UnkOwnedSet_l246ba8() : vtable(&g_unk_7101a20998[2]) {}

    // Makes this, of which only the base is built, a copy of `other`.
    void CopyFrom(const UnkOwnedSet_l246ba8& other) {
        state = 0;
        vtable = &g_unk_7101a20950[2];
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
    void Destroy() { reinterpret_cast<void (*)(UnkOwnedSet_l246ba8*)>(vtable[0])(this); }
};
static_assert(sizeof(UnkOwnedSet_l246ba8) == 0x40, "layout");

void fn_7100246ba8(base::global::CRntVector<UnkEntry_b41a1>* vector, const UnkEntry_b41a1* entry) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkOwnedSet_l246ba8>*>(vector);
    auto* value = reinterpret_cast<const UnkOwnedSet_l246ba8*>(entry);
    u32 n = self->count;
    u32 old_capacity = self->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && self->step != 0)
        new_capacity = (n / self->step + 1) * self->step;
    if ((s32)n >= (s32)new_capacity)  // hangs, as base::global::CRntVector::PushBack does
        for (;;) {
        }
    UnkOwnedSet_l246ba8* p;
    if (old_capacity < new_capacity) {
        p = static_cast<UnkOwnedSet_l246ba8*>(
            self->allocator->Allocate((u64)new_capacity * sizeof(UnkOwnedSet_l246ba8), 8, self->flags));
        if (UnkOwnedSet_l246ba8* src = self->data) {
            UnkOwnedSet_l246ba8* dst = p;
            for (u32 i = 0; i < self->count; ++i) {
                new (dst) UnkHalf_cu(static_cast<UnkHalf_cu&&>(*reinterpret_cast<UnkHalf_cu*>(src)));
                (src++)->Destroy();
                ++dst;
            }
            self->allocator->Free(self->data);
        }
        n = self->count;
        self->data = p;
        self->capacity = new_capacity;
    } else {
        p = self->data;
    }
    auto* e = reinterpret_cast<UnkOwnedSet_l246ba8*>(&p[n]);
    new (e) UnkOwnedSet_l246ba8;
    e->CopyFrom(*reinterpret_cast<const UnkOwnedSet_l246ba8*>(value));
    ++self->count;
}
