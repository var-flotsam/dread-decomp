// CBreakableTileGroupComponent's unit (tools/tu_map.py): removes one record from an array of 0x48-byte
// records (each a name id and an array of polymorphic 0x40-byte entries): it is destroyed and the later
// ones move down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkElement_7100758e8c.h"
#include "types.h"

struct UnkTileRecord_l758e8c;

// Destroys the record at `index` and moves the later ones down by one.
void fn_7100758e8c(base::global::CRntVector<UnkTileRecord_l758e8c>* self_, u32 index) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkElement_7100758e8c>*>(self_);
    if (index < self->count) {
        self->data[index].~UnkElement_7100758e8c();
        for (u64 i = index; i < self->count - 1; ++i) {
            UnkElement_7100758e8c* at = &self->data[i];
            new (at) UnkElement_7100758e8c(static_cast<UnkElement_7100758e8c&&>(at[1]));
            (&self->data[i])[1].~UnkElement_7100758e8c();
        }
        self->count = self->count - 1;
    }
}
