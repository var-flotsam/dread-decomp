// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): reports the edges of a set of polygons and the
// parts of other outlines inside them to a callback that collects the segments left open, so that they can be
// chained into polygons again.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU365.h"
#include "game/UnkTileOutlineList.h"
#include "game/malloc.h"
#include "types.h"

using base::global::CRntString;
using base::math::CVector2D;

struct UnkFunction_b0228;
struct UnkPoint_ovb0229;
struct UnkPolygonArray_l295550;
struct UnkPolygon_l295550;
struct UnkProjection_l2a5e50;
struct UnkSegmentList_l293e30;
struct UnkUnit108List_A1_b73;
struct UnkUnit108Point_A1_b73;
struct UnkVec4fE;

extern const f32 g_unk_7101648c88;  // the size of a grid cell

// The unit's copy of libc++'s std::__throw_bad_function_call. UnkTU365_Report_l2a9170.cpp defines it, through
// <functional>; this file only calls it, so it is declared outside std, where <functional> would define it again.
namespace unit365 {
[[noreturn]] void __throw_bad_function_call() asm("fn_71002a7bf0");
}  // namespace unit365

void fn_71002a7bfc(UnkFunction_b0228* self, UnkFunction_b0228* other);  // std::function::swap
void fn_71002a5e50(UnkProjection_l2a5e50* self, const UnkPoint_ovb0229* point);

// A list entry: a segment (its length not yet computed) and the next entry.
struct UnkSegNode_l293148 {
    CVector2D start;
    CVector2D end;
    f32 length;
    UnkSegNode_l293148* next;  // 0x18

    explicit UnkSegNode_l293148(const UnkSegment2D& segment)
        : start{segment.start.x, segment.start.y}, end{segment.end.x, segment.end.y}, length(-1.0f), next(nullptr) {}
    const UnkSegment2D& Segment() const { return *reinterpret_cast<const UnkSegment2D*>(this); }
};
static_assert(sizeof(UnkSegNode_l293148) == 0x20, "layout");

struct UnkSegList_l293148 : base::UnkVtableList<UnkSegNode_l293148> {
    // Whether the list has the segment.
    bool Has(const UnkSegment2D& segment) const {
        for (UnkSegNode_l293148* node = head; node; node = node->next)
            if (fn_7100125b70(reinterpret_cast<const UnkVec4fE*>(node),
                              reinterpret_cast<const UnkVec4fE*>(&segment)))
                return true;
        return false;
    }
    void Add(const UnkSegment2D& segment) {
        void* memory = allocator->Allocate(sizeof(UnkSegNode_l293148), 8, flags);
        if (memory)
            PushBack(new (memory) UnkSegNode_l293148(segment));
    }
};

// What std::function calls through: a callable behind libc++'s __base vtable.
struct UnkCallable_l293148 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Destroy();
    virtual void DestroyAndFree();
    virtual bool Call(const UnkSegment2D& segment, u32&& depth, CRntString&& indent);
};

struct UnkCutter_l293148;

// std::function<bool(const UnkSegment2D&, u32, CRntString)>, written out because the callable it is given
// here has its vtable (g_unk_7101a21080) in another file.
struct UnkCallback_l293148 {
    alignas(16) u8 buffer[0x20];
    UnkCallable_l293148* callable;  // 0x20

    UnkCallback_l293148() : callable(nullptr) {}
    explicit UnkCallback_l293148(const UnkCutter_l293148& cutter);
    ~UnkCallback_l293148() {
        if (reinterpret_cast<u8*>(callable) == buffer)
            callable->Destroy();
        else if (callable)
            callable->DestroyAndFree();
    }
    UnkCallback_l293148& operator=(const UnkCutter_l293148& cutter) {
        UnkCallback_l293148 other(cutter);
        fn_71002a7bfc(reinterpret_cast<UnkFunction_b0228*>(&other), reinterpret_cast<UnkFunction_b0228*>(this));
        return *this;
    }
    bool operator()(const UnkSegment2D& segment, u32 depth, CRntString indent) const {
        if (!callable)
            unit365::__throw_bad_function_call();
        return callable->Call(segment, static_cast<u32&&>(depth), static_cast<CRntString&&>(indent));
    }
};

// The callback: cuts a segment by the open ones (fn_71002a7dcc).
struct UnkCutter_l293148 {
    UnkCallback_l293148* callback;
    const UnkPolygonCollection2D* polygons;
    UnkNoArg* self;
    UnkSegList_l293148** segments;
    UnkSegList_l293148* open;
};

