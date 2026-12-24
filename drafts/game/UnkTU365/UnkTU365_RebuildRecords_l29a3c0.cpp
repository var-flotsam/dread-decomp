// Unit 365 (navmesh::CNavMeshGenerator): rebuilds a mesh's per-cell record tables, then, for every navmesh
// item in the scene, records what each of its stages changes in them and leaves the item in its first stage.
// Names and layouts are placeholders.
#include <new>

#include "UnkClone.h"
#include "base/UnkCloneRecords.h"
#include "base/UnkCollectionIter.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CBreakableTileGroup.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU315.h"
#include "game/UnkTU344.h"
#include "game/UnkTU365.h"
#include "game/UnkTU372.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkOwner_71002b3828;
struct UnkOwnedList;
template <class V>
struct UnkIdMap;
template <class V>
struct UnkNavLoadMap;
struct UnkNavLoadSlot360;
struct UnkNavLoadPathRecord;
struct UnkOuterTable_b0228;
struct UnkClone_fn_710027ead8;
struct UnkClone_fn_7100279a5c;
using UnkRecordSlot_l29a3c0 = UnkCloneElem<UnkClone_fn_7100279a5c, 8>;

extern template void base::UnkKeyedVecArray<UnkClone_fn_710027ead8>::Clear();
extern template UnkRecordSlot_l29a3c0& base::global::CRntVector<UnkRecordSlot_l29a3c0>::GrowAt(u32);

void fn_710027e818(UnkNavLoadMap<UnkNavLoadMap<base::global::CRntVector<UnkNavLoadSlot360>>>* self);
void fn_710027f6fc(UnkIdMap<UnkOwnedList>* self, u32 capacity);
void fn_710027f8ac(UnkNavLoadMap<UnkNavLoadMap<base::global::CRntVector<UnkNavLoadPathRecord>>>* self);
void fn_710027fb10(UnkNavLoadMap<base::global::CRntVector<UnkNavLoadPathRecord>>* self);
void fn_710027fc88(UnkNavLoadMap<UnkNavLoadMap<base::global::CRntVector<UnkNavLoadPathRecord>>>* self, u32 capacity);
void fn_710027fe8c(UnkIdMap<UnkOwnedList>* self, u32 capacity);
void fn_71002aa0a4(UnkOuterTable_b0228* self, const UnkOuterTable_b0228* other);
void fn_71002b3aa0(UnkOwner_71002b3828* owner, bool flag, void* arg);

// A record with the id of what it belongs to.
struct UnkWordObject {
    u32 field_0x0;
    UnkObject_0x100 object;
};
struct UnkLinkRecord_2a6f34;
void fn_71002a1778(base::global::CRntVector<UnkWordObject>* self, const UnkWordObject* value);
bool fn_71002a6f34(const UnkLinkRecord_2a6f34* a, const UnkLinkRecord_2a6f34* b);

using UnkRecords_l29a3c0 = CRntVector<UnkWordObject>;
using UnkRecordSlots_l29a3c0 = CRntVector<UnkRecords_l29a3c0*>;  // per cell, an owned array or none

// A table from names to values: two arrays, each value type with its own reserve and clear.
template <class V>
struct UnkTable_l29a3c0 {
    V* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkTable_l29a3c0() {}  // the derived constructor fills it
    explicit UnkTable_l29a3c0(u32 flags)
        : values(nullptr), keys(nullptr), count(0), capacity(0), step(10), flags(flags),
          allocator(GetDefaultAllocator()) {}
    UnkTable_l29a3c0(UnkTable_l29a3c0&& other)
        : values(other.values), keys(other.keys), count(other.count), capacity(other.capacity), step(other.step),
          flags(other.flags), allocator(other.allocator) {
        other.count = 0;
        other.values = nullptr;
        other.keys = nullptr;
    }

    V* begin() { return values; }
    V* end() { return values + count; }

    // The value under `key`, or end().
    V* Find(const CStrId& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return end();
    }

