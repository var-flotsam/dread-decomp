// UnkTU2506 (tools/tu_map.py unit 2506): links two ids both ways in a dictionary of flag masks: b's
// flags join a's mask and a's join b's, adding either id that has no mask yet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "types.h"

using base::global::CRntSmallDictionary;

typedef CRntSmallDictionary<u32, u32> UnkMaskMap_ld49144;

struct UnkManager_7100863a8c;

// The manager as far as its masks.
struct UnkMaskOwner_ld49144 {
    u8 pad_0x0[0xa0];
    UnkMaskMap_ld49144 masks;  // 0xa0
};

static inline bool Contains(UnkMaskMap_ld49144& map, u32 key) { return map.Find(key) != map.End(); }

// Adds a key that is not there yet.
static inline void Insert(UnkMaskMap_ld49144& map, u32 key, u32 value) {
    if (map.count == map.capacity)
        map.Grow(map.count + map.step);
    map.keys[map.count] = key;
    map.values[map.count] = value;
    ++map.count;
}

void fn_7100d49144(UnkManager_7100863a8c* self, u32 a, u32 b) {
    UnkMaskMap_ld49144& masks = reinterpret_cast<UnkMaskOwner_ld49144*>(self)->masks;
    if (Contains(masks, a)) {
        u32 mask = *masks.Find(a) | b;
        *masks.Find(a) = mask;
    } else {
        Insert(masks, a, b);
    }
    if (Contains(masks, b)) {
        u32 mask = *masks.Find(b) | a;
        *masks.Find(b) = mask;
    } else {
        Insert(masks, b, a);
    }
}
