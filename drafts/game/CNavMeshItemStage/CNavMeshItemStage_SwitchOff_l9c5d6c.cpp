// CNavMeshItemStage's unit: switches the stage off: its items, and its path records and the sides of its
// items' cells are added to the smart-link groups' blocked lists.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/CNavMeshItemStage.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU364.h"
#include "game/UnkTU372.h"
#include "types.h"

// What CNavMeshItemStage's two stage switches (fn_71009c6220 on, fn_71009c5d6c off; tools/tu_map.py unit
// 1483) share: the stage's items, the navigation mesh's path records by name, and the walk over both that
// tells the smart-link groups. Inferred names, layouts and comments are unchecked unless marked.

template <class V>
struct UnkNavLoadMap;
struct UnkNavLoadPathRecord;
void fn_710027fb10(UnkNavLoadMap<base::global::CRntVector<UnkNavLoadPathRecord>>* self);  // empties a map

struct UnkOwner_71002b3828;

namespace navmesh_item_stage {

using base::global::CStrId;

// A growable array as it is walked here.
template <class T>
struct Array {
    T* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    T* begin() const { return data; }
    T* end() const { return data + count; }
    T& At(u32 index) const { return data[index]; }
};

template <class V>
struct NamedEntry;

// Values by name, in two arrays.
template <class V>
struct NamedArrays {
    V* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    NamedEntry<V> Begin() const { return NamedEntry<V>(keys, values); }
    NamedEntry<V> End() const { return NamedEntry<V>(keys + count, values + count); }

    V* EndValue() const { return &values[count]; }
    template <class Match>
    V* FindIf(Match match) const {
        for (u64 i = 0; i != count; ++i) {
            if (match(keys[i]))
                return &values[i];
        }
        return EndValue();
    }
    // The value found, or null.
    template <class Match>
    V* GetIf(Match match) const {
        V* found = FindIf(match);
        return found != EndValue() ? found : nullptr;
    }
};

// One path record; the groups take the part after its first word.
struct PathRecord {
    u64 field_0x0;
    u8 data[0x100];
};
static_assert(sizeof(PathRecord) == 0x108, "PathRecord layout");

// Path records by name; it owns its arrays.
struct RecordMap : NamedArrays<Array<PathRecord>> {
    inline ~RecordMap() {
        fn_710027fb10(reinterpret_cast<UnkNavLoadMap<base::global::CRntVector<UnkNavLoadPathRecord>>*>(this));
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};
static_assert(sizeof(RecordMap) == 0x28, "RecordMap layout");

using RecordMaps = NamedArrays<RecordMap>;

// A name and its value as an iterator over such arrays shows them: its own pair (state 1) or one of the
// arrays' (state 2).
template <class V>
struct NamedEntry {
    struct Owned {
        CStrId key;
        V value;
    };
    struct Ref {
        CStrId* key;
        V* value;
    };
    union {
        Owned owned;
        Ref ref;
    };
    s32 state;

