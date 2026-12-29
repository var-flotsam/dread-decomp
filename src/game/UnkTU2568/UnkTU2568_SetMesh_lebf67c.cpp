// Unit 2568: gives the navigation-mesh manager a mesh: clears the table of the old one's trackers, then adds
// one entry per name of the mesh's path records, whose tracker holds every record in its cell's list.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObjectTracker.h"
#include "game/UnkTU2568.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkPool;
struct UnkCellTable_l2b13dc;
struct UnkTU2568_lebf55c;
void fn_71002b13dc(UnkCellTable_l2b13dc* self, UnkNavMesh* mesh);
void fn_71002b199c(UnkPool* pool, u32 id, u32 count);
void fn_71002b1c7c(UnkObjectTracker* self, u64 object);
void fn_7100ebf55c(UnkTU2568_lebf55c* self);

struct UnkNavPair_a3068 {
    u64 first;
    u64 second;
};

using UnkNavPairArray_a3068 = base::global::CRntSmallDictionary<base::UnkStrIdMember, UnkNavPair_a3068>;
void fn_7100ec3068(UnkNavPairArray_a3068* self, u32 n);

// A word and a record that tells its cell: the elements of the mesh's record arrays.
struct UnkPathRecord_lebf67c {
    u32 word;
    u32 pad_0x4;
    UnkTrackedObject object;  // 0x8
    u8 pad_0xc[0x108 - 0xc];
};
static_assert(sizeof(UnkPathRecord_lebf67c) == 0x108, "UnkPathRecord_lebf67c layout");

// Per cell, an array of records (or none).
using UnkPathSlots_lebf67c = CRntVector<CRntVector<UnkPathRecord_lebf67c>*>;

// A table from names to per-cell arrays, which it owns.
struct UnkPathMap_lebf67c {
    UnkPathSlots_lebf67c* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkPathSlots_lebf67c* begin() { return values; }
    UnkPathSlots_lebf67c* end() { return values + count; }

    void Clear() {
        if (keys) {
            for (u64 i = 0; i < count; ++i)
                keys[i].~CStrId();
        }
        if (values) {
            for (u64 i = 0; i < count; ++i)
                values[i].Free();
        }
        count = 0;
    }

    inline ~UnkPathMap_lebf67c() {
        Clear();
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};
static_assert(sizeof(UnkPathMap_lebf67c) == 0x28, "UnkPathMap_lebf67c layout");

struct UnkNavMesh_lebf67c {
    u8 pad_0x0[0x360];
    UnkPathMap_lebf67c* maps;  // 0x360
    CStrId* map_keys;          // 0x368
    u32 map_count;             // 0x370
};

static inline UnkNavMesh_lebf67c* MeshOf(const UnkNavMeshManager* manager) {
    return reinterpret_cast<UnkNavMesh_lebf67c*>(manager->navmesh);
}

// A position in the mesh's maps, as base::UnkIterValue (base/UnkCollectionIter.h) keeps one: a name and its
// map, owned (state 1) or referred to (state 2).
struct UnkPathMapIter_lebf67c {
    struct Value {
        CStrId name;
        UnkPathMap_lebf67c map;
    };
    struct Ref {
        CStrId* name;
        UnkPathMap_lebf67c* map;
    };
    union {
        Value value;
        Ref ref;
    };
    s32 state;

    UnkPathMapIter_lebf67c(CStrId* name, UnkPathMap_lebf67c* map) {
        state = 2;
        ref.name = name;
        ref.map = map;
    }
    inline ~UnkPathMapIter_lebf67c() {
        if (state == 2) {
        } else if (state == 1) {
            value.map.~UnkPathMap_lebf67c();
            value.name.~CStrId();
        } else {
            return;
        }
        state = 0;
    }
    UnkPathMapIter_lebf67c& operator++() {
        ++ref.name;
        ++ref.map;
        return *this;
    }
    const CStrId& Name() const { return state == 2 ? *ref.name : value.name; }
    UnkPathMap_lebf67c& Map() { return state == 2 ? *ref.map : value.map; }
};

// Adds the pair under the name.
static inline void Add(UnkNavPairArray_a3068* table, const CStrId& name, const UnkNavPair_a3068& pair) {
    if (table->count == table->capacity)
        fn_7100ec3068(table, table->step + table->count);
    new (&table->keys[table->count]) CStrId(name);
    table->values[table->count] = pair;
    ++table->count;
}

// A name and the pair added under it, zeros at first.
struct UnkNavItem_lebf67c {
    CStrId name;
    UnkNavPair_a3068 pair;

    explicit UnkNavItem_lebf67c(const CStrId& name_) : name(name_), pair() {}
};

// A position in the table: its index and its pair.
struct UnkNavPosition_lebf67c {
    u64 index;
    UnkNavPair_a3068* pair;
};

// Where the name is in the table, or the end.
static inline UnkNavPosition_lebf67c Find(UnkNavPairArray_a3068* table, const CStrId& name) {
    const u64 count = table->count;
    UnkNavPair_a3068* pair = table->values;
    const base::UnkStrIdMember* keys = table->keys;
    for (u64 i = 0; i < count; ++i, ++pair)
        if (keys[i].data == name.data)
            return {i, pair};
    return {count, table->End()};
}

// NON_MATCHING(minor): the same instructions in another order: in the lookup loop the steps of the pair's and the
// key's pointers are swapped; proved equivalent by tools/equiv_test.py.
void fn_7100ebf67c(UnkNavMeshManager* self, UnkNavMesh* mesh) {
    self->navmesh = mesh;
    self->state.mesh = mesh;
    fn_7100ebf55c(reinterpret_cast<UnkTU2568_lebf55c*>(self));

    auto* table = reinterpret_cast<UnkNavPairArray_a3068*>(&self->field_0x62e30);
    for (UnkPathMapIter_lebf67c entry(MeshOf(self)->map_keys, MeshOf(self)->maps);
         entry.ref.name != MeshOf(self)->map_keys + MeshOf(self)->map_count; ++entry) {
        UnkNavItem_lebf67c item(entry.Name());
        Add(table, item.name, item.pair);
        const UnkNavPosition_lebf67c at = Find(table, item.name);
        if (at.index == table->count)
            continue;
        UnkNavPair_a3068* pair = at.pair;
        void* tracker = AllocateObject(0x128, 0x57);
        fn_71002b13dc(static_cast<UnkCellTable_l2b13dc*>(tracker), self->navmesh);
        pair->second = reinterpret_cast<u64>(tracker);
        for (UnkPathSlots_lebf67c& slots : entry.Map()) {
            for (CRntVector<UnkPathRecord_lebf67c>* records : slots) {
                if (!records || records->count == 0)
                    continue;
                fn_71002b199c(reinterpret_cast<UnkPool*>(pair->second), records->data[0].object.cell, records->count);
                UnkPathRecord_lebf67c* record = records->begin();
                UnkPathRecord_lebf67c* end = records->end();
                while (record != end)
                    fn_71002b1c7c(reinterpret_cast<UnkObjectTracker*>(pair->second),
                                  reinterpret_cast<u64>(&(record++)->object));
            }
        }
    }
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
