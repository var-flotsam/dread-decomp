// Unit 365 (navmesh::CNavMeshGenerator): the "MergeNavMeshItems" pass: chains the segments of the region's
// items into polygons, keeps the ones that touch no polygon of the region, cuts them out of the collision
// object and adds the outlines that are left to `out`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPathCopy_b0255;
struct UnkPolygonArray_l295550;
struct UnkPolygon_l295550;
struct UnkPolygonSet_l294e9c;
struct UnkSegments_l294e9c;
struct UnkSegList_l293148;
struct UnkSegmentList_l293e30;
struct UnkTileOutlineList;
struct UnkPolygonCollection2D;

UnkPolygon_l295550* fn_7100295550(UnkPolygonArray_l295550* self, u32 index);
extern char g_unk_7101a210b8[];

// The segments of the region's items.
void fn_71002919d4(UnkNavGenerator_ovb0229* self, u8* region, UnkPolygonSet_l294e9c* items);
void fn_7100293148(UnkNavGenerator_ovb0229*, const UnkPolygonCollection2D* outlines,
                   const UnkPolygonCollection2D* polygons,
                   UnkSegList_l293148* out);
// Cuts the polygon out of the collision object.
void fn_710029567c(UnkNoArg, UnkCollisionObject* entry, UnkPolygon_l295550* polygon,
                   base::UnkVtableList<UnkNode30_l291390>* cuts);
// Joins the polygons of the first set into the second; either pointer may come back with the other set.
void fn_71002943b0(UnkNavGenerator_ovb0229* self, UnkPolygonSet_l294e9c** from, UnkPolygonSet_l294e9c** to,
                   UnkPolygonSet_l294e9c* merged);

// The vertex array of a polygon, in base::global::CRntVector's layout.
struct UnkVertices_l294e9c {
    CVector3D* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkVertices_l294e9c(u32 flags)
        : data(nullptr), count(0), capacity(0), step(10), field_0x14(true), flags(flags),
          allocator(GetDefaultAllocator()) {}
    UnkVertices_l294e9c(const UnkVertices_l294e9c& other) {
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
struct UnkPolygon_l294e9c {
    UnkVertices_l294e9c vertices;
    f32 field_0x28;
    bool closed;  // 0x2c
    bool dirty;   // 0x2d
    u8 pad_0x2e[2];
    CVector2D bounds_min;  // 0x30
    CVector2D bounds_max;  // 0x38
    u32 state;             // 0x40
    u32 pad_0x44;

    UnkPolygon_l294e9c()
        : vertices(7), field_0x28(0.0f), closed(false), dirty(true), bounds_min{3.4028235e38f, 3.4028235e38f},
          bounds_max{-3.4028235e38f, -3.4028235e38f}, state(0) {}
    UnkPolygon_l294e9c(const UnkPolygon_l294e9c& other)
        : vertices(other.vertices), field_0x28(other.field_0x28), closed(other.closed), dirty(true),
          bounds_min{3.4028235e38f, 3.4028235e38f}, bounds_max{-3.4028235e38f, -3.4028235e38f}, state(other.state) {}
    ~UnkPolygon_l294e9c() { vertices.Free(); }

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
static_assert(sizeof(UnkPolygon_l294e9c) == 0x48, "UnkPolygon_l294e9c layout");

// A set of polygons: an array in base::global::CRntVector's layout, then a changed flag.
struct UnkPolygonSet_l294e9c {
    UnkPolygon_l294e9c* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
    u8 pad_0x28[0x10];
    bool changed;  // 0x38

    UnkPolygonSet_l294e9c() { fn_7100123eb4(reinterpret_cast<UnkTileOutlineList*>(this)); }
    ~UnkPolygonSet_l294e9c() { fn_7100123fb0(reinterpret_cast<UnkTileOutlineList*>(this)); }

    // Out of line: grows the array to at least n elements.
    void Reserve(u32 n) asm("fn_710011f1ec");

    // Appends a copy of the polygon, growing the array to the next multiple of its step.
    void Add(const UnkPolygon_l294e9c& polygon) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if (static_cast<s32>(n) >= static_cast<s32>(new_capacity))
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) UnkPolygon_l294e9c(polygon);
        ++count;
        changed = true;
    }
    // Out of line: the polygon at `i`.
    UnkPolygon_l294e9c* At(u32 i) {
        return reinterpret_cast<UnkPolygon_l294e9c*>(
            fn_7100295550(reinterpret_cast<UnkPolygonArray_l295550*>(this), i));
    }
};

struct UnkSegmentNode_l294e9c {
    u8 pad_0x0[0x18];
    UnkSegmentNode_l294e9c* next;  // 0x18
};

struct UnkSegments_l294e9c : base::UnkVtableList<UnkSegmentNode_l294e9c> {
    UnkSegments_l294e9c() {
        vtable = reinterpret_cast<void**>(g_unk_7101a210b8 + 0x10);
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkSegments_l294e9c() {
        vtable = reinterpret_cast<void**>(g_unk_7101a210b8 + 0x10);
        Clear();
    }
};

struct UnkCuts_l294e9c : base::UnkVtableList<UnkNode30_l291390> {
    UnkCuts_l294e9c() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20ff0 + 0x10);
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkCuts_l294e9c() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20ff0 + 0x10);
        base::IAllocator* source = allocator;
        for (UnkNode30_l291390* n = head; n;) {
            UnkNode30_l291390* next = n->next;
            source->Free(n);
            n = next;
        }
    }
};

