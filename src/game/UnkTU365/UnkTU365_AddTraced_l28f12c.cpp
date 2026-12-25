// Unit 365 (navmesh::CNavMeshGenerator): adds to a set the polygons that no portal touches as they are, and
// for each portal the outlines traced from it, unless the set has them already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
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
struct UnkVertices_l28f12c {
    CVector3D* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkVertices_l28f12c(u32 flags)
        : data(nullptr), count(0), capacity(0), step(10), field_0x14(true), flags(flags),
          allocator(GetDefaultAllocator()) {}
    UnkVertices_l28f12c(const UnkVertices_l28f12c& other) {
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
struct UnkPolygon_l28f12c {
    UnkVertices_l28f12c vertices;
    f32 field_0x28;
    bool closed;  // 0x2c
    bool dirty;   // 0x2d
    u8 pad_0x2e[2];
    CVector2D bounds_min;  // 0x30
    CVector2D bounds_max;  // 0x38
    u32 state;             // 0x40
    u32 pad_0x44;

    UnkPolygon_l28f12c()
        : vertices(7), field_0x28(0.0f), closed(false), dirty(true), bounds_min{3.4028235e38f, 3.4028235e38f},
          bounds_max{-3.4028235e38f, -3.4028235e38f}, state(0) {}
    UnkPolygon_l28f12c(const UnkPolygon_l28f12c& other)
        : vertices(other.vertices), field_0x28(other.field_0x28), closed(other.closed), dirty(true),
          bounds_min{3.4028235e38f, 3.4028235e38f}, bounds_max{-3.4028235e38f, -3.4028235e38f}, state(other.state) {}
    ~UnkPolygon_l28f12c() { vertices.Free(); }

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
static_assert(sizeof(UnkPolygon_l28f12c) == 0x48, "UnkPolygon_l28f12c layout");

// A set of polygons: an array in base::global::CRntVector's layout, then a changed flag.
struct UnkPolygonSet_l28f12c {
    UnkPolygon_l28f12c* data;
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
    void Add(const UnkPolygon_l28f12c& polygon) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if (static_cast<s32>(n) >= static_cast<s32>(new_capacity))
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) UnkPolygon_l28f12c(polygon);
        ++count;
        changed = true;
    }
};

// Where two polygons meet: an edge of each.
struct UnkPortal_l28f12c {
    UnkPolygon_l28f12c* polygon_a;
    u32 edge_a;
    UnkPolygon_l28f12c* polygon_b;
    u32 edge_b;
    u8 pad_0x20[0x8];
    UnkPortal_l28f12c* next;  // 0x28

    UnkSegment2D EdgeA() const { return polygon_a->Edge(edge_a); }
    UnkSegment2D EdgeB() const { return polygon_b->Edge(edge_b); }
};
static_assert(__builtin_offsetof(UnkPortal_l28f12c, next) == 0x28, "UnkPortal_l28f12c layout");

struct UnkPortalList_l28f12c {
    u8 pad_0x0[0x8];
    u32 count;                // 0x8
    UnkPortal_l28f12c* head;  // 0x10

    // Whether one of the portals has the polygon on either side.
    bool Touches(const UnkPolygon_l28f12c* polygon) const {
        bool found = false;
        for (UnkPortal_l28f12c* portal = head; portal; portal = portal->next) {
            if (portal->polygon_a == polygon || portal->polygon_b == polygon)
                found = true;
        }
        return found;
    }
};

// Traces an outline from the portal on.
bool fn_71002a45cc(UnkNavGenerator_ovb0229* self, UnkPortalList_l28f12c* portals, UnkPolygon_l28f12c* outline,
                   UnkPortal_l28f12c* portal, bool);
// Whether the outline is to be added to the set.
bool fn_71002a4814(UnkNoArg, UnkPolygon_l28f12c* outline, UnkPolygonSet_l28f12c* polygons);

u32 fn_710028f12c(UnkNavGenerator_ovb0229* self, UnkPolygonSet_l28f12c* polygons, UnkPortalList_l28f12c* portals,
                  UnkPolygonSet_l28f12c* out) {
    if (portals->count == 0)
        return 1;
    for (UnkPolygon_l28f12c *polygon = polygons->data, *end = polygon + polygons->count; polygon != end;
         ++polygon) {
        if (!portals->Touches(polygon)) {
            UnkPolygon_l28f12c outline;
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
    UnkPortal_l28f12c* portal = portals->head;
    while (portal) {
        UnkSegment2D forward(portal->EdgeA().end, portal->EdgeB().end);
        if (!out->HasEdge(forward)) {
            UnkPolygon_l28f12c outline;
            fn_71002a45cc(self, portals, &outline, portal, false);
            if (fn_71002a4814(UnkNoArg(), &outline, out))
                out->Add(outline);
        }
        UnkSegment2D backward(portal->EdgeB().end, portal->EdgeA().end);
        if (!out->HasEdge(backward)) {
            UnkPolygon_l28f12c outline;
            fn_71002a45cc(self, portals, &outline, portal, false);
            if (fn_71002a4814(UnkNoArg(), &outline, out))
                out->Add(outline);
        }
        portal = portal->next;
    }
    return 0;
}
