#pragma once

// CRntVector's Insert as the arrays of entries with their own copy, move or destructor have it: growing moves
// the elements over one by one, and appending and inserting in the middle each work out their own slot. (Arrays
// of plain entries: CRntVectorInsertValue.h.)
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

namespace base::global {

// Builds an element at `dst` from `source`. An element whose constructor is only known as a function has an
// overload of its own beside its type.
template <class T, class Arg>
static inline void ConstructElement(T* dst, Arg&& source) {
    new (dst) T(static_cast<Arg&&>(source));
}

// Allocates a block for new_capacity elements and moves the elements over, freeing the old one.
template <class T>
static inline void* MoveElementsToNewBlock(CRntVector<T>* v, u32 new_capacity) {
    void* block = v->allocator->Allocate((u64)new_capacity * sizeof(T), 8, v->flags);
    if (T* src = v->data) {
        T* dst = static_cast<T*>(block);
        for (u32 i = 0; i < v->count; ++i, ++dst, ++src) {
            ConstructElement(dst, static_cast<T&&>(*src));
            src->~T();
        }
        v->allocator->Free(v->data);
    }
    return block;
}

// Puts `value` in at `index`, shifting the elements after it up. Appending grows like CRntVector::PushBack,
// including its hang.
template <class T, class Arg>
static inline void InsertElement(CRntVector<T>* v, Arg&& value, u32 index) {
    u32 cap = v->capacity;
    u32 n = v->count;
    if (n == index) {
        void* block;
        u32 new_capacity = cap;
        if (cap <= n && v->step != 0)
            new_capacity = v->GrownCapacity(index);
        if ((s32)new_capacity <= (s32)index)
            for (;;) {
            }
        if (cap < new_capacity) {
            block = MoveElementsToNewBlock(v, new_capacity);
            index = v->count;
            v->data = static_cast<T*>(block);
            v->capacity = new_capacity;
        } else {
            block = v->data;
        }
        // Past the last element the block is raw memory still.
        u64 end = index;
        ConstructElement(static_cast<T*>(block) + end, static_cast<Arg&&>(value));
    } else {
        if (cap <= n && v->step != 0) {
            u32 grown = v->GrownCapacity(n);
            if (cap < grown) {
                void* block = MoveElementsToNewBlock(v, grown);
                n = v->count;
                v->data = static_cast<T*>(block);
                v->capacity = grown;
            }
        }
        for (u32 i = n - 1; i >= index; --i) {
            T* q = &v->data[i];
            ConstructElement(q + 1, static_cast<T&&>(*q));
            v->data[i].~T();
            if (i == 0)
                break;
        }
        ConstructElement(&v->data[index], static_cast<Arg&&>(value));
    }
    ++v->count;
}

}  // namespace base::global
