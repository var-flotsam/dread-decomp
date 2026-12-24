// UnkTU365 (navmesh::CNavMeshGenerator): outlines every breakable tile and every navigation item's collider on
// the grid, builds one collision object from the outlines and cuts it along the given polygons' segments into
// `out`. Names and layouts are placeholders.
#include <cmath>
#include <new>

#include "base/FixedVector.h"
#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CBreakableTileGroup.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkQueryObj;
struct UnkTileEdges;
struct UnkNavRefreshList;
struct UnkWaterPlatformSource_laa55a4;
struct UnkWaterPlatformNavItem_laa55a4;
struct UnkKeyList_l292e20;

extern const f32 g_unk_7101648c88;  // The grid's step.

void fn_7100292e20(UnkNoArg, UnkKeyList_l292e20* out);
void fn_7100ca2ec4(UnkQueryObj* self, UnkTileEdges* out);
UnkWaterPlatformSource_laa55a4* fn_71009c0bbc(UnkWaterPlatformNavItem_laa55a4* self, u32 index);
bool fn_71009c5c5c(char* p0, u32 p1);

struct UnkTileGroup_l2919d4 {
    u8 pad_0x0[0x40];
    u32 tile_count;  // 0x40
};

struct UnkGroupNode_l2919d4 {
    UnkTileGroup_l2919d4* group;
    UnkGroupNode_l2919d4* next;
};

// A point (as src/game/CBaseBigFistAIComponent/fn_71003e6530.cpp has it).
struct UnkVec3_71003e6530 {
    f32 x;
    f32 y;
    f32 z;
};

// The tile groups of the level.
struct UnkGroups_l2919d4 : base::UnkVtableList<UnkGroupNode_l2919d4> {
    UnkGroups_l2919d4() {
        vtable = g_unk_7101a21010 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkGroups_l2919d4() {
        vtable = g_unk_7101a21010 + 0x10;
        base::IAllocator* owner = allocator;
        for (UnkGroupNode_l2919d4* node = head; node;) {
            UnkGroupNode_l2919d4* next = node->next;
            owner->Free(node);
            node = next;
        }
    }
};

// An edge of a tile: its two points and a word set to -1.
struct UnkEdge_l2919d4 {
    f32 x0, y0, x1, y1;
    f32 field_0x10;

    UnkEdge_l2919d4() : x0(0.0f), y0(0.0f), x1(0.0f), y1(0.0f), field_0x10(-1.0f) {}
};

// A 0x48-byte polygon of unit 108: its vertices, then a cached length, flags, bounds and winding state.
struct UnkPolygon_l2919d4 {
    CRntVector<UnkVec3_71003e6530> vertices{7};
    f32 field_0x28 = 0.0f;
    bool closed = false;  // 0x2c
    bool dirty = true;    // 0x2d
    CVector2D bounds_min = {3.40282347e+38f, 3.40282347e+38f};    // 0x30
    CVector2D bounds_max = {-3.40282347e+38f, -3.40282347e+38f};  // 0x38
    u32 state = 0;                                                // 0x40

    UnkPolygon_l2919d4() { fn_7100119f98(reinterpret_cast<UnkTileOutline*>(this), true); }
    ~UnkPolygon_l2919d4() { vertices.Free(); }

    // An open polygon has one segment fewer than it has vertices.
    u32 SegmentCount() const { return vertices.count - (!closed && vertices.count != 0); }

    // The segment from vertex i to the next one, the last wrapping round to the first.
    UnkSegment2D Segment(u32 i) const {
        const UnkVec3_71003e6530* from = &vertices.data[i];
        const UnkVec3_71003e6530* to = i == vertices.count - 1 ? &vertices.data[0] : &vertices.data[i + 1];
        return UnkSegment2D(reinterpret_cast<const CVector2D&>(*from), reinterpret_cast<const CVector2D&>(*to));
    }

    void AddPoint(f32 x, f32 y) {
        UnkVec3_71003e6530 point = {x, y, 0.0f};
        fn_7100118b94(this, &point);
    }
};
static_assert(sizeof(UnkPolygon_l2919d4) == 0x48, "UnkPolygon_l2919d4 layout");

// Copies a polygon into new storage: the vertices out of line, the bounds left empty.
static inline void CopyPolygon(UnkPolygon_l2919d4* out, const UnkPolygon_l2919d4& other) {
    fn_710011d8b4(reinterpret_cast<UnkPart0*>(&out->vertices), reinterpret_cast<const UnkPart0*>(&other.vertices));
    out->field_0x28 = other.field_0x28;
    out->closed = other.closed;
    out->dirty = true;
    out->bounds_min = {3.40282347e+38f, 3.40282347e+38f};
    out->bounds_max = {-3.40282347e+38f, -3.40282347e+38f};
    out->state = other.state;
}

struct UnkPolygonArray_l2919d4 {
    UnkPolygon_l2919d4* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    // Out of line: grows the array to at least n elements.
    void Reserve(u32 n) asm("fn_710011f1ec");

