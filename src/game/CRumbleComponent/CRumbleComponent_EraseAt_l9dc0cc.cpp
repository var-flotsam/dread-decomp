// CRumbleComponent's unit (tools/tu_map.py unit 1500): removing one record from the component's
// record list (+0x48, a base::global::CRntVector of 0x68-byte records): it is destroyed and the later
// ones move down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkRumbleEntry_ovb0083.h"
#include "game/UnkRumbleStrId_ovb0083.h"
#include "game/UnkRumbleTarget_ovb0083.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

static_assert(sizeof(UnkRumbleEntry_ovb0083) == 0x68, "UnkRumbleEntry_ovb0083 layout");

using UnkRumbleEntries_ovb0083 = base::global::CRntVector<UnkRumbleEntry_ovb0083>;

// Destroys the entry at `index` and moves the later ones down by one.
void fn_71009dc0cc(UnkRumbleEntries_ovb0083* self, u32 index) {
    if (index < self->count) {
        self->data[index].~UnkRumbleEntry_ovb0083();
        for (u64 i = index; i < self->count - 1; ++i) {
            UnkRumbleEntry_ovb0083* at = &self->data[i];
            new (at) UnkRumbleEntry_ovb0083(static_cast<UnkRumbleEntry_ovb0083&&>(at[1]));
            (&self->data[i])[1].~UnkRumbleEntry_ovb0083();
        }
        self->count = self->count - 1;
    }
}
