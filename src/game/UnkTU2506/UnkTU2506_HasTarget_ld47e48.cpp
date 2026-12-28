// Unit 2506: tells whether the group kept for one object (looked up through its weak handle) holds a
// reference that points at a second object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

// A counted reference to a weak handle; two of them are equal when they reach the same object.
struct UnkWeakRef_ld47e48 {
    WeakHandle* handle;

    explicit UnkWeakRef_ld47e48(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkWeakRef_ld47e48() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
};

// Up to 128 references, stored in place after their count.
struct UnkRefGroup_ld47e48 {
    u32 count;
    u8 storage[128 * sizeof(UnkWeakRef_ld47e48)];  // 0x4

    UnkWeakRef_ld47e48* begin() { return reinterpret_cast<UnkWeakRef_ld47e48*>(storage); }
    UnkWeakRef_ld47e48* end() { return begin() + count; }
    // The first reference that points where `wanted` does, or end().
    UnkWeakRef_ld47e48* Find(const UnkWeakRef_ld47e48& wanted) {
        UnkWeakRef_ld47e48* it = begin();
        for (UnkWeakRef_ld47e48* last = end(); it != last; ++it) {
            if (it->Get() == wanted.Get())
                break;
        }
        return it;
    }
    bool Has(const UnkWeakRef_ld47e48& wanted) { return Find(wanted) != end(); }
};
static_assert(sizeof(UnkRefGroup_ld47e48) == 0x404);

// Groups keyed by a weak reference, in two parallel arrays.
struct UnkGroupMap_ld47e48 {
    UnkRefGroup_ld47e48* groups;
    UnkWeakRef_ld47e48* keys;
    u32 count;

    UnkRefGroup_ld47e48* End() { return &groups[count]; }
    UnkRefGroup_ld47e48* Find(const UnkWeakRef_ld47e48& key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i].Get() == key.Get())
                return &groups[i];
        }
        return End();
    }
    bool Has(const UnkWeakRef_ld47e48& key) { return Find(key) != End(); }
};

struct UnkOwner_ld47e48 {
    u8 pad_0x0[0xc8];
    UnkGroupMap_ld47e48 map;  // 0xc8
};

bool fn_7100d47e48(UnkOwner_ld47e48* self, UnkWeakTarget* owner, UnkWeakTarget* target) {
    UnkWeakRef_ld47e48 key(GetWeakHandle(owner));
    if (!self->map.Has(key))
        return false;
    UnkRefGroup_ld47e48& group = *self->map.Find(key);
    return group.Has(UnkWeakRef_ld47e48(GetWeakHandle(target)));
}