    void PushBack(const UnkPolygon_l2919d4& value) {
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
        CopyPolygon(&data[count], value);
        ++count;
    }

    const UnkPolygon_l2919d4* begin() const { return data; }
    const UnkPolygon_l2919d4* end() const { return data + count; }
};

struct UnkOutlines_l2919d4 {
    UnkPolygonArray_l2919d4 polygons;
    u8 pad_0x28[0x38 - 0x28];
    bool changed;  // 0x38

    void Add(const UnkPolygon_l2919d4& polygon) {
        polygons.PushBack(polygon);
        changed = true;
    }
};

// What a collider's shape is: its kind (16: polygons, 4: a box) and its polygons.
struct UnkShapeData_l2919d4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();
    u8 pad_0x8[0xa0];
    UnkPolygon_l2919d4* polygons;  // 0xa8
    u32 polygon_count;             // 0xb0
};
static_assert(__builtin_offsetof(UnkShapeData_l2919d4, polygons) == 0xa8, "UnkShapeData_l2919d4 layout");

struct UnkBounds_l2919d4 {
    CVector2D min;
    CVector2D max;
};

struct UnkCollider_l2919d4 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkBounds_l2919d4 bounds;  // 0x40
    u8 pad_0x50[0x10];
    bool bounds_stale;  // 0x60
    u8 pad_0x61[0xf7];
    UnkShapeData_l2919d4* shape;  // 0x158

    void UpdateBounds() { reinterpret_cast<void (*)(UnkCollider_l2919d4*)>(vtable[0x98 / 8])(this); }
    const UnkBounds_l2919d4& Bounds() {
        if (bounds_stale)
            UpdateBounds();
        return bounds;
    }
};
static_assert(__builtin_offsetof(UnkCollider_l2919d4, shape) == 0x158, "UnkCollider_l2919d4 layout");

// One of an item's sets of colliders.
struct UnkColliderSet_l2919d4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual UnkCollider_l2919d4* GetCollider(u32 index);
    virtual void vf_0x20();
    virtual UnkVec2Result GetOffset();
    virtual f32 GetHeight();
    u8 pad_0x8[0x40];
    u32 side;   // 0x48, the way the item has to face: 1 and 2, any for the rest
    u32 count;  // 0x4c
};
static_assert(__builtin_offsetof(UnkColliderSet_l2919d4, count) == 0x4c, "UnkColliderSet_l2919d4 layout");

struct UnkItemOwner_l2919d4 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
};

struct UnkItem_l2919d4 {
    u8 pad_0x0[0x18];
    UnkItemOwner_l2919d4* owner;  // 0x18
    u8 pad_0x20[0x130];
    u32 set_count;  // 0x150

    UnkColliderSet_l2919d4* Set(u32 index) {
        return reinterpret_cast<UnkColliderSet_l2919d4*>(
            fn_71009c0bbc(reinterpret_cast<UnkWaterPlatformNavItem_laa55a4*>(this), index));
    }
};
static_assert(__builtin_offsetof(UnkItem_l2919d4, set_count) == 0x150, "UnkItem_l2919d4 layout");

struct UnkItemEntry_l2919d4 {
    u8 pad_0x0[0x10];
    UnkItem_l2919d4* item;
};

struct UnkItemList_l2919d4 {
    UnkItemEntry_l2919d4** data;
    u32 count;

    UnkItemEntry_l2919d4** begin() const { return data; }
    UnkItemEntry_l2919d4** end() const { return data + count; }
};

struct UnkCutEnd_l2919d4 {
    void* object = nullptr;
    u32 field_0x8 = 0;
    CVector2D point;

    explicit UnkCutEnd_l2919d4(const CVector2D& at) : point(at) {}
};

struct UnkCutNode_l2919d4 {
    UnkCutEnd_l2919d4 from;
    UnkCutEnd_l2919d4 to;      // 0x18
    UnkCutNode_l2919d4* next;  // 0x30

    explicit UnkCutNode_l2919d4(const CVector2D& at) : from(at), to(at), next(nullptr) {}
};
static_assert(sizeof(UnkCutNode_l2919d4) == 0x38, "UnkCutNode_l2919d4 layout");

