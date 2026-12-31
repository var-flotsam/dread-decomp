// CElectrifyingAreaComponent's unit (tools/tu_map.py unit 1236): builds the area's shape along the ground: finds
// the path around a placement on the navigation mesh and pushes each of its vertices out along the mean normal of
// the edges that meet there, once for the outer line and once for the inner one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include <new>

#include "base/FixedVector.h"
#include "base/UnkEmptyDtorElem.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/GetPathSegmentEntryOrFallback.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkPath442.h"
#include "game/UnkTU108.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;

struct UnkElectrifyingArea_ov110;
struct UnkAreaShape_ov110;
struct UnkNavMesh;
struct UnkVec3_71003e6530;
struct UnkPathRequest_l0fab58;
struct UnkPathState_l0fab58;
bool fn_71010fb43c(UnkPathRequest_l0fab58* request, UnkPathState_l0fab58* path, u32* forward_end, u32* backward_end,
                   bool* in_air);

// The points that start no edge: the last one, unless the polygon is closed.
static inline u32 OpenEnd_l7d1b80(const UnkPolygon2D& polygon) {
    bool open = polygon.closed == 0;
    return (polygon.count != 0) & open;
}

static inline u32 EdgeCount_l7d1b80(const UnkPolygon2D& polygon) {
    return polygon.count - OpenEnd_l7d1b80(polygon);
}

// A 4-byte element whose out-of-line destructor is empty.
struct UnkPathKey_l7d1b80 {
    u32 value;
    ~UnkPathKey_l7d1b80() { fn_71002874dc(this); }
};

// A vector that frees its elements with itself.
template <class T>
struct UnkOwnedVector_l7d1b80 : CRntVector<T> {
    explicit UnkOwnedVector_l7d1b80(u32 flags) : CRntVector<T>(flags) {}
    ~UnkOwnedVector_l7d1b80() { this->Free(); }
};

// The path found: a polygon of the points walked, the sides they are on, and the cells passed.
struct UnkPathState_l7d1b80 {
    UnkOwnedVector_l7d1b80<UnkPolygonVertex> vertices{7};
    u32 field_0x28 = 0;
    bool closed = false;
    bool box_dirty = true;
    CVector2D box_min{FLT_MAX, FLT_MAX};
    CVector2D box_max{-FLT_MAX, -FLT_MAX};
    u32 field_0x40 = 0;
    UnkOwnedVector_l7d1b80<u32> field_0x48{0xf};
    UnkOwnedVector_l7d1b80<UnkPathKey_l7d1b80> keys{0xf};  // 0x70
    base::FixedVector<u16, 0x800> passed;      // 0x98
    UnkNavMesh* navmesh = nullptr;             // 0x10a0

    const UnkPolygon2D& Polygon() const { return reinterpret_cast<const UnkPolygon2D&>(*this); }
};
static_assert(__builtin_offsetof(UnkPathState_l7d1b80, navmesh) == 0x10a0, "layout");

struct UnkPathPair_l7d1b80 {
    u64 first;
    u64 second;
};

// What the path is asked for.
struct UnkPathRequest_l7d1b80 {
    CStrId name;
    f32 field_0x8;
    f32 forward_limit;   // 0xc
    f32 backward_limit;  // 0x10
    bool field_0x14;
    u32 layer;        // 0x18
    Transform xform;  // 0x1c
    f32 speed;        // 0x78
    CVector2D widths;  // 0x7c
    u32 sides;         // 0x84
    f32 field_0x88;
    f32 field_0x8c;
    f32 field_0x90;
    bool field_0x94;
    bool field_0x95;
    f32 field_0x98;
    u8 field_0x9c;
    void* link;   // 0xa0
    void* group;  // 0xa8
    u8 field_0xb0;
    u32 field_0xb4;
    UnkPathPair_l7d1b80 field_0xb8;
    u32 field_0xc8;
    u32 field_0xcc;

