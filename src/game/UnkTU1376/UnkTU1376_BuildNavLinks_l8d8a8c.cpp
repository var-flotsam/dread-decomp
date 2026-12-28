// CDoorLifeComponent's unit (tools/tu_map.py unit 1376; the name is a hint): links the navigation-mesh items on
// either side of the door: notes the door's place and size, gathers the items and their cells' open sides, finds the
// four corner links and joins them, then hands the door's own links to the mesh.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU374.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNode;
struct UnkNavMeshItem;
struct UnkNavMeshItemRecords;
struct UnkWaterPlatformSource_laa55a4;
struct UnkWaterPlatformNavItem_laa55a4;
void fn_710027e02c(UnkNavMesh* navmesh, UnkNode* link);
bool fn_71002b3c60(UnkNavMeshItemRecords* self, const u64* key);

// An operator new: it never returns null.

// A list that takes each value once and frees its array at the end.
template <class T>
struct UnkSet_l8d8a8c : CRntVector<T> {
    explicit UnkSet_l8d8a8c(u32 flags) : CRntVector<T>(flags) {}
    ~UnkSet_l8d8a8c() { this->Free(); }

    T* end() { return this->data + this->count; }
    T* Find(const T& value) {
        u64 i = 0;
        for (; i < this->count; ++i)
            if (this->data[i] == value)
                break;
        return &this->data[i];
    }
};

// A list of cell sides, destroyed and freed at the end.
struct UnkSideList_l8d8a8c : CRntVector<UnkIdKindKey> {
    explicit UnkSideList_l8d8a8c(u32 flags) : CRntVector<UnkIdKindKey>(flags) {}
    ~UnkSideList_l8d8a8c() { Free(); }
};

// A link of an item to another: the other item's key, its cell sides and where it is reached.
struct alignas(8) UnkLink_l8d8a8c {
    u64 key;
    u8 sides[0x28];
    u32 field_0x30;
    f32 x;  // 0x34
    f32 y;  // 0x38

    explicit UnkLink_l8d8a8c(UnkNavMeshItem* item) {
        fn_71002b525c(reinterpret_cast<UnkNavLoadLink*>(this), item);
    }
    UnkLink_l8d8a8c(const UnkLink_l8d8a8c& other) : key(other.key) {
        fn_710027e258(sides, other.sides);
        field_0x30 = other.field_0x30;
        x = other.x;
        y = other.y;
    }
    ~UnkLink_l8d8a8c() { fn_71002b52a4(reinterpret_cast<UnkNavLoadLink*>(this)); }
};
static_assert(sizeof(UnkLink_l8d8a8c) == 0x40, "layout");

// An item of the navigation mesh: the cells it covers and its links.
struct UnkItem_l8d8a8c {
    u8 pad_0x0[0xc8];
    CRntVector<u16> cells;             // 0xc8
    CRntVector<UnkLink_l8d8a8c> links;  // 0xf0
};
static_assert(__builtin_offsetof(UnkItem_l8d8a8c, links) == 0xf0, "layout");

// A cell of the mesh, with the item it belongs to.
struct UnkCell_l8d8a8c {
    u8 pad_0x0[0x68];
    UnkItem_l8d8a8c* item;  // 0x68
};

// A source of the navmesh item: the items it lists.
struct UnkSource_l8d8a8c {
    u8 pad_0x0[0x10];
    UnkItem_l8d8a8c** items;  // 0x10
    u32 count;                // 0x18

    UnkItem_l8d8a8c** begin() { return items; }
    UnkItem_l8d8a8c** end() { return items + count; }
};

struct UnkNavItem_l8d8a8c {
    u8 pad_0x0[0x150];
    u32 source_count;  // 0x150
};

// One of the door's own links between two cells.
struct UnkDoorLink_l8d8a8c {
    u8 pad_0x0[0x8];
    bool field_0x8;
    u16 from_cell;  // 0xa
    u8 pad_0xc[0x26 - 0xc];
    u16 to_cell;  // 0x26
};

struct __attribute__((packed, aligned(4))) UnkDoorLinks_l8d8a8c {
    u32 count;
    u8 storage[8 * sizeof(UnkDoorLink_l8d8a8c*)];  // capacity not known

    UnkDoorLink_l8d8a8c** begin() { return reinterpret_cast<UnkDoorLink_l8d8a8c**>(storage); }
    UnkDoorLink_l8d8a8c** end() { return begin() + count; }
};