// The points to cut at.
struct UnkCuts_l2919d4 : base::UnkVtableList<UnkCutNode_l2919d4> {
    UnkCuts_l2919d4() {
        vtable = g_unk_7101a20ff0 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkCuts_l2919d4() {
        vtable = g_unk_7101a20ff0 + 0x10;
        base::IAllocator* owner = allocator;
        for (UnkCutNode_l2919d4* node = head; node;) {
            UnkCutNode_l2919d4* next = node->next;
            owner->Free(node);
            node = next;
        }
    }

    void Add(CVector2D at) {
        auto* node = static_cast<UnkCutNode_l2919d4*>(allocator->Allocate(sizeof(UnkCutNode_l2919d4), 8, flags));
        if (!node)
            return;
        new (node) UnkCutNode_l2919d4(at);
        PushBack(node);
    }
};

static inline s32 Sign(f32 value) { return (value > 0.0f) - (value < 0.0f); }

// `value` rounded to the nearest step of the grid.
static inline f32 Snap(f32 value) {
    f32 size = fabsf(value);
    f32 below = g_unk_7101648c88 * static_cast<f32>(static_cast<s32>(size / g_unk_7101648c88));
    f32 nearest = size - below > g_unk_7101648c88 * 0.5f ? g_unk_7101648c88 + below : below;
    return nearest * static_cast<f32>(Sign(value));
}

static inline bool Near(f32 a, f32 b) { return a - 0.001f <= b && a + 0.001f >= b; }

// Whether the transform faces away from the direction (its third column, projected).
static inline bool FacesAway(const Matrix44* transform, f32 x, f32 y) {
    const Matrix44& matrix = fn_710002614c(transform);
    f32 axis_x = matrix.m[2];
    f32 axis_y = matrix.m[6];
    f32 axis_z = matrix.m[10];
    CVector3D axis = {axis_x, axis_y, axis_z};
    CVector2D facing;
    fn_710007b430(&facing, &axis);
    return facing.x * x + facing.y * y < 0.0f;
}

// A collider's translation, projected.
static inline void GetPosition(UnkCollider_l2919d4* collider, CVector2D* out) {
    Matrix44 matrix = fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider));
    CVector3D translation = {matrix.m[3], matrix.m[7], matrix.m[11]};
    fn_710007b430(out, &translation);
}

// Whether a side's normal points straight along y.
static inline bool PointsAlongY(const UnkVec2Result& normal, f32 y) { return Near(normal.x, 0.0f) && Near(normal.y, y); }

// Adds a point of the grid unless it is the outline's last one.
static inline void AddNewPoint(UnkPolygon_l2919d4* outline, f32 x, f32 y) {
    if (outline->vertices.count == 0) {
        outline->AddPoint(x, y);
    } else {
        const UnkVec3_71003e6530& last = outline->vertices.data[outline->vertices.count - 1];
        if (!(Near(x, last.x) && Near(y, last.y)))
            outline->AddPoint(x, y);
    }
}

