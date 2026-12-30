// CLightsDef's unit (tools/tu_map.py): removes the 0x60-byte record at an index of the unit's array
// (base::global::CRntVector's layout): it is destroyed and the later records move down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CLightsDef.h"
#include "game/UnkLightsArray_b42a3.h"
#include "game/UnkLightsElem_7100d9b18c.h"
#include "game/UnkLightsElem_b42a3.h"
#include "types.h"

static inline UnkLightsElem_7100d9b18c* Records(UnkLightsArray_b42a3* self) {
    return reinterpret_cast<UnkLightsElem_7100d9b18c*>(self->data);
}

// As src/game/CLightsDef/UnkEraseAtIter_A6_b67.cpp declares it: the same array.
struct UnkCollection_Lights_A6_b67;

// Destroys the record at `index` and moves the later ones down by one.
void fn_7100d9ec8c(UnkCollection_Lights_A6_b67* collection, u32 index) {
    UnkLightsArray_b42a3* self = reinterpret_cast<UnkLightsArray_b42a3*>(collection);
    if (index < self->count) {
        Records(self)[index].~UnkLightsElem_7100d9b18c();
        for (u64 i = index; i < self->count - 1; ++i) {
            UnkLightsElem_7100d9b18c* at = &Records(self)[i];
            new (at) UnkLightsElem_7100d9b18c(static_cast<UnkLightsElem_7100d9b18c&&>(at[1]));
            (&Records(self)[i])[1].~UnkLightsElem_7100d9b18c();
        }
        self->count = self->count - 1;
    }
}
