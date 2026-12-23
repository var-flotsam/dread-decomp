// CCollisionComponent (unit 1319): adds an item to the set kept under a mask key (at most eight per key),
// registers the key with the collision manager and applies it to the matching colliders and nodes.
// Names and layouts are placeholders.
#include "base/UnkCountedArray.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "game/CCollisionComponent.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;

struct UnkCollisionNode_ovb0107 {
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
    virtual u32 vf_0x58();
};

struct UnkCollisionShape_l864374;
struct UnkCollisionRecord_l864374 {
    u8 unk_0x0[0x18];
    bool dirty;  // 0x18
    u8 unk_0x19[0xf];
    UnkCollisionShape_l864374* object;  // 0x28
};

struct UnkCollisionContainer_l864374;
void fn_7100864374(UnkCollisionContainer_l864374* self, u32 mask,
                   base::global::CRntVector<UnkCollisionRecord_l864374*>* out, bool all);
void fn_71008633e0(UnkCollisionContainer* self, UnkCollisionNode_ovb0107* node, u32 flags);
void fn_7100d35b14(UnkCollisionNode_ovb0107* node, u32 mask, void* filter);
void fn_7100d49144(UnkManager_7100863a8c* self, u32 mask, u32 key);

struct UnkCollisionEntry_b51;
using UnkCollisionPairArray = base::global::CRntSmallDictionary<u32, UnkCollisionEntry_b51>;
void fn_7100866c74(UnkCollisionPairArray* self, u32 capacity);

struct UnkCollisionEntry_b51 {
    base::UnkCountedArray<void*, 8> items;
};

struct UnkCollisionComponent_l8656d8 {
    u8 unk_0x0[0x40];
    u8 filter[0x30];                             // 0x40
    CRntVector<UnkCollisionNode_ovb0107*> nodes;  // 0x70
    u8 unk_0x98[0x40];
    UnkCollisionPairArray itemsByKey;  // 0xd8
    bool enabled;                      // 0x100
};
static_assert(__builtin_offsetof(UnkCollisionComponent_l8656d8, enabled) == 0x100, "component layout");

static inline UnkManager_7100863a8c* Manager() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

// The set under `key`, added empty when there is none.
static inline UnkCollisionEntry_b51& SetFor(UnkCollisionPairArray& map, u32 key) {
    if (map.Find(key) == map.End()) {
        if (map.count == map.capacity)
            fn_7100866c74(&map, map.capacity + map.step);
        map.keys[map.count] = key;
        map.values[map.count].items.count = 0;
        ++map.count;
    }
    u64 i;
    for (i = 0; i < map.count; ++i)
        if (map.keys[i] == key)
            break;
    return map.values[i];
}

// The slot of `item` in the set, or end().
static inline void** FindItem(base::UnkCountedArray<void*, 8>& set, void* item) {
    for (u32 i = 0; i < set.count; ++i)
        if (set.begin()[i] == item)
            return &set.begin()[i];
    return set.end();
}

void fn_71008656d8(void* object, u32 mask, u32 key, void* item) {
    auto* self = static_cast<UnkCollisionComponent_l8656d8*>(object);
    base::UnkCountedArray<void*, 8>& set = SetFor(self->itemsByKey, key).items;
    void** it = FindItem(set, item);
    if (set.count > 7 || it != set.end())
        return;

    fn_7100d49144(Manager(), mask, key);
    set.begin()[set.count] = item;
    ++set.count;
    self->enabled = true;

    CRntVector<UnkCollisionRecord_l864374*> records(0xf);
    fn_7100864374(reinterpret_cast<UnkCollisionContainer_l864374*>(self), mask, &records, true);
    for (UnkCollisionRecord_l864374* record : records)
        fn_7100d35b14(reinterpret_cast<UnkCollisionNode_ovb0107*>(record->object), key, self->filter);

    for (UnkCollisionNode_ovb0107** p = self->nodes.begin(); p != self->nodes.end(); ++p) {
        if ((*p)->vf_0x58() & mask)
            fn_7100d35b14(*p, key, self->filter);
        UnkCollisionNode_ovb0107* node = *p;
        fn_71008633e0(reinterpret_cast<UnkCollisionContainer*>(self), node, node->vf_0x58());
    }
    records.Free();
}