    UnkPathRequest_l7d1b80(const CStrId& name_, f32 a, f32 forward, f32 backward, const Transform& placement,
                           void* link_)
        : name(name_), field_0x8(a), forward_limit(forward), backward_limit(backward), field_0x14(true), layer(0),
          xform(placement), speed(0.0f), widths{0.0f, 0.0f}, sides(0), field_0x88(0.0f), field_0x8c(0.0f),
          field_0x90(-1.0f), field_0x94(false), field_0x95(false), field_0x98(-1.0f), field_0x9c(0), link(link_),
          group(nullptr), field_0xb0(1), field_0xb4(0), field_0xb8{0, 0}, field_0xc8(2), field_0xcc(0) {}
};
static_assert(__builtin_offsetof(UnkPathRequest_l7d1b80, link) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkPathRequest_l7d1b80, field_0xcc) == 0xcc, "layout");

// A polygon of the shape, as this function resets it.
struct UnkAreaPolygon_l7d1b80 {
    void* vertices;
    u32 count;  // 0x8
    u8 pad_0xc[0x28 - 0xc];
    u32 field_0x28;
    bool closed;     // 0x2c
    bool box_dirty;  // 0x2d
    u8 pad_0x2e[0x48 - 0x2e];

    void Clear() {
        count = 0;
        field_0x28 = 0;
        closed = false;
        box_dirty = true;
    }
    void Add(f32 x, f32 y);
    void Close() { fn_7100119f98(reinterpret_cast<UnkTileOutline*>(this), true); }
};
static_assert(sizeof(UnkAreaPolygon_l7d1b80) == 0x48, "layout");

struct UnkAreaShape_l7d1b80 {
    UnkAreaPolygon_l7d1b80 outer;
    UnkAreaPolygon_l7d1b80 inner;
    u32 field_0x90;  // how many vertices the outer line has
};

struct UnkAreaPoint_l7d1b80 {
    f32 x, y, z;
    UnkAreaPoint_l7d1b80(f32 x_, f32 y_) : x(x_), y(y_), z(0.0f) {}
};

