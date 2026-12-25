// Unit 322 (no reliable name): growing the capacity of a vector of refcounted pointers; each element
// is copied into the new array and the old one released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkRef.h"
#include "game/UnkTU322.h"
#include "types.h"

void fn_710021d238(base::global::CRntVector<UnkRef>* vec, u32 n) {
    if (vec->capacity < n) {
        auto* p = static_cast<UnkRef*>(vec->allocator->Allocate((u64)n * sizeof(UnkRef), 8, vec->flags));
        if (vec->data) {
            UnkRef* src = vec->data;
            UnkRef* dst = p;
            for (u32 i = 0; i < vec->count; ++i, ++dst, ++src) {
                new (dst) UnkRef();
                if (src->ptr) {
                    *dst = *src;
                    src->~UnkRef();
                }
            }
            vec->allocator->Free(vec->data);
        }
        vec->data = p;
        vec->capacity = n;
    }
}
