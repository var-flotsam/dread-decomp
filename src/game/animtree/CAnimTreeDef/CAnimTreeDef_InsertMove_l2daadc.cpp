// animtree::CAnimTreeDef's unit (tools/tu_map.py unit 401): moves a pair of string ids in at an index of
// an array of them (base::global::CRntVector's layout), moving the later pairs up one place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPair.h"
#include "base/global/CStrId.h"
#include "game/animtree/UnkIdPairArray_l2da8b8.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdPair_l2daadc;
struct UnkIdPairArray_l2daadc;

// Takes over the other's ids into storage that holds none; the other is left with empty ones.
static inline void MoveFrom(UnkStrIdPair* self, UnkStrIdPair& other) {
    CStrId::MoveConstruct(&self->first, other.first);
    CStrId::MoveConstruct(&self->second, other.second);
}

void fn_71002daadc(UnkIdPairArray_l2daadc* array, UnkIdPair_l2daadc* pair, u32 index) {
    auto* self = reinterpret_cast<UnkIdPairArray_l2da8b8*>(array);
    auto* value = reinterpret_cast<UnkStrIdPair*>(pair);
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
        MoveFrom(&self->data[self->count], *value);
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
        MoveFrom(&self->data[index], *value);
    }
    ++self->count;
}