struct UnkCutterCallable_l293148 {
    char* vtable;
    UnkCutter_l293148 cutter;  // 0x8

    explicit UnkCutterCallable_l293148(const UnkCutter_l293148& c) : vtable(g_unk_7101a21080), cutter(c) {}
};

inline UnkCallback_l293148::UnkCallback_l293148(const UnkCutter_l293148& cutter)
    : callable(reinterpret_cast<UnkCallable_l293148*>(new UnkCutterCallable_l293148(cutter))) {}

// A list on the stack that frees its nodes.
template <class T>
struct UnkStackNode_l293148 {
    T value;
    UnkStackNode_l293148* next;  // 0x8
};

template <class T>
struct UnkStackList_l293148 : base::UnkVtableList<UnkStackNode_l293148<T>> {
    explicit UnkStackList_l293148(void** vt) {
        this->vtable = vt;
        this->count = 0;
        this->head = nullptr;
        this->tail = nullptr;
        this->allocator = GetDefaultAllocator();
        this->flags = 0x13;
    }
    void Free(void** vt) {
        this->vtable = vt;
        UnkStackNode_l293148<T>* node = this->head;
        while (node) {
            UnkStackNode_l293148<T>* next = node->next;
            this->allocator->Free(node);
            node = next;
        }
    }
};

struct UnkPoints_l293148 : UnkStackList_l293148<CVector2D> {
    UnkPoints_l293148() : UnkStackList_l293148(g_unk_7101a21030 + 2) {}
    ~UnkPoints_l293148() { Free(g_unk_7101a21030 + 2); }
};

struct UnkKeys_l293148 : UnkStackList_l293148<f32> {
    UnkKeys_l293148() : UnkStackList_l293148(g_unk_7101a1bdf8 + 2) {}
    ~UnkKeys_l293148() { Free(g_unk_7101a1bdf8 + 2); }
};

// Two words copied one by one, as the original does.
struct UnkPointCopy_l293148 {
    f32 x, y;
    explicit UnkPointCopy_l293148(const CVector2D& p) : x(p.x), y(p.y) {}
};

// Points in order along a direction, each once (UnkProjection_l2a5e50).
struct UnkProjection_l293148 {
    UnkPoints_l293148* points;
    UnkKeys_l293148* keys;
    CVector2D* direction;
    UnkPointCopy_l293148* origin;

    void Add(const CVector2D& point) {
        fn_71002a5e50(reinterpret_cast<UnkProjection_l2a5e50*>(this),
                      reinterpret_cast<const UnkPoint_ovb0229*>(&point));
    }
};

// `v` rounded to the nearest multiple of the grid.
static inline f32 Snap_l293148(f32 v) {
    const f32 grid = g_unk_7101648c88;
    f32 a = __builtin_fabsf(v);
    f32 down = grid * (f32)(s32)(a / grid);
    f32 r = a - down > grid * 0.5f ? grid + down : down;
    return r * (f32)((v > 0.0f) - (v < 0.0f));
}

static inline CVector2D SnapPoint_l293148(const CVector2D& p) {
    return CVector2D{Snap_l293148(p.x), Snap_l293148(p.y)};
}

// The unit direction of an edge; zero for a zero-length one.
static inline CVector2D Direction_l293148(const UnkSegment2D& edge) {
    CVector2D direction = edge.end - edge.start;
    f32 length = Length(direction);
    if (length != 0.0f)
        return direction * (1.0f / length);
    return direction;
}

static inline CVector2D Middle_l293148(const UnkSegment2D& edge) {
    return (edge.start + edge.end) * 0.5f;
}

static inline bool IsInside_l293148(const UnkPolygon2D* polygon, const CVector2D& point) {
    return fn_7100116de0(reinterpret_cast<UnkEntry*>(const_cast<UnkPolygon2D*>(polygon)),
                         const_cast<CVector2D*>(&point), false, true, 1.0f);
}

static inline bool IsOnBorder_l293148(const UnkPolygon2D* polygon, const CVector2D& point) {
    return fn_7100118b1c(reinterpret_cast<const UnkUnit108List_A1_b73*>(polygon),
                         reinterpret_cast<const UnkUnit108Point_A1_b73*>(&point), 0.001f);
}

// Whether `a` lies within 1 of `b`.
static inline bool IsClose_l293148(f32 a, f32 b) {
    return a - 1.0f <= b && a + 1.0f >= b;
}

