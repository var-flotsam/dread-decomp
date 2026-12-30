// CSubAreaManager unit (tools/tu_map.py): looks up the 0x18-byte entry with both keys in the list at +0x990
// (count +0x998) and copies its two floats out where they are positive (the second to `second`, the first to
// `first`); false when there is no such entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSubAreaMgr_b190.h"
#include "types.h"

bool CSubAreaManager_GetPositiveValuesByKeyPair(UnkSubAreaMgr_b190* self, const u64* key0, const u64* key1, f32* second, f32* first) {
    u64 k0 = *key0;
    u64 k1 = *key1;
    for (UnkEntry_leeb330 *e = self->field_0x990.data, *end = e + self->field_0x990.count; e != end; ++e) {
        if (reinterpret_cast<const u64&>(e->first) == k0 && reinterpret_cast<const u64&>(e->second) == k1) {
            if (e->field_0x10 > 0.0f)
                *first = e->field_0x10;
            if (e->field_0x14 > 0.0f)
                *second = e->field_0x14;
            return true;
        }
    }
    return false;
}
