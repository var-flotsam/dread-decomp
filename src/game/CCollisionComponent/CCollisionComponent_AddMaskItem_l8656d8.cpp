// CCollisionComponent (unit 1319): adds an item to the set kept under a mask key (at most eight per key),
// registers the key with the collision manager and applies it to the matching colliders and nodes.
// Names and layouts are placeholders.
#include "base/UnkCountedArray.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "game/CCollisionComponent.h"
#include "game/UnkCollisionNode.h"
#include "game/UnkCollisionPairArray.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CBroadphaseObject.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;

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
void fn_7100d49144(UnkManager_7100863a8c* self, u32 mask, u32 key);

// The sets by key.
struct UnkCollisionSets_l8656d8 : UnkCollisionPairArray {
    UnkCollisionEntry_b51* Find(u32 key) {
        for (u64 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return &values[count];
    }
    bool Contains(u32 key) { return Find(key) != End(); }
    UnkCollisionEntry_b51& operator[](u32 key) {
        u64 i = 0;
        for (; i < count; ++i) {
            if (keys[i] == key)
                break;
        }
        return values[i];
    }
    // Adds an empty set under `key`.
    void Add(u32 key) {
        if (count == capacity)
            fn_7100866c74(this, count + step);
        keys[count] = key;
        values[count].items.count = 0;
        ++count;
    }
};

struct UnkCollisionComponent_l8656d8 {
    u8 unk_0x0[0x40];
    u8 filter[0x30];                             // 0x40
    CRntVector<UnkCollisionNode_ovb0107*> nodes;  // 0x70
    u8 unk_0x98[0x40];
    UnkCollisionSets_l8656d8 itemsByKey;  // 0xd8
    bool enabled;                         // 0x100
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

void fn_71008656d8(void* object, u32 mask, u32 key, void* item) {
    auto* self = static_cast<UnkCollisionComponent_l8656d8*>(object);
    if (!self->itemsByKey.Contains(key))
        self->itemsByKey.Add(key);
    UnkCollisionEntry_b51& set = self->itemsByKey[key];
    if (set.Contains(item) || set.items.count > 7)
        return;

    fn_7100d49144(Manager(), mask, key);
    set.items.begin()[set.items.count] = item;
    ++set.items.count;
    self->enabled = true;

    CRntVector<UnkCollisionRecord_l864374*> records(0xf);
    fn_7100864374(reinterpret_cast<UnkCollisionContainer_l864374*>(self), mask, &records, true);
    UnkCollisionRecord_l864374** const collected = records.begin();
    for (UnkCollisionRecord_l864374 **it = collected, **end = records.end(); it != end; ++it)
        fn_7100d35b14(reinterpret_cast<UnkCollisionNode_ovb0107*>((*it)->object), key, self->filter);

    for (UnkCollisionNode_ovb0107** p = self->nodes.begin(); p != self->nodes.end(); ++p) {
        if ((*p)->vf_0x58() & mask)
            fn_7100d35b14(*p, key, self->filter);
        UnkCollisionNode_ovb0107* node = *p;
        fn_71008633e0(reinterpret_cast<UnkCollisionContainer*>(self), node, node->vf_0x58());
    }

    if (collected) {
        records.count = 0;
        records.allocator->Free(collected);
        records.capacity = 0;
    }
}
