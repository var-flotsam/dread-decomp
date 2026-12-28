// Unit 2506: tells whether the group kept for one object (looked up through its weak handle) holds a
// record whose first reference points at a second object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

// A counted reference to a weak handle; two of them are equal when they reach the same object.
struct UnkWeakRef_ld48698 {
    WeakHandle* handle;

    explicit UnkWeakRef_ld48698(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkWeakRef_ld48698() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
};

struct UnkSlotRecord_ld48698 {
    UnkWeakRef_ld48698 refs[5];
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

// Groups keyed by a weak reference, in two parallel arrays.
struct UnkGroupMap_ld48698 {
    UnkSlotGroup_ld48698* groups;
    UnkWeakRef_ld48698* keys;
    u32 count;

    UnkSlotGroup_ld48698* End() { return &groups[count]; }
    UnkSlotGroup_ld48698* Find(const UnkWeakRef_ld48698& key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i].Get() == key.Get())
                return &groups[i];
        }
        return End();
    }
    bool Has(const UnkWeakRef_ld48698& key) { return Find(key) != End(); }
};

struct UnkOwner_ld48698 {
    u8 pad_0x0[0xf0];
    UnkGroupMap_ld48698 map;  // 0xf0
};

bool fn_7100d48698(UnkOwner_ld48698* self, UnkWeakTarget* owner, UnkWeakTarget* wanted) {
    UnkWeakRef_ld48698 key(GetWeakHandle(owner));
    if (!self->map.Has(key))
        return false;
    UnkSlotGroup_ld48698& group = *self->map.Find(key);
    return group.Find(wanted) != group.end();
}
