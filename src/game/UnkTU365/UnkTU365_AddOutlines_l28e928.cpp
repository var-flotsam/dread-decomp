// Unit 365 (navmesh::CNavMeshGenerator): adds to a set the polygons that no portal touches as they are, and
// for each portal the outline traced from it either way, unless the set has an edge there already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/CPolygonCollection2D.h"
#include "game/UnkTU108.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNavGenerator_ovb0229;
struct UnkPolygonArray_l124f84;

// The vertex array of a polygon, in base::global::CRntVector's layout.
struct UnkVertices_l28e928 {
    CVector3D* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkVertices_l28e928(u32 flags)
        : data(nullptr), count(0), capacity(0), step(10), field_0x14(true), flags(flags),
          allocator(GetDefaultAllocator()) {}
    UnkVertices_l28e928(const UnkVertices_l28e928& other) {
        fn_710011d8b4(reinterpret_cast<UnkPart0*>(this), reinterpret_cast<const UnkPart0*>(&other));
    }
    void Free() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

// A polygon: its vertex array, then the cached length, flags, bounds and winding state.
struct UnkPolygon_l28e928 {
    UnkVertices_l28e928 vertices;
    f32 field_0x28;
    bool closed;  // 0x2c
    bool dirty;   // 0x2d
    u8 pad_0x2e[2];
    CVector2D bounds_min;  // 0x30
    CVector2D bounds_max;  // 0x38
    u32 state;             // 0x40
    u32 pad_0x44;

    UnkPolygon_l28e928()
        : vertices(7), field_0x28(0.0f), closed(false), dirty(true), bounds_min{3.4028235e38f, 3.4028235e38f},
          bounds_max{-3.4028235e38f, -3.4028235e38f}, state(0) {}
    UnkPolygon_l28e928(const UnkPolygon_l28e928& other)
        : vertices(other.vertices), field_0x28(other.field_0x28), closed(other.closed), dirty(true),
          bounds_min{3.4028235e38f, 3.4028235e38f}, bounds_max{-3.4028235e38f, -3.4028235e38f}, state(other.state) {}
    ~UnkPolygon_l28e928() { vertices.Free(); }

    void AddVertex(const CVector3D& point) {
        fn_7100118b94(this, reinterpret_cast<UnkVec3_71003e6530*>(const_cast<CVector3D*>(&point)));
    }
    const CVector2D& Position(u32 i) const { return reinterpret_cast<const CVector2D&>(vertices.data[i]); }
    // Marks the polygon as closed.
    void SetClosed() { fn_7100119f98(reinterpret_cast<UnkTileOutline*>(this), true); }

    // The number of edges: one per vertex when closed, one fewer otherwise.
    u32 EdgeCount() const { return vertices.count - (!closed && vertices.count != 0 ? 1 : 0); }
    // The edge from vertex i to the next one (the first after the last).
    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(Position(i), vertices.count - 1 == i ? Position(0) : Position(i + 1));
    }
};
static_assert(sizeof(UnkPolygon_l28e928) == 0x48, "UnkPolygon_l28e928 layout");

// A set of polygons: an array in base::global::CRntVector's layout, then a changed flag.
struct UnkPolygonSet_l28e928 {
    UnkPolygon_l28e928* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
    u8 pad_0x28[0x10];
    bool changed;  // 0x38

    // Out of line: grows the array to at least n elements.
    void Reserve(u32 n) asm("fn_710011f1ec");

    bool HasEdge(const UnkSegment2D& segment) const {
        return fn_7100124f84(reinterpret_cast<const UnkPolygonArray_l124f84*>(this), &segment, false, 0.001f);
    }

    // Appends a copy of the polygon, growing the array to the next multiple of its step.
    void Add(const UnkPolygon_l28e928& polygon) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if (static_cast<s32>(n) >= static_cast<s32>(new_capacity))
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) UnkPolygon_l28e928(polygon);
        ++count;
        changed = true;
    }
};

inline const UnkVec2Result& EndOf_l28e928(const UnkSegment2D& segment) {
    return reinterpret_cast<const UnkVec2Result&>(segment.end);
}

