// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): splits a set of outlines into regions: the
// outermost outline and those that lie directly inside it move into a new region, until none is left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTileOutlineList.h"
#include "types.h"

using base::math::CVector2D;

struct UnkBigSlot_b0228;
struct UnkEntryVector108_b67a1;
struct UnkNavRegions_ovb0229;
struct UnkShape_ovb0229;

void ErasePolygonArrayElementAt(UnkEntryVector108_b67a1* v, u32 index);
void fn_71002a9558(base::global::CRntVector<UnkBigSlot_b0228>* self, u32 capacity);
void fn_71002a9710(UnkShape_ovb0229* self, UnkShape_ovb0229* other);

// base::global::CRntVector's layout with plain members, so that the copy below can build it.
struct UnkNavVertices_l295d28 {
    UnkTilePoint* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};

// A polygon of unit 108: its vertices, then a cached length, flags, bounds and winding state.
struct UnkNavPolygon_l295d28 {
    UnkNavVertices_l295d28 vertices;
    f32 field_0x28;
    bool closed;           // 0x2c
    bool dirty;            // 0x2d
    CVector2D bounds_min;  // 0x30
    CVector2D bounds_max;  // 0x38
    u32 state;             // 0x40

    UnkNavPolygon_l295d28() {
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
    UnkNavPolygon_l295d28(const UnkNavPolygon_l295d28& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(&vertices), reinterpret_cast<const UnkPart0*>(&other.vertices));
        field_0x28 = other.field_0x28;
        closed = other.closed;
        dirty = true;
        ResetBounds();
        state = other.state;
    }
    ~UnkNavPolygon_l295d28() {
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
static_assert(sizeof(UnkNavPolygon_l295d28) == 0x48, "layout");

// A polygon as an array holds it: a class of its own over the polygon, which the selection of the outermost one
// shows.
struct UnkNavPolygonItem_l295d28 : UnkNavPolygon_l295d28 {
    UnkNavPolygonItem_l295d28() {}
    explicit UnkNavPolygonItem_l295d28(const UnkNavPolygon_l295d28& other) : UnkNavPolygon_l295d28(other) {}
};
static_assert(sizeof(UnkNavPolygonItem_l295d28) == 0x48, "layout");

// base::global::CRntVector's layout over the polygons, its reserve out of line.
struct UnkNavPolygonArray_l295d28 {
    UnkNavPolygonItem_l295d28* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    // Grows the array to at least n elements.
    void Reserve(u32 n) asm("fn_710011f1ec");

    // The polygon at `index`, growing a growable array to cover it first.
    inline UnkNavPolygonItem_l295d28& At(u32 index) {
        if (field_0x14 && count <= index) {
            u32 new_capacity = capacity;
            if (new_capacity <= index && step != 0)
                new_capacity = (index / step + 1) * step;
            Reserve(new_capacity);
            u32 n = index + 1;
            Reserve(n);
            for (u32 i = count; i < n; ++i)
                new (&data[i]) UnkNavPolygonItem_l295d28();
            count = n;
        }
        return data[index];
    }
    void PushBack(const UnkNavPolygon_l295d28& value) {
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
        new (&data[count]) UnkNavPolygonItem_l295d28(value);
        ++count;
    }
    // Erases the polygon at `it`; returns the one that takes its place.
    UnkNavPolygonItem_l295d28* Erase(const UnkNavPolygon_l295d28* it) {
        u32 index = it - static_cast<const UnkNavPolygon_l295d28*>(data);
        ErasePolygonArrayElementAt(reinterpret_cast<UnkEntryVector108_b67a1*>(this), index);
        return &data[index];
    }

    UnkNavPolygonItem_l295d28* begin() { return data; }
    UnkNavPolygonItem_l295d28* end() { return data + count; }
};

// A set of outlines (UnkTileOutlineList), built and destroyed out of line.
struct UnkOutlineSet_l295d28 {
    UnkNavPolygonArray_l295d28 polygons;
    u8 pad_0x28[0x10];
    bool changed;  // 0x38

    void Add(const UnkNavPolygon_l295d28& polygon) {
        polygons.PushBack(polygon);
        changed = true;
    }
};
static_assert(sizeof(UnkOutlineSet_l295d28) == 0x40, "layout");

// An outline set as a member of a region.
struct UnkRegionOutlines_l295d28 {
    UnkTileOutlineList list;

    UnkRegionOutlines_l295d28() { fn_7100123eb4(&list); }
    ~UnkRegionOutlines_l295d28() { fn_7100123fb0(&list); }

    UnkOutlineSet_l295d28& Set() { return reinterpret_cast<UnkOutlineSet_l295d28&>(list); }
};

struct UnkCornerNode_l295d28 {
    u8 pad_0x0[0x18];
    UnkCornerNode_l295d28* next;  // 0x18
};

struct UnkPolygonNode_l295d28 {
    UnkPolygon2D* value;
    UnkPolygonNode_l295d28* next;  // 0x8
};

// The lists of a region: each destructor stores its list's vtable and frees the nodes. The list of corners
// has its flags before its allocator.
struct UnkCornerList_l295d28 {
    void* vtable;
    u32 count;
    UnkCornerNode_l295d28* head;  // 0x10
    UnkCornerNode_l295d28* tail;
    u32 flags;                      // 0x20
    base::IAllocator* allocator;  // 0x28

    UnkCornerList_l295d28() {
        vtable = g_unk_7101a20f48 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        flags = 0x10;
        allocator = GetDefaultAllocator();
    }
    ~UnkCornerList_l295d28() {
        vtable = g_unk_7101a20f48 + 0x10;
        for (UnkCornerNode_l295d28* node = head; node;) {
            UnkCornerNode_l295d28* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};
struct UnkDiagonalList_l295d28 : base::UnkVtableList<UnkNode30_l291390> {
    UnkDiagonalList_l295d28() {
        vtable = g_unk_7101a20f68 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkDiagonalList_l295d28() {
        vtable = g_unk_7101a20f68 + 0x10;
        Clear();
    }
};
struct UnkRegionPolygons_l295d28 : base::UnkVtableList<UnkPolygonNode_l295d28> {
    UnkRegionPolygons_l295d28() {
        vtable = g_unk_7101a20f88 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkRegionPolygons_l295d28() {
        vtable = g_unk_7101a20f88 + 0x10;
        Clear();
    }
};

// A region of the scenario: its outlines and what the passes make of them.
struct UnkRegion_l295d28 {
    UnkRegionOutlines_l295d28 outline;
    UnkCollisionObject* collider;        // 0x40
    UnkCornerList_l295d28 corners;       // 0x48
    UnkDiagonalList_l295d28 diagonals;   // 0x78
    UnkRegionOutlines_l295d28 holes;     // 0xa8
    UnkRegionPolygons_l295d28 polygons;  // 0xe8
    UnkRegionOutlines_l295d28 merged;    // 0x118

    UnkRegion_l295d28() : collider(nullptr) {}
};
static_assert(sizeof(UnkRegion_l295d28) == 0x158, "layout");

// The regions, as base::global::CRntVector holds them.
struct UnkRegions_l295d28 {
    UnkRegion_l295d28* data;
    u32 count;
    u32 capacity;
    u32 step;

    void PushBack(UnkRegion_l295d28&& region) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        // A capacity that cannot grow hangs, as in the original.
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        fn_71002a9558(reinterpret_cast<base::global::CRntVector<UnkBigSlot_b0228>*>(this), new_capacity);
        fn_71002a9710(reinterpret_cast<UnkShape_ovb0229*>(&data[count]), reinterpret_cast<UnkShape_ovb0229*>(&region));
        ++count;
    }
    // The last region; the end when there is none.
    UnkRegion_l295d28* Last() {
        return count != 0 ? data + count - 1 : data + count;
    }
};

// Whether `a` lies within 1 of `b`.
static inline bool IsClose_l295d28(f32 a, f32 b) {
    return a - 1.0f <= b && a + 1.0f >= b;
}

inline bool IsClose_l295d28(const CVector2D& a, const CVector2D& b) {
    return IsClose_l295d28(a.x, b.x) && IsClose_l295d28(a.y, b.y);
}

static inline bool IsInside_l295d28(UnkNavPolygon_l295d28& polygon, void* point, bool a) {
    return fn_7100116de0(reinterpret_cast<UnkEntry*>(&polygon), point, false, a, 1.0f);
}

static inline void* PointAt_l295d28(UnkNavPolygon_l295d28& polygon, u32 index) {
    return fn_7100118950(reinterpret_cast<UnkPointSet_b61*>(&polygon), index);
}

// Whether every vertex of `inner` is inside `outer`.
static inline bool Contains_l295d28(UnkNavPolygon_l295d28& outer, UnkNavPolygon_l295d28& inner) {
    for (u32 i = 0; i < inner.vertices.count; ++i)
        if (!IsInside_l295d28(outer, PointAt_l295d28(inner, i), true))
            return false;
    return true;
}

// Whether a polygon and the first outline of `outlines` each have their vertices inside the other.
static inline bool Overlaps_l295d28(UnkNavPolygonArray_l295d28* outlines, UnkNavPolygon_l295d28& polygon) {
    for (u32 i = 0; i < polygon.vertices.count; ++i)
        if (!IsInside_l295d28(outlines->At(0), &polygon.vertices.data[i], true))
            return false;
    for (u32 i = 0; i < outlines->At(0).vertices.count; ++i)
        if (!IsInside_l295d28(polygon, PointAt_l295d28(outlines->At(0), i), false))
            return false;
    return true;
}

void fn_7100295d28(UnkNoArg, UnkPart_l291390* part, UnkNavRegions_ovb0229* out) {
    UnkNavPolygonArray_l295d28& outlines = reinterpret_cast<UnkOutlineSet_l295d28*>(part)->polygons;
    auto* regions = reinterpret_cast<UnkRegions_l295d28*>(out);
    for (UnkNavPolygon_l295d28* outermost = &outlines.data[0]; outermost != outlines.end();
         outermost = &outlines.data[0]) {
        UnkNavPolygonItem_l295d28* it = static_cast<UnkNavPolygonItem_l295d28*>(outermost) + 1;
        while (it != outlines.end()) {
            UnkNavPolygon_l295d28* polygon = it;
            if (Contains_l295d28(*polygon, *outermost))
                outermost = polygon;
            ++it;
        }

        regions->PushBack(UnkRegion_l295d28());
        UnkOutlineSet_l295d28& region = regions->Last()->outline.Set();
        region.Add(*outermost);
        outlines.Erase(outermost);
        // The outlines inside it that have no edge of it turned round.
        for (UnkNavPolygonItem_l295d28* it = outlines.begin(); outlines.end() != it;) {
            if (Overlaps_l295d28(&region.polygons, *it)) {
                bool apart = true;
                for (u32 i = 0; i < polygon_edges::EdgeCount(it->Polygon()); ++i) {
                    UnkSegment2D edge = polygon_edges::EdgeAt(it->Polygon(), i);
                    for (u32 j = 0; j < polygon_edges::EdgeCount(region.polygons.At(0).Polygon()); ++j) {
                        UnkSegment2D other = polygon_edges::EdgeAt(region.polygons.At(0).Polygon(), j);
                        if (IsClose_l295d28(edge.start, other.end) && IsClose_l295d28(edge.end, other.start)) {
                            apart = false;
                            break;
                        }
                    }
                }
                if (apart) {
                    region.Add(*it);
                    it = outlines.Erase(it);
                    continue;
                }
            }
            ++it;
        }
    }
}