    NamedEntry(CStrId* key, V* value) : state(2) { ref = Ref{key, value}; }
    inline ~NamedEntry() {
        if (state == 2) {
        } else if (state == 1) {
            owned.~Owned();
        } else {
            return;
        }
        state = 0;
    }
    void Next() {
        ++ref.key;
        ++ref.value;
    }
    bool operator==(const NamedEntry& other) const { return ref.key == other.ref.key; }
    bool operator!=(const NamedEntry& other) const { return !(*this == other); }
    CStrId& Key() { return state == 2 ? *ref.key : owned.key; }
    V& Value() { return state == 2 ? *ref.value : owned.value; }
};

// The part of the navigation mesh read here.
struct Mesh {
    u8 pad_0x0[0x388];
    NamedArrays<Array<RecordMaps>> records;
};

struct Named {
    u8 pad_0x0[0x30];
    CStrId name;
};

struct LinkTarget {
    u8 pad_0x0[0x10];
    Named* object;
};

struct Link {
    u8 pad_0x0[0x40];
};

struct Owner {
    u8 pad_0x0[0x18];
    Named* named;
    u8 pad_0x20[0x130];
    u32 stage_count;  // 0x150
    u8 pad_0x154[0x1c];
    bool active;  // 0x170
    u8 pad_0x171[0x17];
    Array<Link> links;  // 0x188
};
static_assert(__builtin_offsetof(Owner, links) == 0x188, "Owner layout");

struct Item {
    u8 pad_0x0[0xc8];
    Array<u16> cells;  // the mesh cells it covers
};

struct Stage {
    u8 pad_0x0[0x8];
    Owner* owner;
    Array<Item*> items;  // 0x10
    u32 index;           // 0x38
};
static_assert(__builtin_offsetof(Stage, index) == 0x38, "Stage layout");

static inline UnkNavMeshManager* Manager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// Switches a stage's items, then tells each smart-link group of the stage's path records and of the sides of
// the items' cells. `Switch` says which way.
template <class Switch>
static inline void SwitchStage(Stage* self) {
    if (!self->owner->active)
        return;
    for (Item* item : self->items)
        fn_71002b3aa0(reinterpret_cast<UnkOwner_71002b3828*>(item), Switch::kOn, &self->owner->named->name);

    UnkNavMesh* mesh = Manager()->navmesh;
    if (!mesh)
        return;

    const Array<RecordMaps>* stages = reinterpret_cast<Mesh*>(mesh)->records.GetIf(
        [self](const CStrId& key) { return key.data == self->owner->named->name.data; });
    if (stages && stages->count == self->owner->stage_count) {
        const RecordMaps& maps = stages->At(self->index);
        for (NamedEntry<RecordMap> map = maps.Begin(); map != maps.End(); map.Next()) {
            for (NamedEntry<Array<PathRecord>> list = map.Value().Begin(); list != map.Value().End(); list.Next()) {
                void* group = fn_7100ec13cc(Manager(), &map.Key());
                if (!group)
                    continue;
                PathRecord* next = list.Value().begin();
                PathRecord* const last = list.Value().end();
                while (next != last) {
                    PathRecord& record = *next++;
                    Switch::Record(group, record.data);
                }
            }
        }
    }

    if (self->index == 0)
        return;
    for (Link& link : self->owner->links) {
        LinkTarget* target = reinterpret_cast<LinkTarget*>(*fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(&link)));
        if (!target)
            continue;
        Named* object = target->object;
        if (!object)
            continue;
        void* group = fn_7100ec1344(Manager(), &object->name);
        if (!group)
            continue;
        for (Item* item : self->items) {
            for (u16 id : item->cells) {
                UnkNavMeshCell* cell = fn_710027a33c(mesh, id);
                for (u8 side = 0; side < cell->field_0x10; ++side) {
                    const UnkNavMeshEdge* edge = fn_71002afbe4(cell, &side);
                    if (edge->field_0x2 != 0xffff && edge->pad_0x4[0] != 0xff)
                        Switch::Side(group, edge->field_0x2, edge->pad_0x4[0]);
                }
            }
        }
    }
}

}  // namespace navmesh_item_stage

struct UnkObjectTracker;
void fn_71002b1c7c(UnkObjectTracker* self, u64 object);

struct UnkSwitchOff_l9c5d6c {
    static constexpr bool kOn = false;
    static void Record(void* group, void* record) {
        fn_71002b1c7c(static_cast<UnkObjectTracker*>(group), reinterpret_cast<u64>(record));
    }
    static void Side(void* group, u16 cell, u8 side) { fn_7100288634(group, cell, side); }
};

void fn_71009c5d6c(UnkSource* src) {
    navmesh_item_stage::SwitchStage<UnkSwitchOff_l9c5d6c>(reinterpret_cast<navmesh_item_stage::Stage*>(src));
}