// Adds the segment, turned round, to the list the callback collects in, unless it is there already.
static inline void AddReversed_l293148(UnkSegList_l293148*& list, const UnkSegment2D& segment,
                                       const CRntString&) {
    UnkSegment2D reversed(segment.end, segment.start);
    if (!list->Has(reversed))
        list->Add(reversed);
}

// Reports to `cut` the parts of an edge that lie inside each of the closed polygons and are not among the open
// segments, either way round.
static void CutInside_l293148(const UnkSegment2D& edge, UnkPolygonCollection2D* closed, const UnkSegList_l293148* open,
                              const UnkCallback_l293148& cut) {
    for (u32 k = 0; k < closed->count; ++k) {
        // Where the edge crosses the polygon's edges, in order along it.
        UnkPoints_l293148 points;
        UnkKeys_l293148 keys;
        CVector2D direction = Direction_l293148(edge);
        UnkPointCopy_l293148 origin(edge.start);
        UnkProjection_l293148 crossings = {&points, &keys, &direction, &origin};
        const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(
            fn_7100295550(reinterpret_cast<UnkPolygonArray_l295550*>(closed), k));
        for (u32 m = 0; m < polygon_edges::EdgeCount(polygon); ++m) {
            UnkSegment2D other = polygon_edges::EdgeAt(polygon, m);
            if (IsNear(__builtin_fabsf(Dot(Direction_l293148(edge), Direction_l293148(other))), 1.0f))
                continue;
            UnkContact2D contact = {};
            if (!fn_710012be70(&edge, &other, reinterpret_cast<UnkContact_710012be70*>(&contact), false, 0.0f))
                continue;
            CVector2D snapped;
            CVector2D point;
            fn_710007b430(&point, &contact.point);
            snapped = SnapPoint_l293148(point);
            crossings.Add(snapped);
        }

        if (points.count != 0 ||
            (IsInside_l293148(polygon, edge.start) && IsInside_l293148(polygon, edge.end) &&
             !IsOnBorder_l293148(polygon, edge.start) && !IsOnBorder_l293148(polygon, edge.end))) {
            crossings.Add(edge.start);
            crossings.Add(edge.end);
            for (auto* node = points.head; node->next;) {
                const CVector2D& from = node->value;
                node = node->next;
                UnkSegment2D part(from, node->value);
                UnkSegment2D reversed(node->value, from);
                if (open->Has(part) || open->Has(reversed))
                    continue;
                if (!IsInside_l293148(polygon, Middle_l293148(part)))
                    continue;
                s32 nearest;
                f32 t;
                f32 distance;
                fn_7100117ba0(polygon, &static_cast<const CVector2D&>(Middle_l293148(part)), &nearest, &t, nullptr,
                              &distance, false, UnkPointFilter(), UnkEdgeVisitor());
                if (!IsClose_l293148(distance, 0.0f))
                    cut(part, -1, "  ");
            }
        }
    }
}

void fn_7100293148(UnkNavGenerator_ovb0229*, const UnkPolygonCollection2D* outlines,
                   const UnkPolygonCollection2D* polygons,
                   UnkSegList_l293148* open) {
    UnkSegList_l293148* segments = open;
    UnkNoArg unused;  // the callback is given its address and never uses it
    UnkCallback_l293148 cut;
    cut = UnkCutter_l293148{&cut, polygons, &unused, &segments, open};

    for (u32 i = 0; i < polygons->count; ++i) {
        const UnkPolygon2D* polygon = &polygons->polygons[i];
        for (u32 j = 0; j < polygon_edges::EdgeCount(polygon); ++j)
            cut(polygon_edges::EdgeAt(polygon, j), i, g_empty_text);
        for (UnkSegNode_l293148* node = open->head; node; node = node->next)
            if (fn_7100293b58(&node->Segment(), reinterpret_cast<UnkEntry*>(const_cast<UnkPolygon2D*>(polygon))))
                AddReversed_l293148(segments, node->Segment(), g_empty_text);
    }

    UnkTileOutlineList storage;
    fn_7100123eb4(&storage);
    fn_7100293e30(UnkNoArg(), reinterpret_cast<const UnkSegmentList_l293e30*>(open), &storage);
    auto* closed = reinterpret_cast<UnkPolygonCollection2D*>(&storage);
    for (u32 i = 0; i < outlines->count; ++i) {
        const UnkPolygon2D* outline = &outlines->polygons[i];
        for (u32 j = 0; j < polygon_edges::EdgeCount(outline); ++j) {
            UnkSegment2D edge = polygon_edges::EdgeAt(outline, j);
            CutInside_l293148(edge, closed, open, cut);
        }
    }
    fn_7100123fb0(&storage);
}