inline const CVector2D& XY_l28e928(const UnkVec2Result& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

// A portal between two polygons. Each side is an edge of a polygon, or a free point when there is no polygon.
struct UnkPortal_l28e928 {
    UnkPolygon_l28e928* polygon_a;
    u32 edge_a;
    UnkPolygon_l28e928* polygon_b;
    u32 edge_b;
    UnkVec2Result point_a;
    UnkVec2Result point_b;
    UnkPortal_l28e928* next;  // 0x30

    UnkVec2Result PointA() const { return polygon_a ? EndOf_l28e928(polygon_a->Edge(edge_a)) : point_a; }
    UnkVec2Result PointB() const { return polygon_b ? EndOf_l28e928(polygon_b->Edge(edge_b)) : point_b; }
};
static_assert(__builtin_offsetof(UnkPortal_l28e928, next) == 0x30, "UnkPortal_l28e928 layout");

struct UnkPortalList_l28e928 {
    u8 pad_0x0[0x8];
    u32 count;                // 0x8
    UnkPortal_l28e928* head;  // 0x10

    // Whether one of the portals has the polygon on either side.
    bool Touches(const UnkPolygon_l28e928* polygon) const {
        bool found = false;
        for (UnkPortal_l28e928* portal = head; portal; portal = portal->next) {
            if (portal->polygon_a == polygon || portal->polygon_b == polygon)
                found = true;
        }
        return found;
    }
};

// Traces an outline from the portal on, or the other way.
u32 fn_71002a3fb0(UnkNavGenerator_ovb0229* self, UnkPortalList_l28e928* portals, UnkPolygon_l28e928* outline,
                  UnkPortal_l28e928* portal, bool reverse, bool);

u32 fn_710028e928(UnkNavGenerator_ovb0229* self, u8* region, u8* part_a, u8* part_b) {
    UnkPolygonSet_l28e928* polygons = reinterpret_cast<UnkPolygonSet_l28e928*>(region);
    UnkPortalList_l28e928* portals = reinterpret_cast<UnkPortalList_l28e928*>(part_a);
    UnkPolygonSet_l28e928* out = reinterpret_cast<UnkPolygonSet_l28e928*>(part_b);
    if (portals->count == 0) {
        for (UnkPolygon_l28e928 *polygon = polygons->data, *end = polygon + polygons->count; polygon != end;
             ++polygon) {
            UnkPolygon_l28e928 outline;
            for (u32 i = 0; i < polygon->EdgeCount(); ++i) {
                UnkSegment2D edge = polygon->Edge(i);
                CVector2D position = edge.end;
                CVector3D point = {position.x, position.y, 0.0f};
                outline.AddVertex(point);
            }
            outline.SetClosed();
            out->Add(outline);
        }
        return 0;
    }
    for (UnkPolygon_l28e928 *polygon = polygons->data, *end = polygon + polygons->count; polygon != end;
         ++polygon) {
        if (!portals->Touches(polygon)) {
            UnkPolygon_l28e928 outline;
            for (u32 i = 0; i < polygon->EdgeCount(); ++i) {
                UnkSegment2D edge = polygon->Edge(i);
                CVector2D position = edge.end;
                CVector3D point = {position.x, position.y, 0.0f};
                outline.AddVertex(point);
            }
            outline.SetClosed();
            out->Add(outline);
        }
    }
    UnkPortal_l28e928* portal = portals->head;
    while (portal) {
        UnkSegment2D forward(XY_l28e928(portal->PointA()), XY_l28e928(portal->PointB()));
        if (!out->HasEdge(forward)) {
            UnkPolygon_l28e928 outline;
            fn_71002a3fb0(self, portals, &outline, portal, false, false);
            out->Add(outline);
        }
        UnkSegment2D backward(XY_l28e928(portal->PointB()), XY_l28e928(portal->PointA()));
        if (!out->HasEdge(backward)) {
            UnkPolygon_l28e928 outline;
            fn_71002a3fb0(self, portals, &outline, portal, true, false);
            out->Add(outline);
        }
        portal = portal->next;
    }
    return 0;
}
