// UnkTU365 (navmesh::CNavMeshGenerator): groups the mesh's cells into connected regions, makes a named item for
// each one, links the items whose regions touch at the middle of the border they share, and puts each item's
// centre at the mean of its cells' corners.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <new>

#include "base/UnkIdKindKey.h"
#include "base/UnkLinkedList.h"
#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkTU365.h"
#include "game/UnkTU367.h"
#include "game/navmesh/CNavMesh.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkNavMeshItem;
struct UnkElem_l29c39c;
struct UnkNavRecord_l2a07a4;
struct UnkKeyCtor_b0228;
struct UnkEntryArray_b0228;

struct UnkKeyNode_l29e710 {
    void* key;
    UnkKeyNode_l29e710* next;
};

// The keys the generator collects before it starts.
struct UnkKeys_l29e710 : base::UnkVtableList<UnkKeyNode_l29e710> {
    UnkKeys_l29e710() {
        vtable = g_unk_7101a21010 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkKeys_l29e710() {
        vtable = g_unk_7101a21010 + 0x10;
        base::IAllocator* owner = allocator;
        for (UnkKeyNode_l29e710* node = head; node;) {
            UnkKeyNode_l29e710* next = node->next;
            owner->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkVec2_l29e710 {
    f32 x;
    f32 y;

    UnkVec2_l29e710() {}
    UnkVec2_l29e710(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2_l29e710(const UnkVec2_l29e710& other) : x(other.x), y(other.y) {}
    UnkVec2_l29e710& operator=(const UnkVec2_l29e710& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

// A hit on a mesh (UnkNavMeshHit), its point copied as two floats.
struct UnkHit_l29e710 {
    u16 cell;
    u8 side;
    UnkVec2_l29e710 point;

    UnkHit_l29e710() { fn_7100287598(reinterpret_cast<UnkNavMeshHit*>(this)); }
    ~UnkHit_l29e710() { fn_710028760c(reinterpret_cast<UnkElem_7100286624*>(this)); }
};
static_assert(sizeof(UnkHit_l29e710) == 0xc, "UnkHit_l29e710 layout");

// An id that sets its own `data` in the copy, not through CStrId's copy constructor.
struct UnkKey_l29e710 : CStrId {
    UnkKey_l29e710(const CStrId& other) : CStrId(other) {}
    UnkKey_l29e710(const UnkKey_l29e710& other) : CStrId(BuiltOutOfLine()) {
        data = other.data;
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
};

// An entry of an item's list: a key, a counted weak handle and a value.
struct UnkItemEntry_l29e710 {
    UnkKey_l29e710 key;
    WeakHandle* handle;
    u32 value;

    UnkItemEntry_l29e710(const CStrId& key_, u32 value_) : key(key_), handle(nullptr), value(value_) {}
    UnkItemEntry_l29e710(const UnkItemEntry_l29e710& other) : key(other.key) {
        handle = nullptr;
        AssignRef(&handle, other.handle);
        value = other.value;
    }
    ~UnkItemEntry_l29e710() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};
static_assert(sizeof(UnkItemEntry_l29e710) == 0x18, "UnkItemEntry_l29e710 layout");

// Up to 8 entries stored right after the count, so 4-byte aligned.
struct alignas(8) UnkItemEntries_l29e710 {
    u32 count;
    u32 storage[8 * sizeof(UnkItemEntry_l29e710) / 4];

    UnkItemEntries_l29e710() : count(0) {}
    UnkItemEntries_l29e710(const UnkItemEntries_l29e710& other) {
        for (u32 i = 0; i < other.count; ++i)
            new (At(i)) UnkItemEntry_l29e710(*other.At(i));
        count = other.count;
    }
    ~UnkItemEntries_l29e710() {
        for (u32 i = 0; i < count; ++i)
            At(i)->~UnkItemEntry_l29e710();
        count = 0;
    }

    void Add(UnkItemEntry_l29e710&& entry) {
        UnkItemEntry_l29e710* slot = At(count);
        CStrId::MoveConstruct(&slot->key, entry.key);
        slot->handle = entry.handle;
        entry.handle = nullptr;
        slot->value = entry.value;
        ++count;
    }

    UnkItemEntry_l29e710* begin() { return reinterpret_cast<UnkItemEntry_l29e710*>(storage); }
    const UnkItemEntry_l29e710* begin() const { return reinterpret_cast<const UnkItemEntry_l29e710*>(storage); }
    UnkItemEntry_l29e710* At(u32 i) { return &begin()[i]; }
    const UnkItemEntry_l29e710* At(u32 i) const { return &begin()[i]; }
};

// An item of the mesh (UnkNavMeshItem): a named group of cells.
struct UnkItem_l29e710 {
    u64 mesh;
    CStrId name;  // 0x8
    s32 index;
    u8 pad_0x14[0xb4];
    CRntVector<u16> cells;  // 0xc8
    u8 pad_0xf0[0x28];
    base::math::CVector2D center;  // 0x118
    u8 pad_0x120[0xe8];

    UnkItem_l29e710(UnkNavMesh* mesh, const CStrId& name, s32 index, bool flag, UnkItemEntries_l29e710 entries,
                    UnkVec2_l29e710 center, u16 field_0x1ec, u8 field_0x1ee);  // fn_71002b2f68
    UnkItem_l29e710(UnkItem_l29e710&& other);                                  // fn_71002b3114
    ~UnkItem_l29e710();                                                        // fn_71002b3328
};
static_assert(__builtin_offsetof(UnkItem_l29e710, center) == 0x118, "UnkItem_l29e710 layout");
static_assert(sizeof(UnkItem_l29e710) == 0x208, "UnkItem_l29e710 layout");

struct UnkCell_l29e710 {
    u8 pad_0x0[0x68];
    UnkItem_l29e710* item;  // 0x68

    void SetItem(UnkItem_l29e710* item_) { item = item_; }
};
static_assert(sizeof(UnkCell_l29e710) == 0x70, "UnkCell_l29e710 layout");

struct UnkMesh_l29e710 {
    u8 pad_0x0[0x290];
    CRntVector<UnkCell_l29e710> cells;  // 0x290
    u8 pad_0x2b8[0x120];
    CRntVector<UnkItem_l29e710> items;  // 0x3d8
};
static_assert(__builtin_offsetof(UnkMesh_l29e710, items) == 0x3d8, "UnkMesh_l29e710 layout");

// A link from an item to a neighbour: the neighbour, the sides they share and the point to cross at.
struct UnkLink_l29e710 {
    UnkItem_l29e710* item;
    CRntVector<UnkIdKindKey> sides;  // 0x8
    UnkHit_l29e710 hit;              // 0x30

    explicit UnkLink_l29e710(UnkItem_l29e710* item);  // fn_71002b525c
    ~UnkLink_l29e710();                               // fn_71002b52a4
};

struct UnkRegion_l29e710;

// The sides a region shares with a neighbour.
struct UnkBorder_l29e710 {
    UnkRegion_l29e710* neighbour = nullptr;
    CRntVector<UnkIdKindKey> sides{0xf};

    ~UnkBorder_l29e710() { sides.Free(); }
};
static_assert(sizeof(UnkBorder_l29e710) == 0x30, "UnkBorder_l29e710 layout");

inline void fn_71002a0680(UnkRegion_l29e710* self);

// A connected group of cells.
struct UnkRegion_l29e710 {
    u32 index = 0xffffffff;
    CRntVector<u16> cells{0xf};                  // 0x8
    CRntVector<UnkBorder_l29e710> borders{0xf};  // 0x30
    bool flag = false;                           // 0x58

    ~UnkRegion_l29e710() { fn_71002a0680(this); }
};
static_assert(sizeof(UnkRegion_l29e710) == 0x60, "UnkRegion_l29e710 layout");

inline void fn_71002a0680(UnkRegion_l29e710* self) {
    self->borders.Free();
    self->cells.Free();
}

// The array's out-of-line reserve, append and element access.
void fn_71002a9960(char* p0, u32 p1);
char* fn_71002a9fac(char* p0, char* p1);
UnkElem_l29c39c* fn_710029c39c(CRntVector<UnkElem_l29c39c>* self, u32 index);

// An array of regions with a fixed capacity (a CRntVector that never grows).
struct UnkRegions_l29e710 {
    UnkRegion_l29e710* data = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u32 step = 0;
    bool grow_on_access = false;
    u32 flags = 0xf;
    base::IAllocator* allocator = GetDefaultAllocator();

    explicit UnkRegions_l29e710(u32 n) { fn_71002a9960(reinterpret_cast<char*>(this), n); }
    ~UnkRegions_l29e710() {
        if (data) {
            for (u32 i = 0; i < count; ++i)
                data[i].~UnkRegion_l29e710();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }

    void Add(UnkRegion_l29e710&& region) {
        fn_71002a9fac(reinterpret_cast<char*>(this), reinterpret_cast<char*>(&region));
    }
    UnkRegion_l29e710* At(u32 i) {
        return reinterpret_cast<UnkRegion_l29e710*>(
            fn_710029c39c(reinterpret_cast<CRntVector<UnkElem_l29c39c>*>(this), i));
    }
    // The region that holds `cell`, or -1.
    s32 Find(u16 cell) const {
        for (u32 i = 0; i < count; ++i) {
            for (u32 j = 0; j < data[i].cells.count; ++j) {
                if (data[i].cells.data[j] == cell)
                    return i;
            }
        }
        return -1;
    }
};

struct UnkNamedObject_l29e710 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkEntrySource_l29e710 {
    u8 pad_0x0[0x30];
    UnkNamedObject_l29e710* object;  // 0x30
};

struct UnkSourceEntry_l29e710 {
    UnkEntrySource_l29e710* source;
    u32 value;
};

void fn_71002a6488(UnkEntryArray_b0228* self, u32 new_count);

// What a level gives for the region around some cells: its name, two values and the item's entries.
struct UnkZone_l29e710 {
    CStrId name;
    u16 field_0x8;
    u8 field_0xa;
    CRntVector<UnkSourceEntry_l29e710> entries;  // 0x10
    CRntVector<u16> cells;                       // 0x38
};
static_assert(sizeof(UnkZone_l29e710) == 0x60, "UnkZone_l29e710 layout");

struct UnkZones_l29e710 : CRntVector<UnkZone_l29e710> {
    UnkZones_l29e710() : CRntVector(0xf) {}
    ~UnkZones_l29e710() {
        if (data) {
            fn_71002a6488(reinterpret_cast<UnkEntryArray_b0228*>(this), 0);
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkEdge_l29e710 {
    u8 pad_0x0[0x8];
    f32 length;                       // 0x8
    base::math::CVector2D direction;  // 0xc
};

struct UnkSideNode_l29e710 {
    UnkIdKindKey key;
    UnkSideNode_l29e710* next;  // 0x8

    explicit UnkSideNode_l29e710(const UnkIdKindKey& key_) : key(key_), next(nullptr) {}
};

// A run of sides that join end to end.
struct UnkSideChain_l29e710 : base::UnkLinkedList<UnkSideNode_l29e710> {
    UnkSideChain_l29e710() {
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    bool HasSides() const { return head != nullptr; }
    ~UnkSideChain_l29e710() { ClearDestroying(); }

    UnkSideNode_l29e710* NewNode(const UnkIdKindKey& key) {
        auto* node = static_cast<UnkSideNode_l29e710*>(allocator->Allocate(sizeof(UnkSideNode_l29e710), 8, flags));
        if (node)
            new (node) UnkSideNode_l29e710(key);
        return node;
    }
    void Append(const UnkIdKindKey& key) {
        if (UnkSideNode_l29e710* node = NewNode(key))
            PushBack(node);
    }
    void Prepend(const UnkIdKindKey& key) {
        if (UnkSideNode_l29e710* node = NewNode(key))
            PushFront(node);
    }
};

struct UnkKeyList_l292e20;
void fn_7100292e20(UnkNoArg, UnkKeyList_l292e20* out);
struct UnkRegionList_l29ccec;
struct UnkTileGroupList_l29ccec;
void fn_710029ccec(UnkNoArg, UnkNavMesh* mesh, UnkRegionList_l29ccec* regions, const UnkTileGroupList_l29ccec* groups);
bool fn_71002b00b4(UnkNavMeshCell* cell, UnkNavMesh* mesh, u32 flags);
struct UnkNavArea_l29c4c0;
struct UnkCellGroup_l29be90;
void fn_710029be90(void* self, UnkNavMesh* mesh, u16 start, UnkNavArea_l29c4c0* area,
                   CRntVector<UnkNavArea_l29c4c0>* areas, CRntVector<UnkCellGroup_l29be90>* groups);
UnkNavMeshItem* fn_7100279dd4(base::global::CRntVector<UnkNavMeshItem>* self, u32 index);
UnkNavRecord_l2a07a4* fn_71002a07a4(CRntVector<UnkNavRecord_l2a07a4>* self, u32 index);
UnkKeyCtor_b0228* fn_71002a0a00(CRntVector<UnkKeyCtor_b0228>* self, u32 index);
char* fn_71002a0bb0(char* p0, char* p1);
u16* fn_71000d1d24(void* vec, u32 index);

static inline UnkNavMesh* AsMesh(UnkMesh_l29e710* mesh) {
    return reinterpret_cast<UnkNavMesh*>(mesh);
}

static inline UnkNavMeshCell* Cell(UnkMesh_l29e710* mesh, u16 id) {
    return fn_710027a33c(AsMesh(mesh), id);
}

static inline UnkItem_l29e710* ItemAt(UnkMesh_l29e710* mesh, u32 index) {
    return reinterpret_cast<UnkItem_l29e710*>(
        fn_7100279dd4(reinterpret_cast<CRntVector<UnkNavMeshItem>*>(&mesh->items), index));
}

// Moves `item` in at the end of the mesh's items, growing the array to the next multiple of its step.
static inline void AddItem(UnkMesh_l29e710* mesh, UnkItem_l29e710&& item) {
    CRntVector<UnkItem_l29e710>& items = mesh->items;
    u32 count = items.count;
    u32 capacity = items.capacity;
    if (capacity <= count && items.step != 0)
        capacity = items.GrownCapacity(count);
    if ((s32)count >= (s32)capacity)
        for (;;) {
        }
    items.Reserve(capacity);
    new (&items.data[items.count]) UnkItem_l29e710(static_cast<UnkItem_l29e710&&>(item));
    ++items.count;
}

static inline UnkBorder_l29e710* BorderAt(UnkRegion_l29e710* region, u32 index) {
    return reinterpret_cast<UnkBorder_l29e710*>(
        fn_71002a07a4(reinterpret_cast<CRntVector<UnkNavRecord_l2a07a4>*>(&region->borders), index));
}

static inline UnkIdKindKey* SideAt(CRntVector<UnkIdKindKey>* sides, u32 index) {
    return reinterpret_cast<UnkIdKindKey*>(
        fn_71002a0a00(reinterpret_cast<CRntVector<UnkKeyCtor_b0228>*>(sides), index));
}

// Destroys the side at `index` and moves the later ones down.
static inline void EraseSide(CRntVector<UnkIdKindKey>* sides, u32 index) {
    if (index < sides->count) {
        sides->data[index].~UnkIdKindKey();
        for (u32 i = index; i < sides->count - 1; ++i) {
            *(sides->data + i) = *(sides->data + i + 1);
            (sides->data + i + 1)->~UnkIdKindKey();
        }
        --sides->count;
    }
}

static inline void AddLink(UnkItem_l29e710* item, UnkLink_l29e710* link) {
    fn_71002a0bb0(reinterpret_cast<char*>(item), reinterpret_cast<char*>(link));
}

// The mesh's cell at `index`, growing the array to cover it.
static inline UnkCell_l29e710* CellAt(CRntVector<UnkCell_l29e710>& cells, u32 index) {
    u32 count = cells.count;
    if (cells.grow_on_access && count <= index) {
        u32 capacity = cells.capacity;
        if (capacity <= index && cells.step != 0)
            capacity = (index / cells.step + 1) * cells.step;
        fn_7100279600(reinterpret_cast<CRntVector<UnkNavLoadCell>*>(&cells), capacity);
        u32 n = index + 1;
        fn_7100279600(reinterpret_cast<CRntVector<UnkNavLoadCell>*>(&cells), n);
        for (u32 i = cells.count; i < n; ++i)
            fn_71002af630(reinterpret_cast<UnkNavMeshCell*>(&cells.data[i]));
        cells.count = n;
    }
    return &cells.data[index];
}

// The first `value`, or the end.
inline const u16* Find(const CRntVector<u16>& values, const u16& value) {
    for (u32 i = 0; i < values.count; ++i) {
        if (values.data[i] == value)
            return &values.data[i];
    }
    return values.end();
}

inline bool Contains(const CRntVector<u16>& values, const u16& value) {
    return Find(values, value) != values.end();
}

inline UnkIdKindKey* FindSide(CRntVector<UnkIdKindKey>& sides, const UnkIdKindKey* side) {
    for (u32 i = 0; i < sides.count; ++i) {
        if (sides.data[i].id == side->id && sides.data[i].kind == side->kind)
            return &sides.data[i];
    }
    return &sides.data[sides.count];
}

inline void AddSide(CRntVector<UnkIdKindKey>& sides, const UnkIdKindKey* side) {
    if (FindSide(sides, side) == &sides.data[sides.count])
        sides.PushBackCopy(*side);
}

// The zone that covers `cell`, or null.
static inline UnkZone_l29e710* FindZone(const UnkZones_l29e710& zones, u16 cell) {
    UnkZone_l29e710* end = zones.data + zones.count;
    for (UnkZone_l29e710* zone = zones.data; zone != end; ++zone) {
        if (Contains(zone->cells, cell))
            return zone;
    }
    return nullptr;
}

static inline bool NameIs(const CStrId& name, const char* text) {
    CRntString str(text);
    ++name.data->reads;
    return name.data->string.key == str.key;
}

static inline void CopyText(char* out, const char* text) {
    memcpy(out, text, strlen(text) + 1);
}

static inline bool Near(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

static inline UnkVec2_l29e710 Scaled(const base::math::CVector2D& v, f32 scale) {
    return UnkVec2_l29e710(v.x * scale, v.y * scale);
}
static inline UnkVec2_l29e710 Sum(const UnkVec2_l29e710& a, const base::math::CVector2D& b) {
    return UnkVec2_l29e710(a.x + b.x, a.y + b.y);
}

static inline void InitSegment(UnkNavMeshSideSegment* segment) {
    segment->start = {0.0f, 0.0f};
    segment->end = {0.0f, 0.0f};
    segment->field_0x10 = -1.0f;
}

// Notes whether an item has the name.
struct UnkNameCheck_l29e710 {
    const char* name;
    bool found;

    explicit UnkNameCheck_l29e710(const char* name_) : name(name_), found(false) {}
    void operator()(const UnkItem_l29e710& item) {
        if (NameIs(item.name, name))
            found = true;
    }
};

// The entries of an item in `zone`.
static inline void AddEntries(UnkItemEntries_l29e710& entries, const UnkZone_l29e710& zone) {
    for (UnkSourceEntry_l29e710 *entry = zone.entries.data, *end = entry + zone.entries.count; entry != end; ++entry)
        entries.Add(UnkItemEntry_l29e710(entry->source->object->name, entry->value));
}

// The first of the numbered names `text`x00, `text`x01, ... that no item has.
static inline CStrId FreeItemName(UnkMesh_l29e710* mesh, const char* text) {
    char numbered[128];
    u32 number = 0;
    bool taken;
    do {
        sprintf(numbered, "%sx%02d", text, number);
        taken =
            std::for_each(mesh->items.data, mesh->items.data + mesh->items.count, UnkNameCheck_l29e710(numbered)).found;
        ++number;
    } while (taken);
    return CStrId(numbered, true);
}

// The name of an item in `zone`: the zone's own when one region alone lies in it, else the first of its numbered
// names that no item has.
static inline CStrId ZoneItemName(UnkMesh_l29e710* mesh, const UnkRegions_l29e710& regions,
                                  const UnkZones_l29e710& zones, const UnkZone_l29e710& zone) {
    char text[128];
    CopyText(text, zone.name.Text());
    u32 same = 0;
    for (UnkRegion_l29e710 *other = regions.data, *end = other + regions.count; other != end; ++other) {
        UnkZone_l29e710* other_zone = FindZone(zones, other->cells.data[0]);
        if (other_zone && NameIs(other_zone->name, text))
            ++same;
    }
    if (same == 1)
        return CStrId(text, true);

    return FreeItemName(mesh, text);
}

// NON_MATCHING(minor): in the inlined FindZone (+0x5a4) the array of the region's cells is loaded before the zones' in
// the original, two instructions after it here.
struct UnkNavGenerator_ovb0229;

void fn_710029e710(UnkNavGenerator_ovb0229* self, UnkNavMesh* nav_mesh) {
    UnkMesh_l29e710* mesh = reinterpret_cast<UnkMesh_l29e710*>(nav_mesh);
    UnkKeys_l29e710 keys;
    fn_7100292e20(UnkNoArg(), reinterpret_cast<UnkKeyList_l292e20*>(&keys));
    UnkZones_l29e710 zones;
    fn_710029ccec(UnkNoArg(), nav_mesh, reinterpret_cast<UnkRegionList_l29ccec*>(&zones),
                  reinterpret_cast<const UnkTileGroupList_l29ccec*>(&keys));

    for (u32 i = 0; i < mesh->cells.count; ++i)
        mesh->cells.data[i].item = nullptr;
    mesh->items.Clear();

    UnkRegions_l29e710 regions(5000);
    for (u16 id = 0; id < fn_710027a320(AsMesh(mesh)); ++id) {
        if (regions.Find(id) != -1)
            continue;
        regions.Add(UnkRegion_l29e710());
        UnkRegion_l29e710* region = regions.At(regions.count - 1);
        region->index = regions.count - 1;
        region->cells.PushBack(id);
        region->flag = fn_71002b00b4(Cell(mesh, id), reinterpret_cast<UnkNavMesh*>(mesh), 1);
        fn_710029be90(self, AsMesh(mesh), id, reinterpret_cast<UnkNavArea_l29c4c0*>(region),
                      reinterpret_cast<CRntVector<UnkNavArea_l29c4c0>*>(&regions),
                      reinterpret_cast<CRntVector<UnkCellGroup_l29be90>*>(&zones));
    }

    if (regions.count == 0) {
        // Nothing to group: one item for the whole mesh.
        AddItem(mesh, UnkItem_l29e710(AsMesh(mesh), CStrId("Zone0", true), 0, false, UnkItemEntries_l29e710(),
                                      UnkVec2_l29e710(0.0f, 0.0f), 0, 0xff));
        for (u32 i = 0; i < mesh->cells.count; ++i)
            mesh->cells.data[i].SetItem(ItemAt(mesh, 0));
        return;
    }

    // An item for each region, named after the zone it is in, or numbered.
    u32 unnamed = 0;
    for (u32 r = 0; r < regions.count; ++r) {
        UnkRegion_l29e710* region = regions.At(r);
        CStrId name = g_empty_str_id;
        UnkZone_l29e710* zone = FindZone(zones, region->cells.GrowAt(0));
        if (zone) {
            name.ReleaseAndTake(ZoneItemName(mesh, regions, zones, *zone));
        } else {
            char text[128];
            sprintf(text, "Zone_%03d", unnamed);
            name.ReleaseAndTake(CStrId(text, true));
            ++unnamed;
        }

        UnkItemEntries_l29e710 entries;
        u16 field_0x1ec = 0;
        u8 field_0x1ee = 0xff;
        if (zone) {
            AddEntries(entries, *zone);
            field_0x1ec = zone->field_0x8;
            field_0x1ee = zone->field_0xa;
        }
        AddItem(mesh, UnkItem_l29e710(AsMesh(mesh), name, r, region->flag, entries, UnkVec2_l29e710(0.0f, 0.0f),
                                      field_0x1ec, field_0x1ee));
    }

    // The links between the items of neighbouring regions, one for each run of joined sides.
    for (u32 r = 0; r < regions.count; ++r) {
        UnkRegion_l29e710* region = regions.At(r);
        for (u32 b = 0; b < region->borders.count; ++b) {
            UnkBorder_l29e710* border = BorderAt(region, b);
            CRntVector<UnkIdKindKey>* sides = &border->sides;
            if (sides->count == 1) {
                UnkLink_l29e710 link(ItemAt(mesh, border->neighbour->index));
                AddSide(link.sides, SideAt(sides, 0));
                UnkHit_l29e710 hit;
                UnkNavMeshSideSegment segment;
                InitSegment(&segment);
                fn_71002afea8(Cell(mesh, SideAt(sides, 0)->id), &SideAt(sides, 0)->kind, &segment);
                hit.cell = SideAt(sides, 0)->id;
                hit.side = SideAt(sides, 0)->kind;
                f32 x = segment.end.x - segment.start.x;
                f32 y = segment.end.y - segment.start.y;
                f32 distance = sqrtf(x * x + y * y);
                if (distance != 0.0f) {
                    f32 scale = 1.0f / distance;
                    x *= scale;
                    y *= scale;
                }
                f32 length = fn_7100125fbc(reinterpret_cast<const UnkSegment2D*>(&segment));
                hit.point = UnkVec2_l29e710(segment.start.x + x * length * 0.5f, segment.start.y + y * length * 0.5f);
                link.hit = hit;
                AddLink(ItemAt(mesh, r), &link);
            } else {
                while (sides->count != 0) {
                    UnkLink_l29e710 link(ItemAt(mesh, border->neighbour->index));
                    UnkSideChain_l29e710 chain;
                    chain.Append(*SideAt(sides, 0));
                    EraseSide(sides, 0);

                    // Lengthen the run at its front, then at its back, while a side joins it.
                    for (;;) {
                        UnkNavMeshCell* front = Cell(mesh, chain.head->key.id);
                        UnkNavMeshSideSegment segment;
                        InitSegment(&segment);
                        fn_71002afea8(front, &chain.head->key.kind, &segment);
                        bool found = false;
                        for (u32 i = 0; i < sides->count; ++i) {
                            UnkNavMeshCell* cell = Cell(mesh, SideAt(sides, i)->id);
                            UnkNavMeshSideSegment other;
                            InitSegment(&other);
                            fn_71002afea8(cell, &SideAt(sides, i)->kind, &other);
                            if (Near(segment.start.x, other.end.x) && Near(segment.start.y, other.end.y)) {
                                chain.Prepend(*SideAt(sides, i));
                                EraseSide(sides, i);
                                found = true;
                                break;
                            }
                        }
                        if (!found)
                            break;
                    }
                    for (;;) {
                        UnkNavMeshCell* back = Cell(mesh, chain.tail->key.id);
                        UnkNavMeshSideSegment segment;
                        InitSegment(&segment);
                        fn_71002afea8(back, &chain.tail->key.kind, &segment);
                        bool found = false;
                        for (u32 i = 0; i < sides->count; ++i) {
                            UnkNavMeshCell* cell = Cell(mesh, SideAt(sides, i)->id);
                            UnkNavMeshSideSegment other;
                            InitSegment(&other);
                            fn_71002afea8(cell, &SideAt(sides, i)->kind, &other);
                            if (Near(segment.end.x, other.start.x) && Near(segment.end.y, other.start.y)) {
                                chain.Append(*SideAt(sides, i));
                                EraseSide(sides, i);
                                found = true;
                                break;
                            }
                        }
                        if (!found)
                            break;
                    }

                    f32 total = 0.0f;
                    for (UnkSideNode_l29e710* node = chain.head; node; node = node->next) {
                        UnkIdKindKey key = node->key;
                        AddSide(link.sides, &key);
                        total += reinterpret_cast<const UnkEdge_l29e710*>(fn_71002afc34(Cell(mesh, key.id), &key.kind))
                                     ->length;
                    }

                    UnkHit_l29e710 hit;
                    f32 half = total * 0.5f;
                    f32 walked = 0.0f;
                    if (!chain.HasSides()) {
                        link.hit = hit;
                        AddLink(ItemAt(mesh, r), &link);
                        continue;
                    }
                    for (UnkSideNode_l29e710* node = chain.head; node; node = node->next) {
                        UnkIdKindKey key = node->key;
                        auto* edge =
                            reinterpret_cast<const UnkEdge_l29e710*>(fn_71002afc34(Cell(mesh, key.id), &key.kind));
                        f32 next = walked + edge->length;
                        if (next >= half) {
                            base::math::CVector2D direction = edge->direction;
                            UnkNavMeshSideSegment side;
                            InitSegment(&side);
                            fn_71002afea8(Cell(mesh, key.id), &key.kind, &side);
                            hit.cell = key.id;
                            f32 rest = half - walked;
                            hit.side = key.kind;
                            hit.point = Sum(Scaled(direction, rest), side.start);
                            break;
                        }
                        walked = next;
                    }
                    link.hit = hit;
                    AddLink(ItemAt(mesh, r), &link);
                }
            }
        }
    }

    // Each cell's item, and the item's cells.
    for (u32 r = 0; r < regions.count; ++r) {
        UnkRegion_l29e710* region = regions.At(r);
        for (u32 c = 0; c < region->cells.count; ++c) {
            UnkItem_l29e710* item = ItemAt(mesh, r);
            u16 id = *fn_71000d1d24(&region->cells, c);
            if (!Contains(item->cells, id))
                item->cells.PushBack(id);
            CellAt(mesh->cells, *fn_71000d1d24(&region->cells, c))->SetItem(ItemAt(mesh, r));
        }
    }

    // Each item's centre: the mean of its cells' corners.
    for (u32 i = 0; i < mesh->items.count; ++i) {
        UnkItem_l29e710* item = ItemAt(mesh, i);
        f32 y = 0.0f;
        f32 x = 0.0f;
        u32 corners = 0;
        for (u32 c = 0; c < item->cells.count; ++c) {
            u16 id = item->cells.data[c];
            for (u8 side = 0; side < Cell(mesh, id)->field_0x10; ++side) {
                UnkNavMeshSideSegment segment;
                InitSegment(&segment);
                fn_71002afea8(Cell(mesh, id), &side, &segment);
                x += segment.start.x;
                y += segment.start.y;
                ++corners;
            }
        }
        item->center.x = x / static_cast<f32>(corners);
        item->center.y = y / static_cast<f32>(corners);
    }
}
