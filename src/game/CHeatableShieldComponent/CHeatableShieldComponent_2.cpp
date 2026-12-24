// In the CHeatableShieldComponent unit: runs fn_710086e410 on each 0xd0-byte entry of the array at
// +0x40 (count at +0x50). Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkHeatableShieldEntries.h"
#include "game/UnkHeatableShieldEntry.h"
#include "game/UnkTU1323.h"
#include "types.h"

void CHeatableShieldComponent_ResetAllEntries(UnkHeatableShieldEntries* self) {
    for (UnkHeatableShieldEntry *p = self->data, *end = p + self->count; p != end; ++p)
        fn_710086e410(p);
}