inline void UnkAreaPolygon_l7d1b80::Add(f32 x, f32 y) {
    UnkAreaPoint_l7d1b80 point(x, y);
    fn_7100118b94(this, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

struct UnkAreaConfig_l7d1b80 {
    u8 pad_0x0[0x68];
    f32 outer_distance;  // 0x68
    f32 lower_distance;  // 0x6c, where the ground does not face up; negative: the same
    f32 inner_distance;  // 0x70, negative: the outer one
};

struct UnkAreaOwner_l7d1b80 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkArea_l7d1b80 {
    u8 pad_0x0[0x30];
    UnkAreaOwner_l7d1b80* owner;  // 0x30
    u8 pad_0x38[0x120 - 0x38];
    UnkAreaConfig_l7d1b80* config;  // 0x120
};

// An edge of the ground: its two ends, without its length yet.
struct UnkAreaEdge_l7d1b80 : UnkNavMeshSideSegment {
    UnkAreaEdge_l7d1b80() {
        start = {0.0f, 0.0f};
        end = {0.0f, 0.0f};
        field_0x10 = -1.0f;
    }
    UnkAreaEdge_l7d1b80(const CVector2D& s, const CVector2D& e) {
        new (reinterpret_cast<UnkSegment2D*>(this)) UnkSegment2D(s, e);
    }

    UnkVec2Result Normal() const { return fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(this)); }
    void Set(const UnkAreaEdge_l7d1b80& other) {
        fn_7100125b44(reinterpret_cast<UnkSegment2D*>(this), reinterpret_cast<const UnkSegment2D*>(&other));
    }
};
static_assert(sizeof(UnkAreaEdge_l7d1b80) == 0x14, "layout");

// The edge from vertex i to the next one (the first after the last).
inline UnkAreaEdge_l7d1b80 EdgeAt_l7d1b80(const UnkPolygon2D& polygon, u32 i) {
    const CVector2D* from = &polygon.vertices[i].pos;
    const CVector2D* to = &polygon.vertices[0].pos;
    if (i != polygon.count - 1)
        to = &polygon.vertices[i + 1].pos;
    return UnkAreaEdge_l7d1b80(*from, *to);
}

static inline bool IsClosed_l7d1b80(UnkPathState_l7d1b80& path) {
    return fn_710035e53c(reinterpret_cast<char*>(&path));
}

// The direction from `from` to `to` at unit length; a zero one stays as it is.
static inline UnkVec2Result Direction_l7d1b80(const CVector2D& to, const CVector2D& from) {
    UnkVec2Result v(to.x - from.x, to.y - from.y);
    const f32 length = sqrtf(v.x * v.x + v.y * v.y);
    if (length != 0.0f) {
        const f32 inverse = 1.0f / length;
        v.x *= inverse;
        v.y *= inverse;
    }
    return v;
}

bool fn_71007d1b80(UnkElectrifyingArea_ov110* area, UnkAreaShape_ov110* area_shape, void* arg, f32 x, f32 y, f32 z,
                   void* data) {
    auto* self = reinterpret_cast<UnkArea_l7d1b80*>(area);
    auto* shape = reinterpret_cast<UnkAreaShape_l7d1b80*>(area_shape);
    shape->outer.Clear();
    shape->inner.Clear();
    shape->field_0x90 = 0;

    UnkPathState_l7d1b80 path;
    UnkPathRequest_l7d1b80 request(self->owner->name, x, y, z, *static_cast<const base::math::Matrix44*>(arg), data);
    u32 forward_end;
    u32 backward_end;
    bool in_air = false;
    if (!self->config)
        return false;
    if (!fn_71010fb43c(reinterpret_cast<UnkPathRequest_l0fab58*>(&request),
                       reinterpret_cast<UnkPathState_l0fab58*>(&path), &forward_end, &backward_end, &in_air))
        return false;
    const UnkPolygon2D& ground = path.Polygon();
    if (EdgeCount_l7d1b80(ground) == 0)
        return false;
    if (!(fn_710035e544(reinterpret_cast<const UnkPath442*>(&path), 0) > 0.001f))
        return false;

    // The outward directions at an open line's two ends are worked out too, and dropped.
    const UnkAreaEdge_l7d1b80 first_edge = EdgeAt_l7d1b80(ground, 0);
    if (!IsClosed_l7d1b80(path))
        (void)Direction_l7d1b80(first_edge.start, first_edge.end);
    const UnkAreaEdge_l7d1b80 last_edge = EdgeAt_l7d1b80(ground, EdgeCount_l7d1b80(ground) - 1);
    if (!IsClosed_l7d1b80(path))
        (void)Direction_l7d1b80(last_edge.end, last_edge.start);

    const u32 edges = EdgeCount_l7d1b80(ground);
    const f32 outer = self->config->outer_distance;
    const f32 lower = self->config->lower_distance;
    const f32 inner = self->config->inner_distance < -0.001f ? outer : self->config->inner_distance;
    for (u32 i = 0; i < edges; ++i) {
        const UnkAreaEdge_l7d1b80 edge = EdgeAt_l7d1b80(ground, i);
        UnkAreaEdge_l7d1b80 previous;
        if (i != 0)
            previous.Set(EdgeAt_l7d1b80(ground, i - 1));
        else if (IsClosed_l7d1b80(path))
            previous.Set(EdgeAt_l7d1b80(ground, edges - 1));
        else
            previous.Set(edge);
        const UnkVec2Result normal = edge.Normal();
        const UnkVec2Result previous_normal = previous.Normal();
        const f32 start_x = edge.start.x;
        const f32 start_y = edge.start.y;
        const f32 mean_x = (normal.x + previous_normal.x) * 0.5f;
        const f32 mean_y = (normal.y + previous_normal.y) * 0.5f;
        const f32 distance = mean_y > 0.0f || lower < -0.001f ? outer : lower;
        const f32 outer_x = mean_x * distance;
        const f32 outer_y = mean_y * distance;
        shape->outer.Add(start_x + outer_x, start_y + outer_y);
        const f32 inner_x = inner * mean_x;
        const f32 inner_y = inner * mean_y;
        shape->inner.Add(start_x + inner_x, start_y + inner_y);
        if (i == edges - 1) {
            shape->outer.Add(edge.end.x + outer_x, edge.end.y + outer_y);
            shape->inner.Add(edge.end.x + inner_x, edge.end.y + inner_y);
        }
    }
    shape->field_0x90 = shape->outer.count;
    if (IsClosed_l7d1b80(path)) {
        shape->outer.Close();
        shape->inner.Close();
    }
    return true;
}
