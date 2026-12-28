// CGameBlackboard's unit: adds `name` to the set of the section `key`, creating the section's set (a
// dictionary of 11 buckets) when there is none; the entry's value is what the registry holds for the name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkParallelFind.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CGameBlackboard.h"
#include "game/CPlaythrough.h"
#include "game/UnkTU1645.h"
#include "types.h"

using base::global::CStrId;

struct UnkGameBlackboard_ovb0064;
struct UnkReleasedId_ovb0064;
struct UnkOwnedSet_ovb0064;
template <class V>
using UnkIdMap_ovb0064 = base::global::CRntSmallDictionary<UnkReleasedId_ovb0064, V>;
void fn_7100aef764(UnkIdMap_ovb0064<UnkOwnedSet_ovb0064>* self, u32 capacity);

// The names of a section, each with the object the registry has for it. A new set starts with 11 empty
// buckets.
struct UnkNameSet_laeb78c : base::global::CRntDictionary<CStrId, void*> {
    inline UnkNameSet_laeb78c() : CRntDictionary(0xe) { CreateBuckets(11); }

private:
    // The first bucket array: `n` empty buckets, with no older array to carry over.
    void CreateBuckets(u32 n) {
        buckets.data = static_cast<TNode**>(buckets.allocator->Allocate(n * sizeof(TNode*), 8, buckets.flags));
        buckets.capacity = n;
        __builtin_memset(buckets.data, 0, n * sizeof(TNode*));
        buckets.count = n;
    }
};
using UnkSectionSets_laeb78c = base::global::CRntSmallDictionary<CStrId, UnkNameSet_laeb78c*>;

struct UnkGameBlackboard_laeb78c {
    u8 pad_0x0[0xf0];
    UnkSectionSets_laeb78c sets;  // 0xf0
};

void** fn_7100aeb78c(UnkGameBlackboard_ovb0064* blackboard, const CStrId& key, const CStrId& name) {
    UnkSectionSets_laeb78c& sets = reinterpret_cast<UnkGameBlackboard_laeb78c*>(blackboard)->sets;
    UnkNameSet_laeb78c** slot = UnkParallelFindSlot(&sets, key);
    UnkNameSet_laeb78c* set;
    if (slot == &sets.values[sets.count]) {
        set = new UnkNameSet_laeb78c();
        if (sets.count == sets.capacity)
            fn_7100aef764(reinterpret_cast<UnkIdMap_ovb0064<UnkOwnedSet_ovb0064>*>(&sets), sets.count + sets.step);
        new (&sets.keys[sets.count]) CStrId(key);
        sets.values[sets.count] = set;
        u32 n = ++sets.count;
        set = *(n ? sets.values + n - 1 : sets.values);
    } else {
        set = *slot;
    }
    void*& object = set->Insert(name, nullptr)->value;
    object = fn_7100ae09a4(g_unk_71726ad550, name);
    return &object;
}