s32 fn_71002919d4(UnkNavGenerator_ovb0229* self, const UnkPolygonArray_l2919d4* polygons, UnkPart_l291390* out) {
    UnkPart_l291390 part;
    UnkOutlines_l2919d4* outlines = reinterpret_cast<UnkOutlines_l2919d4*>(&part);
    UnkGroups_l2919d4 groups;
    fn_7100292e20(UnkNoArg(), reinterpret_cast<UnkKeyList_l292e20*>(&groups));

    for (UnkGroupNode_l2919d4* node = groups.head; node; node = node->next) {
        UnkTileGroup_l2919d4* group = node->group;
        u32 count = group->tile_count;
        for (u32 i = 0; i < count; ++i) {
            UnkEntryInfo* tile = fn_7100ca1ea8(group, i);
            base::FixedVector<UnkEdge_l2919d4, 4> edges;
            fn_7100ca2ec4(reinterpret_cast<UnkQueryObj*>(tile), reinterpret_cast<UnkTileEdges*>(&edges));
            UnkPolygon_l2919d4 outline;
            const UnkEdge_l2919d4& left = edges.At(3);
            outline.AddPoint(Snap(left.x1), Snap(left.y1));
            const UnkEdge_l2919d4& bottom = edges.At(2);
            outline.AddPoint(Snap(bottom.x1), Snap(bottom.y1));
            const UnkEdge_l2919d4& right = edges.At(1);
            outline.AddPoint(Snap(right.x1), Snap(right.y1));
            const UnkEdge_l2919d4& top = edges.At(0);
            outline.AddPoint(Snap(top.x1), Snap(top.y1));
            outlines->Add(outline);
        }
    }

    for (UnkItemEntry_l2919d4* entry : *reinterpret_cast<const UnkItemList_l2919d4*>(fn_71009c0ba4())) {
        UnkItem_l2919d4* item = entry->item;
        const Matrix44* transform = &item->owner->transform;
        for (u32 s = 0; s < item->set_count; ++s) {
            UnkColliderSet_l2919d4* set = item->Set(s);
            if (!set || set->count == 0)
                continue;
            switch (set->side) {
            case 1:
                if (FacesAway(transform, -1.0f, 0.0f))
                    continue;
                break;
            case 2:
                if (FacesAway(transform, 1.0f, 0.0f))
                    continue;
                break;
            }
            for (u32 c = 0; c < set->count; ++c) {
                UnkCollider_l2919d4* collider = set->GetCollider(c);
                UnkPolygon_l2919d4 outline;
                UnkVec2Result offset = set->GetOffset();
                f32 height = set->GetHeight();
                if (collider) {
                    const UnkBounds_l2919d4 bounds = collider->Bounds();
                    f32 width = bounds.max.x - bounds.min.x;
                    f32 depth = bounds.max.y - bounds.min.y;
                    if (!Near(width, 0.0f) && !Near(depth, 0.0f)) {
                        UnkShapeData_l2919d4* shape = collider->shape;
                        if (shape && shape->GetKind() == 16 && shape->polygon_count == 1) {
                            CVector2D position;
                            GetPosition(collider, &position);
                            const UnkPolygon_l2919d4* polygon = shape->polygons;
                            // A closing vertex on the first one counts once.
                            u32 count = polygon->vertices.count;
                            if (count != 0) {
                                const UnkVec3_71003e6530& first = polygon->vertices.data[0];
                                const UnkVec3_71003e6530& last = polygon->vertices.data[count - 1];
                                if (Near(first.x, last.x) && Near(first.y, last.y))
                                    --count;
                            }
                            // The outline runs the same way round whichever way the polygon does; the
                            // vertices of its top sides are raised.
                            if (fn_71009c5c5c(reinterpret_cast<char*>(set), c)) {
                                for (u32 v = 0; v < count; ++v) {
                                    const UnkVec3_71003e6530& vertex = polygon->vertices.data[v];
                                    f32 x = vertex.x + position.x + offset.x;
                                    f32 y = vertex.y + position.y + offset.y;
                                    if (height != 0.0f) {
                                        UnkSegment2D next = polygon->Segment(v);
                                        UnkSegment2D previous =
                                            polygon->Segment(v == 0 ? polygon->SegmentCount() - 1 : v - 1);
                                        if (PointsAlongY(fn_7100125e78(&next), -1.0f) ||
                                            PointsAlongY(fn_7100125e78(&previous), -1.0f))
                                            y += height;
                                    }
                                    AddNewPoint(&outline, Snap(x), Snap(y));
                                }
                            } else {
                                for (u32 v = count - 1; v < count; --v) {
                                    const UnkVec3_71003e6530& vertex = polygon->vertices.data[v];
                                    f32 x = vertex.x + position.x + offset.x;
                                    f32 y = vertex.y + position.y + offset.y;
                                    if (height != 0.0f) {
                                        UnkSegment2D next = polygon->Segment(v);
                                        UnkSegment2D previous =
                                            polygon->Segment(v == 0 ? polygon->SegmentCount() - 1 : v - 1);
                                        if (PointsAlongY(fn_7100125e78(&next), 1.0f) ||
                                            PointsAlongY(fn_7100125e78(&previous), 1.0f))
                                            y += height;
                                    }
                                    AddNewPoint(&outline, Snap(x), Snap(y));
                                }
                            }
                        } else if (collider->shape && collider->shape->GetKind() == 4) {
                            const UnkBounds_l2919d4& box = collider->Bounds();
                            outline.AddPoint(Snap(box.max.x + offset.x + 0.0f), Snap(box.max.y + offset.y + height));
                            outline.AddPoint(Snap(box.min.x + offset.x + 0.0f), Snap(box.max.y + offset.y + height));
                            outline.AddPoint(Snap(box.min.x + offset.x), Snap(box.min.y + offset.y));
                            outline.AddPoint(Snap(box.max.x + offset.x), Snap(box.min.y + offset.y));
                        }
                    }
                }
                if (outline.SegmentCount() != 0)
                    outlines->Add(outline);
            }
        }
    }

    UnkCollisionObject* object;
    fn_71002916e8(self, reinterpret_cast<u8*>(&part), reinterpret_cast<u8*>(&object), CStrId("ItemsTmpCollider", true),
                  -1.0f);
    if (object) {
        UnkCuts_l2919d4 cuts;
        for (const UnkPolygon_l2919d4& polygon : *polygons) {
            for (u32 i = 0; i < polygon.SegmentCount(); ++i) {
                UnkSegment2D segment = polygon.Segment(i);
                cuts.Add(segment.start);
            }
        }
        fn_710028f954(UnkNoArg(), object, reinterpret_cast<base::UnkVtableList<UnkNode30_l291390>*>(&cuts), out, nullptr);
    }
    return 0;
}
