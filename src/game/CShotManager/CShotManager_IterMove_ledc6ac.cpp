// build-flags: debug-info
// CShotManager's unit: move constructors of two collection iterators whose 0x40-byte elements are moved by
// fn_7100edb95c. Names are placeholders.
#include <new>

#include "base/UnkCollectionIter.h"
#include "types.h"

void fn_7100edb95c(void* self, void* other);

struct UnkShotElem_ledc6ac {
    u64 words[8];

    UnkShotElem_ledc6ac(UnkShotElem_ledc6ac&& other) { fn_7100edb95c(this, &other); }
};

static inline void MoveIter(void* dst, const void* src) {
    using Iter = base::UnkIterValue<UnkShotElem_ledc6ac, u64>;
    new (dst) Iter(static_cast<Iter&&>(*static_cast<Iter*>(const_cast<void*>(src))));
}

void fn_7100edc6ac(void* dst, const void* src) {
    MoveIter(dst, src);
}

void fn_7100edc93c(void* dst, const void* src) {
    MoveIter(dst, src);
}
