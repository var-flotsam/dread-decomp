// CActor's unit (tools/tu_map.py): equality of two base::UnkVectors of 0x40-byte links; a copy of
// fn_710113192c (src/game/CSpawnPointComponent/CSpawnPointComponent_c3_1.cpp) that resolves a link
// with fn_710023b580 and fn_7100234f78. A link whose state (+0x30) is 1 is resolved first and its
// state set to 2; links are equal when their handles' targets (+0x10) are.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkGameLink_7101a20950.h"
#include "types.h"

struct UnkLink_b54a1;

bool fn_710024693c(base::global::CRntVector<UnkLink_b54a1>* a_links, base::global::CRntVector<UnkLink_b54a1>* b_links) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkGameLink_7101a20950>*>(a_links);
    auto* other = reinterpret_cast<base::global::CRntVector<UnkGameLink_7101a20950>*>(b_links);
    if (self->count != other->count)
        return false;
    for (u64 i = 0; i < self->count; ++i) {
        UnkGameLink_7101a20950& a = self->data[i];
        UnkGameLink_7101a20950& b = other->data[i];
        void* target = a.Target();
        if (b.Target() != target)
            return false;
    }
    return true;
}
