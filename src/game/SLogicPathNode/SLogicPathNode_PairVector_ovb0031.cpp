// SLogicPathNode unit: an array (base::global::CRntVector, include/base/global/CRntVector.h) of 8-byte two-word
// elements whose moves copy each word bitwise (the original reloads the count and the array after
// each element store). fn_71010605cc copy-constructs such an array (the other's capacity reserved,
// then each element appended); fn_710106099c and fn_7101060bb4 move an element in at `index`,
// shifting the later ones up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkPathPair.h"
#include "types.h"

// Allocates new_capacity elements and moves the elements over, freeing the old array.
template <class T>
static inline T* MoveTo(base::global::CRntVector<T>* self, u32 new_capacity) {
    T* p = static_cast<T*>(self->allocator->Allocate((u64)new_capacity * sizeof(T), 8, self->flags));
    if (self->data) {
        T* src = self->data;
        T* dst = p;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
            new (dst) T(static_cast<T&&>(*src));
            src->~T();
        }
        self->allocator->Free(self->data);
    }
    return p;
}

__attribute__((flatten)) void fn_71010605cc(base::global::CRntVector<UnkPathPair>* self, const base::global::CRntVector<UnkPathPair>* other) {
    self->data = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = other->step;
    self->grow_on_access = other->grow_on_access;
    self->flags = other->flags;
    self->allocator = other->allocator;
    self->Reserve(other->capacity);
    for (const UnkPathPair *it = other->data, *end = it + other->count; it != end; ++it)
        self->PushBackCopy(*it);
}

// base::global::CRntVector::Insert with the new element's slot taken in each branch.
template <class T>
__attribute__((always_inline)) static inline void InsertAt(base::global::CRntVector<T>* self, T* value, u32 index) {
    u32 cap = self->capacity;
    u32 n = self->count;
    if (n == index) {
        u32 new_capacity = cap;
        if (cap <= n && self->step != 0)
            new_capacity = self->GrownCapacity(index);
        if ((s32)new_capacity <= (s32)index)
            for (;;) {
            }
        T* p;
        if (cap < new_capacity) {
            p = MoveTo(self, new_capacity);
            index = self->count;
            self->data = p;
            self->capacity = new_capacity;
        } else {
            p = self->data;
        }
        new (&p[index]) T(static_cast<T&&>(*value));
    } else {
        if (cap <= n && self->step != 0) {
            u32 grown = self->GrownCapacity(n);
            if (cap < grown) {
                T* p = MoveTo(self, grown);
                n = self->count;
                self->data = p;
                self->capacity = grown;
            }
        }
        for (u32 i = n - 1; i >= index; --i) {
            T* q = &self->data[i];
            new (q + 1) T(static_cast<T&&>(*q));
            self->data[i].~T();
            if (i == 0)
                break;
        }
        new (&self->data[index]) T(static_cast<T&&>(*value));
    }
    ++self->count;
}

void fn_710106099c(base::global::CRntVector<UnkPathPair>* self, UnkPathPair* value, u32 index) {
    InsertAt(self, value, index);
}

void fn_7101060bb4(base::global::CRntVector<UnkPathPair>* self, UnkPathPair* value, u32 index) {
    InsertAt(self, value, index);
}