// Never emptied here: the original has no destructor call for it.
struct UnkCorners_l294e9c : base::UnkVtableList<UnkNode30_l291390> {
    UnkCorners_l294e9c() {
        vtable = reinterpret_cast<void**>(g_unk_7101a20f68 + 0x10);
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
};

static inline UnkManager_7100863a8c* Manager_l294e9c() {
    UnkManager_7100863a8c* m = g_unk_71726a4788;
    if (!m) {
        m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return m;
}

static inline bool Overlap_l294e9c(UnkPolygon_l294e9c* a, UnkPolygon_l294e9c* b) {
    return fn_7100118ef0(reinterpret_cast<UnkPathCopy_b0255*>(a), b);
}

bool fn_7100294e9c(UnkNavGenerator_ovb0229* self, UnkPart_l291390* part, UnkPart_l291390* merged) {
    u8* region = reinterpret_cast<u8*>(part);
    auto* out = reinterpret_cast<UnkPolygonSet_l294e9c*>(merged);
    UnkCollisionObject* entry;
    fn_71002916e8(self, region, reinterpret_cast<u8*>(&entry), CStrId("MergeNavMeshItems", true), -1.0f);
    UnkCollisionObject* object = entry;
    if (!object)
        return true;

    UnkPolygonSet_l294e9c items;
    fn_71002919d4(self, region, &items);
    UnkSegments_l294e9c segments;
    fn_7100293148(self, reinterpret_cast<const UnkPolygonCollection2D*>(region),
                  reinterpret_cast<const UnkPolygonCollection2D*>(&items),
                  reinterpret_cast<UnkSegList_l293148*>(&segments));
    UnkPolygonSet_l294e9c chains;
    fn_7100293e30(UnkNoArg(), reinterpret_cast<const UnkSegmentList_l293e30*>(&segments),
                  reinterpret_cast<UnkTileOutlineList*>(&chains));

    UnkPolygonSet_l294e9c* present = reinterpret_cast<UnkPolygonSet_l294e9c*>(region);
    UnkPolygonSet_l294e9c kept;
    for (u32 i = 0; i < chains.count; ++i) {
        UnkPolygon_l294e9c* chain = chains.At(i);
        bool overlaps = false;
        for (u32 k = 0; k < present->count; ++k) {
            UnkPolygon_l294e9c* polygon = &present->data[k];
            if (Overlap_l294e9c(polygon, chain)) {
                overlaps = true;
                break;
            }
            UnkPolygon_l294e9c reversed;
            reversed.SetClosed();
            for (u32 v = polygon->vertices.count - 1; v < polygon->vertices.count; --v) {
                CVector2D position = polygon->Position(v);
                CVector3D point = {position.x, position.y, 0.0f};
                reversed.AddVertex(point);
            }
            bool touches = Overlap_l294e9c(&reversed, chain);
            overlaps |= touches;
            if (touches)
                break;
        }
        if (!overlaps)
            kept.Add(*chain);
    }

    UnkCuts_l294e9c cuts;
    for (u32 i = 0; i < kept.count; ++i)
        fn_710029567c(UnkNoArg(), object, reinterpret_cast<UnkPolygon_l295550*>(kept.At(i)), &cuts);
    UnkPolygonSet_l294e9c outlines;
    fn_710028f954(UnkNoArg(), object, &cuts, reinterpret_cast<UnkPart_l291390*>(&outlines), nullptr);
    fn_7100d46c60(Manager_l294e9c(), object);
    entry = nullptr;

    UnkPolygonSet_l294e9c set_a;
    UnkPolygonSet_l294e9c set_b;
    UnkPolygonSet_l294e9c* from = &set_a;
    UnkPolygonSet_l294e9c* to = &set_b;
    UnkCorners_l294e9c corners;
    fn_710028e928(self, reinterpret_cast<u8*>(&outlines), reinterpret_cast<u8*>(&corners),
                  reinterpret_cast<u8*>(&set_b));
    fn_71002943b0(self, &from, &to, &kept);
    for (UnkPolygon_l294e9c *polygon = to->data, *end = polygon + to->count; polygon != end; ++polygon) {
        UnkPolygon_l294e9c outline;
        for (u32 i = 0; i < polygon->EdgeCount(); ++i) {
            UnkSegment2D edge = polygon->Edge(i);
            CVector2D position = edge.end;
            CVector3D point = {position.x, position.y, 0.0f};
            outline.AddVertex(point);
        }
        outline.SetClosed();
        out->Add(outline);
    }
    return false;
}