    void FreeArrays() {
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};

// Per name, the records found for it.
struct UnkRecordTable_l29a3c0 : UnkTable_l29a3c0<UnkRecords_l29a3c0> {
    explicit UnkRecordTable_l29a3c0(u32 flags) : UnkTable_l29a3c0(flags) {}
    UnkRecordTable_l29a3c0(UnkRecordTable_l29a3c0&& other) : UnkTable_l29a3c0(static_cast<UnkTable_l29a3c0&&>(other)) {}
    ~UnkRecordTable_l29a3c0() {
        fn_710027fb10(reinterpret_cast<UnkNavLoadMap<CRntVector<UnkNavLoadPathRecord>>*>(this));
        FreeArrays();
    }

    void Add(const CStrId& key, UnkRecords_l29a3c0&& value) {
        if (count == capacity)
            fn_710027fe8c(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(this), step + count);
        new (&keys[count]) CStrId(key);
        new (&values[count]) UnkRecords_l29a3c0(static_cast<UnkRecords_l29a3c0&&>(value));
        ++count;
    }
};

// Per pair of names, the records found for it.
struct UnkRecordTables_l29a3c0 : UnkTable_l29a3c0<UnkRecordTable_l29a3c0> {
    explicit UnkRecordTables_l29a3c0(u32 flags) : UnkTable_l29a3c0(flags) {}
    UnkRecordTables_l29a3c0(UnkRecordTables_l29a3c0&& other)
        : UnkTable_l29a3c0(static_cast<UnkTable_l29a3c0&&>(other)) {}
    UnkRecordTables_l29a3c0(const UnkRecordTables_l29a3c0& other) {
        fn_71002aa0a4(reinterpret_cast<UnkOuterTable_b0228*>(this),
                      reinterpret_cast<const UnkOuterTable_b0228*>(&other));
    }
    ~UnkRecordTables_l29a3c0() {
        fn_710027f8ac(reinterpret_cast<UnkNavLoadMap<UnkNavLoadMap<CRntVector<UnkNavLoadPathRecord>>>*>(this));
        FreeArrays();
    }

    void Add(const CStrId& key, UnkRecordTable_l29a3c0&& value) {
        if (count == capacity)
            fn_710027fc88(reinterpret_cast<UnkNavLoadMap<UnkNavLoadMap<CRntVector<UnkNavLoadPathRecord>>>*>(this),
                          step + count);
        new (&keys[count]) CStrId(key);
        new (&values[count]) UnkRecordTable_l29a3c0(static_cast<UnkRecordTable_l29a3c0&&>(value));
        ++count;
    }
};

namespace base::global {
template <>
void CRntVector<UnkRecordTables_l29a3c0>::Reserve(u32 n) asm("fn_710027f9d0");
}  // namespace base::global

// The capacity a push grows an array to; it hangs when that leaves no room, as base::global::CRntVector does.
template <class T>
static inline u32 PushCapacity(const CRntVector<T>* list) {
    u32 n = list->count;
    u32 capacity = list->capacity;
    if (capacity <= n && list->step != 0)
        capacity = (n / list->step + 1) * list->step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    return capacity;
}

// Per stage of an item, the records it changes. The copy appends the tables one at a time.
using UnkStageRecords_l29a3c0 = CRntVector<UnkRecordTables_l29a3c0>;
namespace base::global {
template <>
inline CRntVector<UnkRecordTables_l29a3c0>::CRntVector(const CRntVector& other)
    : step(other.step), grow_on_access(other.grow_on_access), flags(other.flags), allocator(other.allocator) {
    Reserve(other.capacity);
    const UnkRecordTables_l29a3c0* from = other.data;
    if (other.count != 0) {
        for (const UnkRecordTables_l29a3c0* last = from + other.count; from != last; ++from) {
            Reserve(PushCapacity(this));
            new (&data[count]) UnkRecordTables_l29a3c0(*from);
            ++count;
        }
    }
}
}  // namespace base::global

namespace {
// Per name, the records of each cell.
struct UnkCellTable_l29a3c0 : UnkTable_l29a3c0<UnkRecordSlots_l29a3c0> {
    UnkCellTable_l29a3c0(UnkCellTable_l29a3c0&& other) : UnkTable_l29a3c0(static_cast<UnkTable_l29a3c0&&>(other)) {}
    ~UnkCellTable_l29a3c0() {
        UnkRecordSlots_l29a3c0* slots = values;
        if (keys) {
            u32 n = count;
            for (u32 i = 0; i < n; ++i)
                keys[i].~CStrId();
        }
        if (slots) {
            u32 n = count;
            for (u32 i = 0; i < n; ++i)
                slots[i].Free();
        }
        count = 0;
        if (keys)
            allocator->Free(keys);
        if (slots)
            allocator->Free(slots);
    }

