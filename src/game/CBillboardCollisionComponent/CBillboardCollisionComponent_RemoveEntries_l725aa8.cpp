// CBillboardCollisionComponent's unit (tools/tu_map.py): taking every occurrence of an entry out of the
// flat map at +0x140.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkTU67.h"
#include "types.h"

struct UnkBillboardInfo_l725aa8 {
    u8 pad_0x0[0x20];
    u32 id;  // 0x20
};

struct UnkBillboardKey_l725aa8 {
    u8 pad_0x0[0x10];
    UnkBillboardInfo_l725aa8* info;  // 0x10
};

// A flat map: values, their keys and the shared count.
struct UnkBillboardMap_l725aa8 {
    UnkEntry** values;
    UnkBillboardKey_l725aa8** keys;
    u32 count;

    UnkEntry** End() { return &values[count]; }
    UnkEntry** Find(const UnkEntry* value) {
        for (u64 i = 0; i < count; ++i) {
            if (values[i] == value)
                return &values[i];
        }
        return End();
    }
    // The last pair takes the place of the one at `index`.
    void Erase(u32 index) {
        if (count - 1 != index) {
            new (&values[index]) UnkEntry*(values[count - 1]);
            new (&keys[index]) UnkBillboardKey_l725aa8*(keys[count - 1]);
        }
        --count;
    }
};

struct UnkBillboardCollision_l725aa8 {
    u8 pad_0x0[0x140];
    UnkBillboardMap_l725aa8 map;  // 0x140
    u8 pad_0x158[0x10];
    base::global::CRntVector<UnkEntry*> removed;  // 0x168
    base::global::CRntVector<u32> counters;       // 0x190
};

struct UnkBillboard_l31a460;
struct UnkWeakTarget;

// Takes `target` out of the map as often as it is there: each time it goes on the removed list, its
// key's counter drops, it is switched off, and the last pair takes its place.
void fn_7100725aa8(UnkBillboard_l31a460* component, UnkWeakTarget* target) {
    UnkBillboardCollision_l725aa8* self = reinterpret_cast<UnkBillboardCollision_l725aa8*>(component);
    UnkEntry* entry = reinterpret_cast<UnkEntry*>(target);
    UnkBillboardMap_l725aa8& map = self->map;
    UnkEntry** p = map.Find(entry);
    while (p != map.End()) {
        self->removed.PushBack(entry);
        --*fn_710008c504(&self->counters, map.keys[(u32)(p - map.values)]->info->id);
        fn_7100d35a98(entry, false);
        map.Erase((u32)(p - map.values));
        p = map.Find(entry);
    }
}
