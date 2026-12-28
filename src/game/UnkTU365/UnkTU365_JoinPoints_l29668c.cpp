// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): splits `part` into regions and outlines each
// of them again until no two points are left to join, then runs the "MergeHorizontalVertical" pass over every
// region and lists the polygons it makes in `out`. The free size the default allocator is asked for between
// the steps goes unused.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTileOutlineList.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkListA_l291390;
struct UnkNavRegions_ovb0229;
struct UnkPolygonArray_l295550;
struct UnkPolygon_l295550;

// The grid the outline points are snapped to.
extern const f32 g_unk_7101648c88;

u32 fn_7100291390(UnkNavGenerator_ovb0229* self, u8* region, u8* out);

// base::global::CRntVector's layout with plain members, so that the copy below can build it.
struct UnkNavVertices_l29668c {
    UnkTilePoint* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};

// A polygon of unit 108: its vertices, then a cached length, flags, bounds and winding state.
struct UnkNavPolygon_l29668c {
    UnkNavVertices_l29668c vertices;
    f32 field_0x28;
    bool closed;           // 0x2c
    bool dirty;            // 0x2d
    CVector2D bounds_min;  // 0x30
    CVector2D bounds_max;  // 0x38
    u32 state;             // 0x40

    UnkNavPolygon_l29668c() {
        vertices.data = nullptr;
        vertices.count = 0;
        vertices.capacity = 0;
        vertices.step = 10;
        vertices.field_0x14 = true;
        vertices.flags = 7;
        vertices.allocator = GetDefaultAllocator();
        field_0x28 = 0.0f;
        closed = false;
        dirty = true;
        ResetBounds();
        state = 0;
    }
    // Copies the vertices (out of line) and the state; the bounds are left to be found again.
    UnkNavPolygon_l29668c(const UnkNavPolygon_l29668c& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(&vertices), reinterpret_cast<const UnkPart0*>(&other.vertices));
        field_0x28 = other.field_0x28;
        closed = other.closed;
        dirty = true;
        ResetBounds();
        state = other.state;
    }
    ~UnkNavPolygon_l29668c() {
        if (vertices.data) {
            vertices.count = 0;
            vertices.allocator->Free(vertices.data);
            vertices.capacity = 0;
        }
    }

    void ResetBounds() {
        bounds_min.x = 3.40282347e+38f;
        bounds_min.y = 3.40282347e+38f;
        bounds_max.x = -3.40282347e+38f;
        bounds_max.y = -3.40282347e+38f;
    }

    const UnkPolygon2D* Polygon() const { return reinterpret_cast<const UnkPolygon2D*>(this); }
};
static_assert(sizeof(UnkNavPolygon_l29668c) == 0x48, "layout");

// base::global::CRntVector's layout over the polygons, its reserve out of line.
struct UnkNavPolygonArray_l29668c {
    UnkNavPolygon_l29668c* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    // Grows the array to at least n elements.
    void Reserve(u32 n) asm("fn_710011f1ec");

    void PushBack(const UnkNavPolygon_l29668c& value) {
        u32 n = count;
        u32 cap = capacity;
        u32 new_capacity = cap;
        if (cap <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        // A capacity that cannot grow hangs, as in the original.
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) UnkNavPolygon_l29668c(value);
        ++count;
    }

    void Clear() {
        for (u32 i = 0; i < count; ++i)
            data[i].~UnkNavPolygon_l29668c();
        count = 0;
    }

    const UnkNavPolygon_l29668c* begin() const { return data; }
    const UnkNavPolygon_l29668c* end() const { return data + count; }
};

// A set of outlines (UnkTileOutlineList), built and destroyed out of line.
struct UnkOutlineSet_l29668c {
    UnkNavPolygonArray_l29668c polygons;
    u8 pad_0x28[0x10];
    bool changed;  // 0x38

    void Add(const UnkNavPolygon_l29668c& polygon) {
        polygons.PushBack(polygon);
        changed = true;
    }
    void Clear() {
        polygons.Clear();
        changed = true;
    }
};
static_assert(sizeof(UnkOutlineSet_l29668c) == 0x40, "layout");

// An outline set as a member of a region.
struct UnkRegionOutlines_l29668c {
    UnkTileOutlineList list;