    void Clear() { reinterpret_cast<base::UnkKeyedVecArray<UnkClone_fn_710027ead8>*>(this)->Clear(); }
};

// A name of a table and the value under it.
using UnkCellTableEntry_l29a3c0 = base::UnkIterValue<UnkCellTable_l29a3c0, CStrId>;
}  // namespace

// Per pair of names, the records of each cell.
struct UnkCellTables_l29a3c0 : UnkTable_l29a3c0<UnkCellTable_l29a3c0> {
    explicit UnkCellTables_l29a3c0(u32 flags) : UnkTable_l29a3c0(flags) {}
    ~UnkCellTables_l29a3c0() {
        Clear();
        FreeArrays();
    }

    void Clear() {
        fn_710027e818(reinterpret_cast<UnkNavLoadMap<UnkNavLoadMap<CRntVector<UnkNavLoadSlot360>>>*>(this));
    }
};

using UnkNavItemTable_l29a3c0 = UnkTable_l29a3c0<UnkStageRecords_l29a3c0>;

// A region of the mesh (fn_71002b3aa0 switches it off and on for an id).
struct UnkRegion_l29a3c0 {
    u8 pad_0x0[0x1ec];
    u16 field_0x1ec;
    u8 pad_0x1ee[0x1a];
};
static_assert(sizeof(UnkRegion_l29a3c0) == 0x208, "UnkRegion_l29a3c0 layout");

struct UnkMesh_l29a3c0 {
    u8 pad_0x0[0x360];
    UnkCellTables_l29a3c0 cell_records;    // 0x360
    UnkNavItemTable_l29a3c0 item_records;  // 0x388
    u8 pad_0x3b0[0x28];
    CRntVector<UnkRegion_l29a3c0> regions;  // 0x3d8
};
static_assert(__builtin_offsetof(UnkMesh_l29a3c0, regions) == 0x3d8, "UnkMesh_l29a3c0 layout");

template <u32 N>
struct UnkNavMeshIdList {
    u32 count;
    u16 ids[N];

    UnkNavMeshIdList() : count(0) {}
};
struct UnkNavMeshBox {
    CVector2D min;
    CVector2D max;
};
void fn_710027a92c(UnkNavMesh* self, const UnkNavMeshBox* box, u32 flags, u32, u32, UnkNavMeshIdList<1024>* out);

// The registry fn_71009c0ba4 returns: an array of entries, each holding the object to refresh at +0x10.
struct UnkNavRefreshEntry {
    u8 pad_0x0[0x10];
    void* object;
};
struct UnkNavRefreshList {
    UnkNavRefreshEntry** data;
    u32 count;
    UnkNavRefreshEntry** begin() const { return data; }
    UnkNavRefreshEntry** end() const { return data + count; }
};
UnkNavRefreshList* fn_71009c0ba4();
void fn_71009c0eb0(UnkOwner* self, u32 stage);  // switches the item to a stage

// The entity a navmesh item belongs to.
struct UnkEntity_l29a3c0 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0xc];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkItem_l29a3c0 {
    u8 pad_0x0[0x18];
    UnkEntity_l29a3c0* entity;  // 0x18
    u8 pad_0x20[0x130];
    u32 stage_count;  // 0x150
};

