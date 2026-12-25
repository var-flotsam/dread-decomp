// In the CHeatableShieldComponent unit: runs fn_710086e410 on each 0xd0-byte entry of the array at
// +0x40 (count at +0x50).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHeatableShieldEntries.h"
#include "game/UnkHeatableShieldEntry.h"
#include "game/UnkTU1323.h"
#include "types.h"

void CHeatableShieldComponent_ResetAllEntries(UnkHeatableShieldEntries* self) {
    for (UnkHeatableShieldEntry *p = self->data, *end = p + self->count; p != end; ++p)
        fn_710086e410(p);
}
