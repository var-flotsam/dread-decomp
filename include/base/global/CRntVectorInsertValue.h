#pragma once

// CRntVector's Insert as the arrays of two-word plain entries have it (fn_7100668014, fn_710075f260 and
// their moved twins fn_71006681d4 and fn_710075f0a0): appending stores a copy of the value made at that
// point, while inserting in the middle constructs the entry from the value itself. The two stores are
// therefore separate statements, where CRntVector::Insert has one after both branches.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

namespace base::global {

// Puts `value` in at `index`, shifting the elements after it up. Appending grows like CRntVector::PushBack,
// including its hang.
template <class T, class Arg>
static inline void InsertValue(CRntVector<T>* v, Arg&& value, u32 index) {
    static_assert(__is_trivially_copyable(T), "the shifted elements are not destroyed");
    u32 cap = v->capacity;
    u32 n = v->count;
    if (n == index) {
        u32 new_capacity = cap;
        if (cap <= n && v->step != 0)
            new_capacity = v->GrownCapacity(index);
        if ((s32)new_capacity <= (s32)index)
            for (;;) {
            }
        v->Reserve(new_capacity);
        index = v->count;
        v->data[index] = T(value);
    } else {
        if (cap <= n && v->step != 0) {
            v->Reserve(v->GrownCapacity(n));
            n = v->count;
        }
        for (u32 i = n - 1; i >= index; --i) {
            T* q = &v->data[i];
            new (q + 1) T(static_cast<T&&>(*q));
            if (i == 0)
                break;
        }
        new (&v->data[index]) T(static_cast<Arg&&>(value));
    }
    ++v->count;
}

}  // namespace base::global