static inline UnkOwner* AsOwner(UnkItem_l29a3c0* item) { return reinterpret_cast<UnkOwner*>(item); }

// A counted reference that starts empty and takes a new reference to the other's resource.
struct UnkNavResRef_b64a2 {
    base::core::CAsset* ptr;

    explicit UnkNavResRef_b64a2(const UnkSpawnDefRef_b52& other);
    ~UnkNavResRef_b64a2() {
        base::core::CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};
void fn_71002a790c(base::global::CRntVector<UnkNavResRef_b64a2>* self, u32 capacity);

// A counted reference like UnkResRef (base/UnkResKey.h) whose destructor reads the pointer once.
struct UnkSpawnDefRef_b52 {
    base::core::CAsset* ptr;

    UnkSpawnDefRef_b52& operator=(const UnkSpawnDefRef_b52& other) {
        base::core::CAsset* p = other.ptr;
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
        return *this;
    }
    ~UnkSpawnDefRef_b52() {
        base::core::CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};

inline UnkNavResRef_b64a2::UnkNavResRef_b64a2(const UnkSpawnDefRef_b52& other) {
    ptr = nullptr;
    if (ptr != other.ptr) {
        base::core::CAsset* p = other.ptr;
        if (p)
            ++p->ref_count;
        base::core::CAsset* old = ptr;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        ptr = p;
    }
}

struct UnkWeakTarget;
struct UnkTargetHolder_l28a764 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkActor_l28a764 {
    u8 pad_0x0[0x48];
    base::global::CStrId type;  // 0x48
    u8 pad_0x50[0x168];
    u8 part[0x10];  // 0x1b8, a UnkBreakablePart

    UnkWeakTarget* Target() {
        auto* holder = reinterpret_cast<UnkTargetHolder_l28a764*>(
            *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(part)));
        return holder ? holder->target : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkActor_l28a764, part) == 0x1b8, "layout");

struct UnkActorEntry_l28a764 {
    u8 pad_0x0[0x10];
    UnkActor_l28a764* actor;  // 0x10
};

struct UnkActorList_l28a764 {
    UnkActorEntry_l28a764** data;
    u32 count;

