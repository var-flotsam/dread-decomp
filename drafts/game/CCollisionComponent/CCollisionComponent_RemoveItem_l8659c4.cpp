// CCollisionComponent unit (tools/tu_map.py unit 1319): removes an item from the set kept under a key,
// dropping the key when its set empties, and takes the key back from every record object and from the
// collider groups on the given layers. Names and layouts are placeholders.
#include <algorithm>

#include "base/global/CRntVector.h"
#include "game/CCollisionComponent.h"
#include "types.h"

using base::global::CRntVector;

struct Unk0_7100d35be4;
struct UnkHandler_7100d35be4;
void fn_7100d35be4(Unk0_7100d35be4* self, u32 mask, UnkHandler_7100d35be4* handler);

struct UnkCollisionContainer_l864374;
struct UnkCollisionRecord_l864374;
void fn_7100864374(UnkCollisionContainer_l864374* self, u32 mask,
                   base::global::CRntVector<UnkCollisionRecord_l864374*>* out, bool all);

// Up to eight items, stored in place right after the count.
struct UnkItemSet_l8659c4 {
    u32 count;
    u8 storage[8 * sizeof(void*)];

    void** begin() { return reinterpret_cast<void**>(&storage); }
    void** end() { return begin() + count; }

    UnkItemSet_l8659c4(const UnkItemSet_l8659c4& other) {
        __builtin_memcpy(storage, other.storage, other.count * sizeof(void*));
        count = other.count;
    }
    ~UnkItemSet_l8659c4() { count = 0; }

    // Grows with null items or shrinks to `n` items.
    void Resize(u32 n) {
        if (n > count)
            __builtin_memset(&storage[count * sizeof(void*)], 0, (u64)(n - count) * sizeof(void*));
        count = n;
    }

    // Removes the item at `it`, moving the last one into its place.
    void Erase(void** it) {
        void** last = end() - 1;
        if (last != it)
            *it = *last;
        Resize(count - 1);
    }
};
static_assert(sizeof(UnkItemSet_l8659c4) == 0x44, "UnkItemSet_l8659c4 layout");

struct UnkCollisionRecord_l8659c4 {
    u8 pad_0x0[0x28];
    void* object;  // 0x28
};

struct UnkCollisionGroup_l8659c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 GetLayers();  // vf_0x58
};

struct UnkCollisionComponent_l8659c4 {
    u8 pad_0x0[0x40];
    u8 field_0x40[0x8];
    u8 pad_0x48[0x28];
    CRntVector<UnkCollisionGroup_l8659c4*> groups;  // 0x70
    u8 pad_0x98[0x40];
    // A small dictionary: the sets and their keys in two parallel arrays.
    UnkItemSet_l8659c4* sets;  // 0xd8
    u32* keys;                 // 0xe0
    u32 setCount;              // 0xe8
    u8 pad_0xec[0x14];
    bool field_0x100;  // 0x100

    UnkItemSet_l8659c4* EndSet() { return &sets[setCount]; }

    // The set under `key`, or EndSet().
    UnkItemSet_l8659c4* FindSet(u32 key) {
        for (u32 i = 0; i < setCount; ++i) {
            if (keys[i] == key)
                return &sets[i];
        }
        return EndSet();
    }
};
static_assert(__builtin_offsetof(UnkCollisionComponent_l8659c4, field_0x100) == 0x100,
              "UnkCollisionComponent_l8659c4 layout");

// Where `key` is among the keys (their number when it isn't).
static inline u64 IndexOf(const UnkCollisionComponent_l8659c4* self, u32 key) {
    u64 index = 0;
    u32 n = self->setCount;
    if (n) {
        const u32* keys = self->keys;
        for (; index != n; ++index) {
            if (keys[index] == key)
                break;
        }
    }
    return index;
}

// Removes `key` and its set, moving the last entry into its place.
static inline void EraseKey(UnkCollisionComponent_l8659c4* self, u32 key) {
    UnkItemSet_l8659c4* value = self->FindSet(key);
    if (value == self->EndSet())
        return;
    u32 i = value - self->sets;
    self->sets[i].~UnkItemSet_l8659c4();
    if (self->setCount - 1 != i) {
        new (&self->sets[i]) UnkItemSet_l8659c4(self->sets[self->setCount - 1]);
        self->sets[self->setCount - 1].~UnkItemSet_l8659c4();
        self->keys[i] = self->keys[self->setCount - 1];
    }
    --self->setCount;
}

// Takes `key` back from an object, for the component's handler.
static inline void TakeKey(void* object, u32 key, UnkCollisionComponent_l8659c4* self) {
    fn_7100d35be4(static_cast<Unk0_7100d35be4*>(object), key,
                  reinterpret_cast<UnkHandler_7100d35be4*>(self->field_0x40));
}

void fn_71008659c4(UnkCollisionContainer* container, u32 mask, u32 key, void* item) {
    auto* self = reinterpret_cast<UnkCollisionComponent_l8659c4*>(container);
    UnkItemSet_l8659c4*& sets = self->sets;
    if (self->FindSet(key) != &sets[self->setCount]) {
        UnkItemSet_l8659c4& set = sets[IndexOf(self, key)];
        void** it = std::find(set.begin(), set.end(), item);
        if (it != set.end()) {
            set.Erase(it);
            if (set.count == 0)
                EraseKey(self, key);

            CRntVector<UnkCollisionRecord_l864374*> records(7);
            fn_7100864374(reinterpret_cast<UnkCollisionContainer_l864374*>(self), mask, &records, true);
            UnkCollisionRecord_l864374** first = records.data;
            UnkCollisionRecord_l864374** last = first + records.count;
            for (UnkCollisionRecord_l864374** r = first; r != last; ++r)
                TakeKey(reinterpret_cast<UnkCollisionRecord_l8659c4*>(*r)->object, key, self);
            for (UnkCollisionGroup_l8659c4** g = self->groups.data; g != self->groups.data + self->groups.count;
                 ++g) {
                if ((*g)->GetLayers() & mask)
                    TakeKey(*g, key, self);
            }
            if (first) {
                records.Clear();
                records.allocator->Free(first);
                records.capacity = 0;
            }
        }
    }
    self->field_0x100 = self->setCount != 0;
}