    ~UnkRegionOutlines_l29668c() { fn_7100123fb0(&list); }

    UnkOutlineSet_l29668c& Set() { return reinterpret_cast<UnkOutlineSet_l29668c&>(list); }
};

struct UnkCornerNode_l29668c {
    u8 pad_0x0[0x18];
    UnkCornerNode_l29668c* next;  // 0x18
};

struct UnkPolygonNode_l29668c {
    UnkPolygon2D* value;
    UnkPolygonNode_l29668c* next;  // 0x8
};

// The lists of a region: each destructor stores its list's vtable and frees the nodes. The list of corners
// has its flags before its allocator.
struct UnkCornerList_l29668c {
    void* vtable;
    u32 count;
    UnkCornerNode_l29668c* head;  // 0x10
    UnkCornerNode_l29668c* tail;
    u32 flags;                      // 0x20
    base::IAllocator* allocator;  // 0x28

    ~UnkCornerList_l29668c() {
        vtable = g_unk_7101a20f48 + 0x10;
        for (UnkCornerNode_l29668c* node = head; node;) {
            UnkCornerNode_l29668c* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};
struct UnkDiagonalList_l29668c : base::UnkVtableList<UnkNode30_l291390> {
    ~UnkDiagonalList_l29668c() {
        vtable = g_unk_7101a20f68 + 0x10;
        Clear();
    }
};
struct UnkRegionPolygons_l29668c : base::UnkVtableList<UnkPolygonNode_l29668c> {
    ~UnkRegionPolygons_l29668c() {
        vtable = g_unk_7101a20f88 + 0x10;
        Clear();
    }
};

// A region of the scenario: its outlines and what the passes make of them.
struct UnkRegion_l29668c {
    UnkRegionOutlines_l29668c outline;
    UnkCollisionObject* collider;        // 0x40
    UnkCornerList_l29668c corners;       // 0x48
    UnkDiagonalList_l29668c diagonals;   // 0x78
    UnkRegionOutlines_l29668c holes;     // 0xa8
    UnkRegionPolygons_l29668c polygons;  // 0xe8
    UnkRegionOutlines_l29668c merged;    // 0x118
};
static_assert(sizeof(UnkRegion_l29668c) == 0x158, "layout");

struct UnkRegions_l29668c : base::global::CRntVector<UnkRegion_l29668c> {
    UnkRegions_l29668c() : base::global::CRntVector<UnkRegion_l29668c>(0xf) {}
    ~UnkRegions_l29668c() {
        if (data) {
            Clear();
            allocator->Free(data);
            capacity = 0;
        }
    }
};

static inline UnkRegion_l29668c& RegionAt_l29668c(UnkRegions_l29668c& regions, u32 index) {
    return *reinterpret_cast<UnkRegion_l29668c*>(
        fn_71002970ec(reinterpret_cast<UnkNavRegions_ovb0229*>(&regions), index));
}

// A line between two outlines, as the passes list it: the outline at each end.
struct UnkLineNode_l29668c {
    void* from_outline;  // 0x0
    u8 pad_0x8[0x10];
    void* to_outline;  // 0x18
    u8 pad_0x20[0x10];
    UnkLineNode_l29668c* next;  // 0x30
};

struct UnkLineList_l29668c : base::UnkVtableList<UnkLineNode_l29668c> {
    UnkLineList_l29668c() {
        vtable = g_unk_7101a20ff0 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkLineList_l29668c() {
        vtable = g_unk_7101a20ff0 + 0x10;
        Clear();
    }
};

static inline UnkManager_7100863a8c* Manager_l29668c() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

// `v` rounded to the nearest multiple of the grid.
static inline f32 Snap_l29668c(f32 v) {
    const f32 grid = g_unk_7101648c88;
    f32 a = __builtin_fabsf(v);
    f32 down = grid * (f32)(s32)(a / grid);
    f32 r = a - down > grid * 0.5f ? grid + down : down;
    return r * (f32)((v > 0.0f) - (v < 0.0f));
}

static inline CVector2D SnapPoint_l29668c(const CVector2D& p) {
    return CVector2D{Snap_l29668c(p.x), Snap_l29668c(p.y)};
}

static inline bool Within_l29668c(f32 a, f32 b) {
    return a - 1.0f <= b && a + 1.0f >= b;
}

static inline bool Near_l29668c(const CVector2D& a, const CVector2D& b) {
    return Within_l29668c(a.x, b.x) && Within_l29668c(a.y, b.y);
}

// The free size of the default allocator, which no caller here reads.
static inline void Checkpoint_l29668c() {
    GetDefaultAllocator()->GetFreeSize();
}

u32 fn_710029668c(UnkNavGenerator_ovb0229* self, UnkPart_l291390* part, UnkPart_l291390* out) {
    UnkRegions_l29668c regions;
    fn_7100295d28(UnkNoArg(), part, reinterpret_cast<UnkNavRegions_ovb0229*>(&regions));
    Checkpoint_l29668c();
    base::global::CRntVector<CVector2D> points(0xf);
    u32 joined;
    do {
        UnkLineList_l29668c lines;
        for (u32 i = 0; i < regions.count; ++i) {
            UnkCollisionObject* collider;
            fn_71002916e8(self, reinterpret_cast<u8*>(&RegionAt_l29668c(regions, i)), reinterpret_cast<u8*>(&collider),
                          CStrId("TempCollider", true), -1.0f);
            UnkCollisionObject* object = collider;
            fn_710028b724(self, object, reinterpret_cast<UnkListA_l291390*>(&lines), &points, 30000.0f);
            fn_7100d46c60(Manager_l29668c(), object);
        }
        for (UnkLineNode_l29668c* line = lines.head; line; line = line->next) {
            line->from_outline = nullptr;
            line->to_outline = nullptr;
        }

        joined = 0;
        points.Clear();
        for (u32 i = 0; i < regions.count; ++i) {
            UnkPart_l291390 outlined;
            UnkCollisionObject* collider;
            fn_71002916e8(self, reinterpret_cast<u8*>(&RegionAt_l29668c(regions, i)), reinterpret_cast<u8*>(&collider),
                          CStrId("TempCollider", true), -1.0f);
            RegionAt_l29668c(regions, i).outline.Set().Clear();
            UnkCollisionObject* object = collider;
            joined += fn_710028f954(UnkNoArg(), object,
                                    reinterpret_cast<base::UnkVtableList<UnkNode30_l291390>*>(&lines), &outlined,
                                    &points);
            fn_7100d46c60(Manager_l29668c(), object);
            RegionAt_l29668c(regions, i).outline.Set().Clear();

            // Each outline again, on the grid and without the points that fall together.
            for (const UnkNavPolygon_l29668c& polygon : reinterpret_cast<UnkOutlineSet_l29668c*>(&outlined)->polygons) {
                UnkNavPolygon_l29668c outline;
                CVector2D last = {0.0f, 0.0f};
                for (u32 j = 0; j < polygon_edges::EdgeCount(polygon.Polygon()); ++j) {
                    UnkSegment2D edge = polygon_edges::EdgeAt(polygon.Polygon(), j);
                    CVector2D end = SnapPoint_l29668c(edge.end);
                    if (j == 0 || !Near_l29668c(end, last)) {
                        UnkTilePoint point = {end.x, end.y, 0.0f};
                        fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
                        last = end;
                    } else {
                        --joined;
                    }
                }
                fn_7100119f98(reinterpret_cast<UnkTileOutline*>(&outline), true);
                RegionAt_l29668c(regions, i).outline.Set().Add(outline);
            }
        }
        for (CVector2D& point : points)
            point = SnapPoint_l29668c(point);
    } while (joined != 0);
    Checkpoint_l29668c();

    for (u32 i = 0; i < regions.count; ++i)
        fn_7100291390(self, reinterpret_cast<u8*>(&RegionAt_l29668c(regions, i)),
                      reinterpret_cast<u8*>(&RegionAt_l29668c(regions, i).merged));
    for (u32 i = 0; i < regions.count; ++i) {
        for (u32 j = 0; j < RegionAt_l29668c(regions, i).merged.Set().polygons.count; ++j)
            reinterpret_cast<UnkOutlineSet_l29668c*>(out)->Add(*reinterpret_cast<UnkNavPolygon_l29668c*>(fn_7100295550(
                reinterpret_cast<UnkPolygonArray_l295550*>(&RegionAt_l29668c(regions, i).merged.Set().polygons), j)));
    }
    points.Free();
    return 0;
}