    UnkActorEntry_l28a764** begin() const { return data; }
    UnkActorEntry_l28a764** end() const { return data + count; }
};
UnkActorList_l28a764* fn_71011267fc();

// What the record builder works from: the mesh and the definitions of the actors that move on it.
struct UnkRecordBuilder_l29a3c0 {
    UnkMesh_l29a3c0* mesh;
    CRntVector<UnkNavResRef_b64a2>* defs;
};
// Fills `out` with the records of the cells listed (of every cell when the list is empty).
void fn_71002a0d14(UnkRecordBuilder_l29a3c0* self, UnkCellTables_l29a3c0* out, const UnkNavMeshIdList<1024>* cells);

template <class T>
static inline void DeleteArray(CRntVector<T>* array) {
    if (array) {
        array->Free();
        delete array;
    }
}

static inline bool Contains(const CRntVector<UnkNavResRef_b64a2>& list, const UnkSpawnDefRef_b52& def) {
    for (u32 i = 0; i < list.count; ++i)
        if (list.data[i].ptr == def.ptr)
            return true;
    return false;
}

static inline void Add(CRntVector<UnkNavResRef_b64a2>* list, const UnkSpawnDefRef_b52& def) {
    fn_71002a790c(list, PushCapacity(list));
    new (&list->data[list->count]) UnkNavResRef_b64a2(def);
    ++list->count;
}

static inline void Add(UnkStageRecords_l29a3c0* list, UnkRecordTables_l29a3c0&& tables) {
    list->Reserve(PushCapacity(list));
    new (&list->data[list->count]) UnkRecordTables_l29a3c0(static_cast<UnkRecordTables_l29a3c0&&>(tables));
    ++list->count;
}

// The element at `index`, growing a growable array to cover it first.
static inline UnkRecordTables_l29a3c0* GrowAt(UnkStageRecords_l29a3c0* list, u32 index) {
    if (list->grow_on_access && list->count <= index) {
        u32 capacity = list->capacity;
        if (capacity <= index && list->step != 0)
            capacity = (index / list->step + 1) * list->step;
        list->Reserve(capacity);
        list->Reserve(index + 1);
        for (u32 i = list->count; i < index + 1; ++i)
            new (&list->data[i]) UnkRecordTables_l29a3c0(0xe);
        list->count = index + 1;
    }
    return &list->data[index];
}

static inline void Add(UnkNavItemTable_l29a3c0* table, const CStrId& key, const UnkStageRecords_l29a3c0& value) {
    if (table->count == table->capacity)
        fn_710027f6fc(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(table), table->step + table->count);
    new (&table->keys[table->count]) CStrId(key);
    new (&table->values[table->count]) UnkStageRecords_l29a3c0(value);
    ++table->count;
}

// The table under the entry's name, added empty when there is none.
static inline UnkRecordTable_l29a3c0* GetOrAdd(UnkRecordTables_l29a3c0* tables, const UnkCellTableEntry_l29a3c0& entry) {
    UnkRecordTable_l29a3c0* table = tables->Find(entry.Index());
    if (table == tables->end()) {
        tables->Add(entry.Index(), UnkRecordTable_l29a3c0(0xe));
        table = tables->Find(entry.Index());
    }
    return table;
}

static inline bool Contains(const UnkRecords_l29a3c0& list, const UnkWordObject& record) {
    for (const UnkWordObject& other : list)
        if (record.field_0x0 == other.field_0x0 &&
            fn_71002a6f34(reinterpret_cast<const UnkLinkRecord_2a6f34*>(&record.object),
                          reinterpret_cast<const UnkLinkRecord_2a6f34*>(&other.object)))
            return true;
    return false;
}

static inline bool IsTileOfKind(UnkRegion_l29a3c0* region, u32 kind) {
    return fn_7100c9e960(fn_71002b37d8(region)) == kind;
}

// Puts every navmesh item back in its first stage.
static inline void ResetItems() {
    for (UnkNavRefreshEntry* entry : *fn_71009c0ba4()) {
        void* object = entry ? entry->object : nullptr;
        if (object)
            fn_71009bfda8(static_cast<UnkOwner*>(object), nullptr);
    }
}

void fn_710029a3c0(UnkNavGenerator_ovb0229* self, UnkNavMesh* navmesh) {
    UnkMesh_l29a3c0* mesh = reinterpret_cast<UnkMesh_l29a3c0*>(navmesh);
    GetDefaultAllocator()->GetFreeSize();
    for (UnkCellTable_l29a3c0* table = mesh->cell_records.begin(); table != mesh->cell_records.end(); ++table) {
        for (UnkRecordSlots_l29a3c0* slots = table->begin(); slots != table->end(); ++slots) {
            for (UnkRecords_l29a3c0** p = slots->begin(); p != slots->end(); ++p)
                DeleteArray(*p);
            slots->count = 0;
        }
        table->Clear();
    }
    mesh->cell_records.Clear();
    fn_710027e93c(reinterpret_cast<UnkNavTablesE93c*>(&mesh->item_records));
    GetDefaultAllocator()->GetFreeSize();

    CStrId breakable_tile("BreakableTile", true);
    for (UnkRegion_l29a3c0& region : mesh->regions) {
        if (region.field_0x1ec == 0)
            continue;
        bool solid = true;
        if (fn_71002b37d8(&region) &&
            (IsTileOfKind(&region, 5) || IsTileOfKind(&region, 6) || IsTileOfKind(&region, 9)))
            solid = false;
        fn_71002b3aa0(reinterpret_cast<UnkOwner_71002b3828*>(&region), solid, &breakable_tile);
    }
    ResetItems();
    GetDefaultAllocator()->GetFreeSize();

    CRntVector<UnkNavResRef_b64a2> defs(0xf);
    for (UnkActorEntry_l28a764* entry : *fn_71011267fc()) {
        UnkActor_l28a764* actor = entry ? entry->actor : nullptr;
        if (actor && actor->Target()) {
            UnkSpawnDefRef_b52 def = fn_71011938bc(g_unk_71726a0220, &actor->type, &g_empty_file_path_id);
            if (def.ptr && !Contains(defs, def))
                Add(&defs, def);
        }
    }
    fn_71002191a4(g_unk_7101d47300, 1);

    UnkRecordBuilder_l29a3c0 builder = {mesh, &defs};
    GetDefaultAllocator()->GetFreeSize();
    UnkNavMeshIdList<1024> every_cell;
    fn_71002a0d14(&builder, &mesh->cell_records, &every_cell);
    GetDefaultAllocator()->GetFreeSize();

    for (UnkNavRefreshEntry* entry : *fn_71009c0ba4()) {
        UnkItem_l29a3c0* item = static_cast<UnkItem_l29a3c0*>(entry ? entry->object : nullptr);
        if (!item)
            continue;

        CVector2D center;
        {
            f32 x = item->entity->x;
            f32 y = item->entity->y;
            f32 z = item->entity->z;
            CVector3D position = {x, y, z};
            fn_710007b430(&center, &position);
        }
        UnkNavMeshBox box = {{center.x - 1000.0f, center.y - 1000.0f}, {center.x + 1000.0f, center.y + 1000.0f}};
        UnkNavMeshIdList<1024> cells;
        fn_710027a92c(navmesh, &box, 1, 0, 1, &cells);

        UnkStageRecords_l29a3c0 stages(0xf);
        for (u32 stage = 0; stage < item->stage_count; ++stage) {
            Add(&stages, UnkRecordTables_l29a3c0(0xe));
            UnkRecordTables_l29a3c0* changes = GrowAt(&stages, stages.count - 1);
            if (stage == 0)
                continue;

            fn_71009c0eb0(AsOwner(item), stage);
            UnkCellTables_l29a3c0 found(0xe);
            fn_71002a0d14(&builder, &found, &cells);
            {
                UnkCellTableEntry_l29a3c0 entry;
                entry.state = 2;
                entry.ref.index = found.keys;
                entry.ref.element = found.values;
                for (; entry.ref.index != found.keys + found.count; ++entry.ref.index, ++entry.ref.element) {
                    UnkCellTable_l29a3c0& table = entry.Element();
                    for (CStrId* name = table.keys; name != table.keys + table.count; ++name) {
                        UnkRecordTable_l29a3c0* by_name = GetOrAdd(changes, entry);
                        by_name->Add(*name, UnkRecords_l29a3c0(0xf));
                        UnkRecords_l29a3c0* added = by_name->Find(*name);
                        for (u16 cell = 0; cell < fn_710027a320(navmesh); ++cell) {
                            UnkRecords_l29a3c0& records = *table.Find(*name)->data[cell];
                            auto* slots = reinterpret_cast<CRntVector<UnkRecordSlot_l29a3c0>*>(
                                mesh->cell_records.Find(entry.Index())->Find(*name));
                            const UnkRecords_l29a3c0* known = reinterpret_cast<UnkRecords_l29a3c0*&>(slots->GrowAt(cell));
                            for (const UnkWordObject& record : records) {
                                if (Contains(*known, record))
                                    continue;
                                UnkWordObject copy(record);
                                fn_71002a1778(added, &copy);
                            }
                        }
                        GetDefaultAllocator()->GetFreeSize();
                    }
                }
            }

            for (UnkCellTable_l29a3c0& table : found) {
                for (UnkRecordSlots_l29a3c0& slots : table) {
                    for (UnkRecords_l29a3c0* records : slots)
                        DeleteArray(records);
                    slots.count = 0;
                }
                table.Clear();
            }
            found.Clear();
        }
        fn_71009bfda8(AsOwner(item), nullptr);
        Add(&mesh->item_records, item->entity->name, stages);
        stages.Free();
    }
    defs.Clear();
    defs.Free();
    fn_71002191a4(g_unk_7101d47300, 1);
}
