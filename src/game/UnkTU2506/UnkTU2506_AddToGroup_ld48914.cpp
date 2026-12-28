// Unit 2506: adds `member`'s weak handle to the group kept for `owner`'s weak handle, making the
// group first when there is none, unless the group holds it already or is full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "game/UnkGroupArray_ovb0244.h"
#include "game/UnkTU2506.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkHandleRef_ld4ae50 {
    UnkRefCountedU_ovb0244* object;
};

#pragma pack(push, 4)
struct UnkHandleGroup_ld4ae50 {
    u32 count;
    UnkHandleRef_ld4ae50 items[128];
};
#pragma pack(pop)

UnkHandleGroup_ld4ae50* fn_7100d4b8f4(UnkHandleGroupArray_ld4ae50* self, UnkRefCountedU_ovb0244** handle,
                                      UnkHandleGroup_ld4ae50* source);

// A counted reference to a weak handle; two of them are equal when they reach the same object.
struct UnkWeakRef_ld48914 {
    WeakHandle* handle;

    UnkWeakRef_ld48914() : handle(nullptr) {}
    explicit UnkWeakRef_ld48914(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    UnkWeakRef_ld48914(const UnkWeakRef_ld48914& other) : handle(nullptr) { AssignRef(&handle, other.handle); }
    ~UnkWeakRef_ld48914() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
    // Makes a reference that is still empty refer to `h`.
    void Init(WeakHandle* h) {
        if (h) {
            ++h->ref_count;
            handle = h;
        }
    }
    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
};

// Up to 128 references, stored in place after their count.
struct UnkWeakRefGroup_ld48914 {
    u32 count;
    u8 storage[128 * sizeof(UnkWeakRef_ld48914)];  // 0x4

    UnkWeakRefGroup_ld48914() : count(0) {}
    ~UnkWeakRefGroup_ld48914() {
        for (u32 i = 0; i < count; ++i)
            begin()[i].~UnkWeakRef_ld48914();
    }
    UnkWeakRef_ld48914* begin() { return reinterpret_cast<UnkWeakRef_ld48914*>(storage); }
    UnkWeakRef_ld48914* end() { return begin() + count; }
    bool IsFull() const { return count > 127; }
    // The first reference to what `wanted` refers to, or end().
    UnkWeakRef_ld48914* Find(const UnkWeakRef_ld48914& wanted) {
        UnkWeakRef_ld48914* it = begin();
        for (UnkWeakRef_ld48914* last = end(); it != last; ++it) {
            if (it->Get() == wanted.Get())
                break;
        }
        return it;
    }
    void PushBack(const UnkWeakRef_ld48914& ref) {
        new (end()) UnkWeakRef_ld48914(ref);
        ++count;
    }
};
static_assert(sizeof(UnkWeakRefGroup_ld48914) == sizeof(UnkHandleGroup_ld4ae50));

// Groups keyed by a weak reference, in two parallel arrays.
struct UnkWeakRefGroupMap_ld48914 {
    UnkWeakRefGroup_ld48914* groups;
    UnkWeakRef_ld48914* keys;
    u32 count;

    UnkWeakRefGroup_ld48914* End() { return &groups[count]; }
    UnkWeakRefGroup_ld48914* Find(const UnkWeakRef_ld48914& key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i].Get() == key.Get())
                return &groups[i];
        }
        return End();
    }
    bool Has(const UnkWeakRef_ld48914& key) { return Find(key) != End(); }
    void Add(UnkWeakRef_ld48914& key, UnkWeakRefGroup_ld48914& group) {
        fn_7100d4b8f4(reinterpret_cast<UnkHandleGroupArray_ld4ae50*>(this),
                      reinterpret_cast<UnkRefCountedU_ovb0244**>(&key.handle),
                      reinterpret_cast<UnkHandleGroup_ld4ae50*>(&group));
    }
};

struct UnkOwner_ld48914 {
    u8 pad_0x0[0xc8];
    UnkWeakRefGroupMap_ld48914 map;  // 0xc8
};

void fn_7100d48914(UnkOwner_ld48914* self, UnkWeakTarget* owner, UnkWeakTarget* member) {
    WeakHandle* owner_handle = GetWeakHandle(owner);
    UnkWeakRef_ld48914 key;
    key.Init(owner_handle);
    if (!self->map.Has(key)) {
        UnkWeakRefGroup_ld48914 fresh;
        self->map.Add(key, fresh);
    }
    UnkWeakRefGroup_ld48914& group = *self->map.Find(key);
    UnkWeakRef_ld48914* found = group.Find(UnkWeakRef_ld48914(GetWeakHandle(member)));
    const bool is_full = group.IsFull();
    const bool is_member = found != group.end();
    if (!is_full && !is_member)
        group.PushBack(UnkWeakRef_ld48914(GetWeakHandle(member)));
}
