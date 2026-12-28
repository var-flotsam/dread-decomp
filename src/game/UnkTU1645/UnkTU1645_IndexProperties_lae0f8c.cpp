// Unit 1645: indexes every property on the global list by its group (a table per group, created when
// first seen, of the group's properties by id) and folds the properties' hashes into a checksum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkTUSymbols.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CStrId;

// The maps' Reserve, as src/game/UnkTU1645/UnkTU1645_Reserve_ovb0261.cpp defines it.
struct UnkReleasedId_b0261;
struct UnkKeyedSlot_b0261;
using UnkKeyedMap_b0261 = CRntSmallDictionary<UnkReleasedId_b0261, UnkKeyedSlot_b0261>;
void fn_7100ae2ef4(UnkKeyedMap_b0261* self, u32 capacity);

// The group tables' Reserve (generated in src/clones/, so not instantiated here).
struct UnkClone_fn_7100ae3098;
extern template void base::UnkCloneKeyedArray<UnkClone_fn_7100ae3098>::Reserve(u32);

// A property on the global list (game/UnkTUSymbols.h's UnkPropertyHead) with the slots used here.
struct UnkIndexedProperty_lae0f8c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual const CStrId& Group();
    virtual const CStrId& Id();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual u32 Hash();

    UnkIndexedProperty_lae0f8c* next;
};

using UnkGroupTable_lae0f8c = CRntSmallDictionary<CStrId, UnkIndexedProperty_lae0f8c*>;
using UnkGroupMap_lae0f8c = CRntSmallDictionary<CStrId, UnkGroupTable_lae0f8c*>;

struct UnkPropertyIndex_lae0f8c {
    u8 pad_0x0[0x8];
    UnkGroupMap_lae0f8c groups;
    u32 checksum;  // 0x30
};

static inline void Reserve(UnkGroupMap_lae0f8c& map, u32 capacity) {
    fn_7100ae2ef4(reinterpret_cast<UnkKeyedMap_b0261*>(&map), capacity);
}

static inline void Reserve(UnkGroupTable_lae0f8c& table, u32 capacity) {
    reinterpret_cast<base::UnkCloneKeyedArray<UnkClone_fn_7100ae3098>&>(table).Reserve(capacity);
}

// Adds an entry at the end and returns its value.
template <class V>
inline V* Append(CRntSmallDictionary<CStrId, V>& map, const CStrId& key, V value) {
    if (map.count == map.capacity)
        Reserve(map, map.count + map.step);
    new (&map.keys[map.count]) CStrId(key);
    map.values[map.count] = value;
    ++map.count;
    return map.count ? map.values + map.count - 1 : map.values;
}

void fn_7100ae0f8c(UnkPropertyIndex_lae0f8c* self) {
    self->checksum = ~0u;
    for (auto* property = reinterpret_cast<UnkIndexedProperty_lae0f8c*>(g_unk_71726db788); property;
         property = property->next) {
        UnkGroupTable_lae0f8c** slot = self->groups.Find(property->Group());
        if (slot == self->groups.End())
            slot = Append(self->groups, property->Group(), new UnkGroupTable_lae0f8c(0xe));

        Append(**slot, property->Id(), property);
        self->checksum ^= property->Hash();
    }
}
