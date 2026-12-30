// Unit 2506: tells whether the group kept for one object (looked up through its weak handle) holds a
// reference that points at a second object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHeldHandle.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// Up to 128 references, stored in place after their count.
struct UnkRefGroup_ld47e48 {
    u32 count;
    u8 storage[128 * sizeof(UnkHeldHandle)];  // 0x4

    UnkHeldHandle* begin() { return reinterpret_cast<UnkHeldHandle*>(storage); }
    UnkHeldHandle* end() { return begin() + count; }
    // The first reference that points where `wanted` does, or end().
    UnkHeldHandle* Find(const UnkHeldHandle& wanted) {
        UnkHeldHandle* it = begin();
        for (UnkHeldHandle* last = end(); it != last; ++it) {
            if (it->Get() == wanted.Get())
                break;
        }
        return it;
    }
    bool Has(const UnkHeldHandle& wanted) { return Find(wanted) != end(); }
};
static_assert(sizeof(UnkRefGroup_ld47e48) == 0x404);

// Groups keyed by a counted reference to a weak handle, in two parallel arrays; two keys are equal when they
// reach the same object.
struct UnkGroupMap_ld47e48 {
    UnkRefGroup_ld47e48* groups;
    UnkHeldHandle* keys;
    u32 count;

    UnkRefGroup_ld47e48* End() { return &groups[count]; }
    UnkRefGroup_ld47e48* Find(const UnkHeldHandle& key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i].Get() == key.Get())
                return &groups[i];
        }
        return End();
    }
    bool Has(const UnkHeldHandle& key) { return Find(key) != End(); }
};

struct UnkOwner_ld47e48 {
    u8 pad_0x0[0xc8];
    UnkGroupMap_ld47e48 map;  // 0xc8
};

bool fn_7100d47e48(UnkOwner_ld47e48* self, UnkWeakTarget* owner, UnkWeakTarget* target) {
    UnkHeldHandle key(GetWeakHandle(owner));
    if (!self->map.Has(key))
        return false;
    UnkRefGroup_ld47e48& group = *self->map.Find(key);
    return group.Has(UnkHeldHandle(GetWeakHandle(target)));
}
