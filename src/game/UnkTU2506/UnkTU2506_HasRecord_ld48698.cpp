// Unit 2506: tells whether the group kept for one object (looked up through its weak handle) holds a
// record whose first reference points at a second object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHeldHandle.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkSlotRecord_ld48698 {
    UnkHeldHandle refs[5];
    u8 pad_0x28[0x48];
};
static_assert(sizeof(UnkSlotRecord_ld48698) == 0x70);

// Up to 128 records, stored in place after their count.
struct UnkSlotGroup_ld48698 {
    u32 count;
    u8 storage[128 * sizeof(UnkSlotRecord_ld48698)];  // 0x4

    UnkSlotRecord_ld48698* begin() { return reinterpret_cast<UnkSlotRecord_ld48698*>(storage); }
    UnkSlotRecord_ld48698* end() { return begin() + count; }
    // The first record whose first reference points at `wanted`, or end().
    UnkSlotRecord_ld48698* Find(UnkWeakTarget* wanted) {
        UnkSlotRecord_ld48698* it = begin();
        for (UnkSlotRecord_ld48698* last = end(); it != last; ++it) {
            if (it->refs[0].Get() == wanted)
                break;
        }
        return it;
    }
};
static_assert(sizeof(UnkSlotGroup_ld48698) == 0x3804);

// Groups keyed by a counted reference to a weak handle, in two parallel arrays; two keys are equal when they
// reach the same object.
struct UnkGroupMap_ld48698 {
    UnkSlotGroup_ld48698* groups;
    UnkHeldHandle* keys;
    u32 count;

    UnkSlotGroup_ld48698* End() { return &groups[count]; }
    UnkSlotGroup_ld48698* Find(const UnkHeldHandle& key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i].Get() == key.Get())
                return &groups[i];
        }
        return End();
    }
    bool Has(const UnkHeldHandle& key) { return Find(key) != End(); }
};

struct UnkOwner_ld48698 {
    u8 pad_0x0[0xf0];
    UnkGroupMap_ld48698 map;  // 0xf0
};

bool fn_7100d48698(UnkOwner_ld48698* self, UnkWeakTarget* owner, UnkWeakTarget* wanted) {
    UnkHeldHandle key(GetWeakHandle(owner));
    if (!self->map.Has(key))
        return false;
    UnkSlotGroup_ld48698& group = *self->map.Find(key);
    return group.Find(wanted) != group.end();
}
