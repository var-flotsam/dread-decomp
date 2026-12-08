// CNavMeshItemStage unit: unregisters the stage's items from the navigation mesh, removes the stage's
// path records from the smart-link groups named in the mesh's tables, and the items' cell edges from
// the linked groups. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU364.h"
#include "types.h"

using base::global::CStrId;

struct UnkOwner_71002b3828;
void fn_71002b3aa0(UnkOwner_71002b3828* owner, bool flag, void* arg);
void fn_71002b1c7c(void* group, void* entry);
struct UnkZiplineLinkTarget_b49 {
    u8 pad_0x0[0x10];
    void* object;
};
struct UnkZiplineLink_b49;
UnkZiplineLinkTarget_b49** fn_71003b0c4c(UnkZiplineLink_b49*);

// A path record (0x108 bytes); the groups take the part after its first word.
struct UnkStagePathRecord {
    u64 field_0x0;
    u8 field_0x8[0x100];
};

struct UnkStagePathRecords {
    UnkStagePathRecord* data;
    u32 count;
    u8 pad_0xc[0x1c];

    UnkStagePathRecord* begin() { return data; }
    UnkStagePathRecord* end() { return data + count; }
};
static_assert(sizeof(UnkStagePathRecords) == 0x28, "UnkStagePathRecords layout");

// Path records by name.
struct UnkStageRecordMap {
    UnkStagePathRecords* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    ~UnkStageRecordMap();
};
void fn_710027fb10(UnkStageRecordMap* self);

UnkStageRecordMap::~UnkStageRecordMap() {
    fn_710027fb10(this);
    if (keys)
        allocator->Free(keys);
    if (values)
        allocator->Free(values);
}

// An entry of a record map seen through an iterator: either the key and value themselves (state 1)
// or pointers into the map (state 2).
template <class V>
struct UnkStageMapEntry {
    struct Owned {
        CStrId key;
        V value;
    };
    struct Refs {
        CStrId* key;
        V* value;
    };
    union {
        Owned owned;
        Refs refs;
    };
    s32 state;

    UnkStageMapEntry(CStrId* key, V* value) {
        state = 2;
        refs.key = key;
        refs.value = value;
    }
    ~UnkStageMapEntry() {
        switch (state) {
        case 1:
            owned.value.~V();
            owned.key.~CStrId();
            state = 0;
            break;
        case 2:
            state = 0;
            break;
        }
    }
    CStrId& Key() { return state == 2 ? *refs.key : owned.key; }
    V& Value() { return state == 2 ? *refs.value : owned.value; }
    void Next() {
        ++refs.key;
        ++refs.value;
    }
};

// Record maps by name.
struct UnkStageRecordMaps {
    UnkStageRecordMap* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;
};

// Per stage, the record maps.
struct UnkStageRecordMapsVector {
    UnkStageRecordMaps* data;
    u32 count;
    u8 pad_0xc[0x1c];
};

// The part of the navigation mesh read here: its record tables by name.
struct UnkNavMeshTables {
    u8 pad_0x0[0x388];
    UnkStageRecordMapsVector* values;
    CStrId* keys;
    u32 count;

    // The value stored under `key`, or End().
    UnkStageRecordMapsVector* Find(const CStrId& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return End();
    }
    UnkStageRecordMapsVector* End() { return &values[count]; }
    // The value stored under `key`, or null.
    UnkStageRecordMapsVector* Get(const CStrId& key) {
        UnkStageRecordMapsVector* found = Find(key);
        return found != End() ? found : nullptr;
    }
};

struct UnkStageNamed {
    u8 pad_0x0[0x30];
    CStrId name;
};

struct UnkStageLinkSlot {
    u8 pad_0x0[0x40];
};

struct UnkStageLinkSlots {
    UnkStageLinkSlot* data;
    u32 count;

    UnkStageLinkSlot* begin() { return data; }
    UnkStageLinkSlot* end() { return data + count; }
};

struct UnkStageOwner {
    u8 pad_0x0[0x18];
    UnkStageNamed* named;
    u8 pad_0x20[0x130];
    u32 stage_count;
    u8 pad_0x154[0x1c];
    bool active;
    u8 pad_0x171[0x17];
    UnkStageLinkSlots links;
};
static_assert(__builtin_offsetof(UnkStageOwner, links) == 0x188, "UnkStageOwner layout");

struct UnkStageCells {
    u16* data;
    u32 count;

    u16* begin() { return data; }
    u16* end() { return data + count; }
};

struct UnkStageItem {
    u8 pad_0x0[0xc8];
    UnkStageCells cells;
};

struct UnkStageItems {
    UnkStageItem** data;
    u32 count;

    UnkStageItem** begin() { return data; }
    UnkStageItem** end() { return data + count; }
};

struct UnkNavMeshItemStage {
    u8 pad_0x0[0x8];
    UnkStageOwner* owner;
    UnkStageItems items;
    u8 pad_0x1c[0x1c];
    u32 index;
};

static inline UnkNavMeshManager* NavMeshManager() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return g_unk_71726a4510;
}

void fn_71009c5d6c(UnkNavMeshItemStage* self) {
    if (!self->owner->active)
        return;

    for (UnkStageItem* item : self->items)
        fn_71002b3aa0(reinterpret_cast<UnkOwner_71002b3828*>(item), false, &self->owner->named->name);

    UnkNavMesh* navmesh = NavMeshManager()->navmesh;
    if (!navmesh)
        return;

    UnkNavMeshTables* tables = reinterpret_cast<UnkNavMeshTables*>(navmesh);
    UnkStageRecordMapsVector* found = tables->Get(self->owner->named->name);
    if (found && found->count == self->owner->stage_count) {
        UnkStageRecordMaps& maps = found->data[self->index];
        for (UnkStageMapEntry<UnkStageRecordMap> it(maps.keys, maps.values); it.refs.key != &maps.keys[maps.count];
             it.Next()) {
            for (UnkStageMapEntry<UnkStagePathRecords> jt(it.Value().keys, it.Value().values);
                 jt.refs.key != &it.Value().keys[it.Value().count]; jt.Next()) {
                void* group = fn_7100ec13cc(NavMeshManager(), &it.Key());
                if (!group)
                    continue;
                for (UnkStagePathRecord& record : *jt.refs.value)
                    fn_71002b1c7c(group, record.field_0x8);
            }
        }
    }

    if (self->index == 0)
        return;

    for (UnkStageLinkSlot& slot : self->owner->links) {
        UnkZiplineLinkTarget_b49* target = *fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(&slot));
        if (!target || !target->object)
            continue;
        UnkStageNamed* object = static_cast<UnkStageNamed*>(target->object);
        void* group = fn_7100ec1344(NavMeshManager(), &object->name);
        if (!group)
            continue;
        for (UnkStageItem* item : self->items) {
            for (u16 cell : item->cells) {
                UnkNavMeshCell* c = fn_710027a33c(navmesh, cell);
                for (u8 side = 0; side < c->field_0x10; ++side) {
                    UnkNavMeshEdge* edge = fn_71002afbe4(c, &side);
                    if (edge->field_0x2 != 0xffff && edge->pad_0x4[0] != 0xff)
                        fn_7100288634(group, edge->field_0x2, edge->pad_0x4[0]);
                }
            }
        }
    }
}