struct UnkBox_l8d8a8c {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

// A collider with its bounding box, brought up to date (vf_0x98) when it is stale.
struct UnkCollider_l8d8a8c {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkBox_l8d8a8c box;  // 0x40
    u8 pad_0x50[0x10];
    bool stale;  // 0x60

    const UnkBox_l8d8a8c& Bounds() {
        if (stale)
            reinterpret_cast<void (*)(UnkCollider_l8d8a8c*)>(vtable[0x98 / 8])(this);
        return box;
    }
};

struct UnkActor_l8d8a8c {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38, the place in the last column
    u8 pad_0x68[0x2a0 - 0x68];
    UnkCollisionContainer* colliders;  // 0x2a0

    CVector3D Position() const { return {transform[0][3], transform[1][3], transform[2][3]}; }
};

struct UnkDoorLife_l8d8a8c {
    u8 pad_0x0[0x30];
    UnkActor_l8d8a8c* owner;  // 0x30
    u8 pad_0x38[0x240 - 0x38];
    u32 field_0x240;
    u8 pad_0x244[0x644 - 0x244];
    u32 opens_right;  // 0x644
    u32 opens_left;   // 0x648
    u8 pad_0x64c[0x698 - 0x64c];
    CVector3D position;  // 0x698
    f32 width;           // 0x6a4
    f32 height;          // 0x6a8
    u8 pad_0x6ac[0x728 - 0x6ac];
    UnkSet_l8d8a8c<UnkItem_l8d8a8c*> items;  // 0x728
    UnkDoorLinks_l8d8a8c links;             // 0x750
};
static_assert(__builtin_offsetof(UnkDoorLife_l8d8a8c, items) == 0x728, "layout");
static_assert(__builtin_offsetof(UnkDoorLife_l8d8a8c, links) == 0x750, "layout");

// What joins two corner links: the door, the mesh and the lists it shares with the caller.
struct UnkLinker_l8d8a8c {
    UnkDoorLife_l8d8a8c* door;
    UnkNavMesh* navmesh;
    UnkSet_l8d8a8c<u16>* cells;
    UnkSideList_l8d8a8c* open_sides;
    UnkSideList_l8d8a8c* from_sides;
    UnkSideList_l8d8a8c* to_sides;
};

// Joins `from` to `to`, each a top or a bottom corner, under `name`.
void fn_71008d9648(UnkLinker_l8d8a8c* linker, const UnkLink_l8d8a8c* from, bool from_top, const UnkLink_l8d8a8c* to,
                   bool to_top, const char* name);

static inline UnkNavMeshManager* NavMeshManager_l8d8a8c() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline CVector3D Add_l8d8a8c(const CVector3D& a, const CVector3D& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

// A point's place in the plane.
struct UnkPlanePoint_l8d8a8c : CVector2D {
    explicit UnkPlanePoint_l8d8a8c(const CVector3D& v) { fn_710007b430(this, &v); }

    f32 Left(f32 distance) const { return x - distance; }
    f32 Right(f32 distance) const { return x + distance; }
};

// Whether `x` is within a unit of `side`.
static inline bool IsAt_l8d8a8c(f32 x, f32 side) {
    f32 low = x - 1.0f;
    f32 high = x + 1.0f;
    return low <= side && high >= side;
}

bool fn_71008d8a8c(UnkDoorLife_l8d8a8c* self, UnkNavItem_l8d8a8c* nav) {
    self->position = Add_l8d8a8c(self->owner->Position(), {0.0f, 150.0f, 0.0f});
    if (self->owner->colliders) {
        if (auto* collider = reinterpret_cast<UnkCollider_l8d8a8c*>(
                fn_71008640a4(self->owner->colliders, &g_unk_7172731720))) {
            const UnkBox_l8d8a8c& box = collider->Bounds();
            self->width = box.max_x - box.min_x;
            self->height = box.max_y - box.min_y;
        }
    }

    self->items.count = 0;
    for (u32 i = 0; i < nav->source_count; ++i) {
        auto* source = reinterpret_cast<UnkSource_l8d8a8c*>(
            fn_71009c0bbc(reinterpret_cast<UnkWaterPlatformNavItem_laa55a4*>(nav), i));
        if (!source)
            continue;
        for (UnkItem_l8d8a8c* item : *source)
            if (self->items.Find(item) == self->items.end())
                self->items.PushBack(item);
    }

    u32 enabled = self->field_0x240;
    UnkNavMeshManager* manager = NavMeshManager_l8d8a8c();
    if (self->items.count == 0)
        return false;
    UnkNavMesh* navmesh = manager->navmesh;
    if (enabled == 0 || !navmesh)
        return false;

    const CVector3D& position = self->position;
    UnkSet_l8d8a8c<u16> cells(0xf);
    UnkSideList_l8d8a8c open_sides(0xf);
    UnkSideList_l8d8a8c from_sides(0xf);
    UnkSideList_l8d8a8c to_sides(0xf);
    const struct {
        f32 left;
        f32 right;
    } edges = {UnkPlanePoint_l8d8a8c(position).Left(self->width * 0.5f),
               UnkPlanePoint_l8d8a8c(position).Right(self->width * 0.5f)};
    const f32 left = edges.left;
    const f32 right = edges.right;
    const UnkLink_l8d8a8c* top_right = nullptr;
    const UnkLink_l8d8a8c* bottom_right = nullptr;
    const UnkLink_l8d8a8c* top_left = nullptr;
    const UnkLink_l8d8a8c* bottom_left = nullptr;
    for (UnkItem_l8d8a8c* item : self->items) {
        for (u16 cell : item->cells) {
            if (cells.Find(cell) == cells.end())
                cells.PushBack(cell);
            if (cell == 0xffff)
                continue;
            UnkNavMeshCell* polygon = fn_710027a33c(navmesh, cell);
            for (u8 side = 0; side < polygon->field_0x10; ++side) {
                const UnkNavMeshEdge* edge = fn_71002afbe4(polygon, &side);
                if (edge->field_0x2 == 0xffff && edge->pad_0x4[0] == 0xff)
                    open_sides.EmplaceBack(UnkIdKindKey(cell, side));
            }
        }
        for (const UnkLink_l8d8a8c& link : item->links) {
            if (IsAt_l8d8a8c(link.x, right)) {
                if (!top_right || link.y > top_right->y)
                    top_right = &link;
                if (!bottom_right || link.y < bottom_right->y)
                    bottom_right = &link;
            } else if (IsAt_l8d8a8c(link.x, left)) {
                if (!top_left || link.y > top_left->y)
                    top_left = &link;
                if (!bottom_left || link.y < bottom_left->y)
                    bottom_left = &link;
            }
        }
    }

    if (bottom_left && top_left && bottom_right && top_right) {
        UnkLinker_l8d8a8c linker = {self, navmesh, &cells, &open_sides, &from_sides, &to_sides};
        if (self->opens_left) {
            fn_71008d9648(&linker, top_right, true, top_left, true, "TOPR_TOPL");
            fn_71008d9648(&linker, top_right, true, bottom_left, false, "TOPR_BOTTOML");
            fn_71008d9648(&linker, bottom_right, false, bottom_left, false, "BOTTOMR_BOTTOML");
            fn_71008d9648(&linker, bottom_right, false, top_left, true, "BOTTOMR_TOPL");
        }
        if (self->opens_right) {
            fn_71008d9648(&linker, top_left, true, top_right, true, "TOPL_TOPR");
            fn_71008d9648(&linker, top_left, true, bottom_right, false, "TOPL_BOTTOMR");
            fn_71008d9648(&linker, bottom_left, false, bottom_right, false, "BOTTOML_BOTTOMR");
            fn_71008d9648(&linker, bottom_left, false, top_right, true, "BOTTOML_TOPR");
        }
        for (UnkDoorLink_l8d8a8c* link : self->links) {
            link->field_0x8 = false;
            fn_710027e02c(navmesh, reinterpret_cast<UnkNode*>(link));
            auto* from = reinterpret_cast<UnkCell_l8d8a8c*>(fn_710027a33c(navmesh, link->from_cell));
            auto* to = reinterpret_cast<UnkCell_l8d8a8c*>(fn_710027a33c(navmesh, link->to_cell));
            UnkLink_l8d8a8c reached(reinterpret_cast<UnkNavMeshItem*>(to->item));
            if (!fn_71002b3c60(reinterpret_cast<UnkNavMeshItemRecords*>(from->item), &reached.key))
                from->item->links.PushBackCopy(reached);
        }
    }
    return false;
}
