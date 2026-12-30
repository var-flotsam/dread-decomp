// CGameBlackboard unit: its copy of the equality of two holders of an id and a keyed array of floats, held
// either in place or by reference (state 2).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntSmallDictionary.h"
#include "types.h"

struct UnkIdFloatsHolder_laed3a8;

using Floats = base::global::CRntSmallDictionary<u64, f32>;
using Pair = base::UnkIterValue<Floats, const void*>;

// The value of the key as the equality inlines it: a 64-bit index truncated to 32 bits, the arrays read once.
static inline const f32* FindWide(const Floats* self, const u64& key) {
    const f32* v = self->values;
    const u64* k = self->keys;
    for (u64 i = 0; i < self->count; ++i) {
        if (k[i] == key)
            return &v[(u32)i];
    }
    return &v[self->count];
}

static inline bool Equal(Pair* self, Pair* other) {
    const void*& x = self->Index();
    const void*& y = other->Index();
    if (x != y)
        return false;
    Floats& a = self->Element();
    Floats& b = other->Element();
    if (a.count != b.count)
        return false;
    for (u32 i = 0; i < a.count; ++i) {
        const f32* v = FindWide(&b, a.keys[i]);
        if (v == &b.values[b.count])
            return false;
        if (*v != a.values[i])
            return false;
    }
    return true;
}

bool fn_7100aed3a8(UnkIdFloatsHolder_laed3a8* self, UnkIdFloatsHolder_laed3a8* other) {
    return Equal(reinterpret_cast<Pair*>(self), reinterpret_cast<Pair*>(other));
}
