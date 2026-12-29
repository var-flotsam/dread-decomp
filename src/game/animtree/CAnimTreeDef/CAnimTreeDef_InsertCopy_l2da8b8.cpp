// animtree::CAnimTreeDef's unit (tools/tu_map.py unit 401): copies a pair of string ids in at an index of
// an array of them (base::global::CRntVector's layout), moving the later pairs up one place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkStrIdPair.h"
#include "base/global/CStrId.h"
#include "game/animtree/CAnimTreeDef.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdPair_l2da8b8;

// Takes over the other's ids into storage that holds none; the other is left with empty ones.
static inline void MoveFrom(UnkStrIdPair* self, UnkStrIdPair& other) {
    CStrId::MoveConstruct(&self->first, other.first);
    CStrId::MoveConstruct(&self->second, other.second);
}

struct UnkIdPairArray_l2da8b8 {
    UnkStrIdPair* data;
    u32 count;
    u32 capacity;
    u32 step;

    void Reserve(u32 n) { fn_71002da674(reinterpret_cast<UnkAnimTreeIdPairs_b49a1*>(this), n); }
};

void fn_71002da8b8(UnkIdPairArray_l2da8b8* self, const UnkIdPair_l2da8b8* pair, u32 index) {
    const UnkStrIdPair* value = reinterpret_cast<const UnkStrIdPair*>(pair);
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (n == index) {
        if (capacity <= n && self->step != 0)
            capacity = (index / self->step + 1) * self->step;
        // A capacity that does not grow past the index hangs, as in the original.
        if ((s32)capacity <= (s32)index)
            for (;;) {
            }
        self->Reserve(capacity);
        new (&self->data[self->count]) UnkStrIdPair(*value);
    } else {
        if (capacity <= n && self->step != 0)
            capacity = (n / self->step + 1) * self->step;
        self->Reserve(capacity);
        for (u32 i = self->count - 1; i >= index; --i) {
            UnkStrIdPair* q = &self->data[i];
            MoveFrom(&q[1], *q);
            self->data[i].~UnkStrIdPair();
            if (i == 0)
                break;
        }
        new (&self->data[index]) UnkStrIdPair(*value);
    }
    ++self->count;
}
