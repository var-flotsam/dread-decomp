// Unit 2177: looks for the next place along the ray from the search's origin through a point: first an outline
// touched just around the point, then the first one a small circle meets when it is swept on to the end of the
// search's reach. An empty node when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkNodePoint_lc75684 : CVector2D {
    UnkNodePoint_lc75684() : CVector2D{0.0f, 0.0f} {}
    explicit UnkNodePoint_lc75684(const CVector3D& v) { fn_710007b430(this, &v); }
    UnkNodePoint_lc75684(const UnkNodePoint_lc75684& o) : CVector2D{o.x, o.y} {}
    UnkNodePoint_lc75684& operator=(const UnkNodePoint_lc75684& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

inline bool IsNear_lc75684(f32 center, f32 v, f32 distance) {
    return center - distance <= v && center + distance >= v;
}

struct UnkNode_lc75684 {
    UnkNodePoint_lc75684 pos;  // 0x0
    u32 field_0x8;
    f32 layer;  // 0xc
    void* owner;  // 0x10
    u32 field_0x18;
    UnkNodePoint_lc75684 field_0x1c;
    bool visited;  // 0x24
    bool field_0x25;

    UnkNode_lc75684()
        : field_0x8(0), layer(0.0f), owner(nullptr), field_0x18(0), visited(false), field_0x25(false) {}

    // Whether both nodes are at the same place: close by, on one layer and with one owner.
    bool IsAt(const UnkNode_lc75684& o) const {
        return IsNear_lc75684(pos.x, o.pos.x, 1.0f) && IsNear_lc75684(pos.y, o.pos.y, 1.0f) && layer == o.layer &&
               owner == o.owner;
    }
};
static_assert(sizeof(UnkNode_lc75684) == 0x28, "UnkNode_lc75684 layout");

struct UnkNodeSearch_lc75684;
struct UnkPathCopy_b0255;
bool fn_7100118ef0(UnkPathCopy_b0255* path, void* target);
UnkNode_lc75684 fn_7100c74e4c(UnkNodeSearch_lc75684* self, UnkNodePoint_lc75684 pos, void* owner, bool flag,
                              bool* found);

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164b9b0[];
// The vtable of a hit query that knows the outline the ray starts from.
extern void* g_unk_7101aa4fd0[];

struct UnkRay_lc74e4c {
    u8 pad_0x0[0x150];
    CVector2D origin;     // 0x150
    CVector2D direction;  // 0x158
    u8 pad_0x160[0x8];
    u32 mask;       // 0x168
    f32 reach;      // 0x16c
    UnkTree* tree;  // 0x170
    u8 pad_0x178[0x5f40 - 0x178];
    void* target;  // 0x5f40
};
static_assert(__builtin_offsetof(UnkRay_lc74e4c, target) == 0x5f40, "UnkRay_lc74e4c layout");

// What a hit lies in; kind 0x10 holds a pool of outlines.
struct UnkWorld_lc74e4c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();  // its kind
    UnkPool_0x48* Outlines() { return reinterpret_cast<UnkPool_0x48*>(outlines); }

    u8 pad_0x8[0xa0];
    u8 outlines[8];  // 0xa8
};

struct UnkWorldOwner_lc74e4c {
    u8 pad_0x0[0x158];
    UnkWorld_lc74e4c* world;  // 0x158
};

struct UnkHitObject_lc74e4c : base::RefCounted {
    UnkWorldOwner_lc74e4c* owner;  // 0x10
};

struct UnkHitRef_lc74e4c {
    UnkHitObject_lc74e4c* ptr;

    UnkHitRef_lc74e4c() : ptr(nullptr) {}
    UnkHitRef_lc74e4c(const UnkHitRef_lc74e4c& o) : ptr(o.ptr) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkHitRef_lc74e4c() {
        if (UnkHitObject_lc74e4c* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};


struct UnkHitVec_lc74e4c : CVector3D {
    UnkHitVec_lc74e4c() : CVector3D{0.0f, 0.0f, 0.0f} {}
};

struct UnkHit_lc74e4c {
    UnkHitRef_lc74e4c object;
    UnkHitRef_lc74e4c field_0x8;
    u32 handle;
    UnkHitVec_lc74e4c point;       // 0x14
    UnkHitVec_lc74e4c field_0x20;
    UnkHitVec_lc74e4c normal;      // 0x2c
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_lc74e4c() : handle(-1), field_0x38(0), flags(0), field_0x40(0) {}
};

// Where the ray starts and the outline it starts from, which the query leaves out.
struct UnkRayStart_lc74e4c {
    CVector3D pos;
    void* owner;

    void Set(CVector2D p, void* new_owner) {
        pos.x = p.x;
        pos.y = p.y;
        pos.z = 0.0f;
        owner = new_owner;
    }
};

// What the tree's queries fill in: the hit.
struct UnkHitQuery_lc74e4c {
    void** vtable;
    UnkHit_lc74e4c hit;

    UnkHitQuery_lc74e4c() {}
    ~UnkHitQuery_lc74e4c() { vtable = g_unk_7101a20ed8 + 2; }
};

// The nearest hit from a start.
struct UnkQuery_lc74e4c : UnkHitQuery_lc74e4c {
    bool field_0x50;
    UnkRayStart_lc74e4c start;  // 0x58

    UnkQuery_lc74e4c(CVector2D pos, void* owner) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        start.Set(pos, owner);
    }
};
static_assert(__builtin_offsetof(UnkQuery_lc74e4c, start) == 0x58, "UnkQuery_lc74e4c layout");

// The same, leaving out hits by the start as well.
struct UnkTouchQuery_lc74e4c : UnkQuery_lc74e4c {
    bool field_0x70;
    UnkRayStart_lc74e4c touch;  // 0x78

    UnkTouchQuery_lc74e4c(CVector2D pos, void* owner) : UnkQuery_lc74e4c(pos, owner) {
        vtable = g_unk_7101aa4fd0 + 2;
        field_0x70 = false;
        touch.Set(pos, owner);
    }
};
static_assert(sizeof(UnkTouchQuery_lc74e4c) == 0x90, "UnkTouchQuery_lc74e4c layout");

static inline CVector2D Add(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x + b.x, a.y + b.y};
}

static inline CVector2D Sub(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x - b.x, a.y - b.y};
}

static inline CVector2D Scale(const CVector2D& v, f32 s) {
    return CVector2D{v.x * s, v.y * s};
}

static inline f32 Length(const CVector2D& v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}

// Scales the vector to unit length; a zero vector stays as it is.
static inline void Normalize(CVector2D& v) {
    const f32 length = Length(v);
    if (length != 0.0f) {
        v.x /= length;
        v.y /= length;
    }
}

// The 3D vector's x and y.
static inline CVector2D Flat(const CVector3D& v) {
    CVector2D flat;
    fn_710007b430(&flat, &v);
    return flat;
}

// A segment with its extent, as the tree's query takes it.
struct UnkCast_lc74e4c {
    CVector2D from;
    CVector2D to;
    CVector2D delta;

    UnkCast_lc74e4c(const CVector2D& a, const CVector2D& b) : from(a), to(b), delta(Sub(b, a)) {}
};

// The whole number nearest to x, halves away from zero.
static inline f32 Round(f32 x) {
    return x >= 0.0f ? floorf(x + 0.5f) : ceilf(x - 0.5f);
}

// x * scale rounded to a whole number, times `step`.
static inline f32 RoundTo(f32 x, f32 scale, f32 step) {
    return Round(x * scale) * step;
}

// x rounded to a millionth near +-1, to a thousandth elsewhere.
static inline f32 Quantize(f32 x) {
    if (x > 0.97f || x < -0.97f)
        x = RoundTo(x, 1000000.0f, 0.000001f);
    else
        x = RoundTo(x, 1000.0f, 0.001f);
    return x;
}

// Places the node at a point of an outline; its layer is the cosine of its angle from the search's direction.
static inline const UnkNode_lc75684& Place(UnkNode_lc75684& node, const UnkRay_lc74e4c* self, CVector2D pos,
                                           void* outline, u32 index) {
    CVector2D d;
    d.x = pos.x - self->origin.x;
    d.y = pos.y - self->origin.y;
    Normalize(d);
    node.layer = Quantize(d.x * self->direction.x + d.y * self->direction.y);
    node.pos.x = pos.x;
    node.pos.y = pos.y;
    node.owner = outline;
    node.field_0x18 = index;
    node.field_0x25 = true;
    return node;
}

UnkNode_lc75684 fn_7100c74e4c(UnkNodeSearch_lc75684* search, UnkNodePoint_lc75684 pos, void* owner, bool flag,
                              bool* found) {
    const UnkRay_lc74e4c* self = reinterpret_cast<const UnkRay_lc74e4c*>(search);
    const f32 to_x = self->origin.x - pos.x;
    const f32 to_y = self->origin.y - pos.y;
    const f32 distance = sqrtf(to_x * to_x + to_y * to_y);
    CVector2D dir;
    dir.x = pos.x - self->origin.x;
    dir.y = pos.y - self->origin.y;
    const f32 reach = self->reach;
    Normalize(dir);

    const CVector2D margin = Scale(dir, 5.0f);
    const UnkCast_lc74e4c around(Sub(pos, margin), Add(margin, pos));
    UnkTouchQuery_lc74e4c touched(pos, owner);
    if (fn_7100d5c518(self->tree, self->mask, reinterpret_cast<const UnkBox*>(&around), &touched, 2) && flag) {
        const UnkHitRef_lc74e4c object = touched.hit.object;
        const UnkHitRef_lc74e4c other = touched.hit.field_0x8;
        const u32 handle = touched.hit.handle;
        UnkWorld_lc74e4c* world = object.ptr->owner->world;
        if ((world != nullptr) & (world->vf_0x18() == 0x10)) {
            UnkStruct_0x48* outline = ResolveHandleToPoolSlot(world->Outlines(), handle);
            const u32 index = handle & 0xffff;
            if (!fn_7100118ef0(reinterpret_cast<UnkPathCopy_b0255*>(outline), self->target)) {
                const CVector2D point = {touched.hit.point.x, touched.hit.point.y};
                UnkNode_lc75684 blank;
                UnkNode_lc75684 node = Place(blank, self, point, outline, index);
                *found = true;
                return node;
            }
        }
    }

    const CVector2D way = Scale(dir, (reach - distance) * 2.0f);
    UnkQuery_lc74e4c swept(pos, nullptr);
    UnkLavaDropsShape_A2_b71 shape(g_unk_710164b9b0, 1.0f);
    const CVector2D end = Add(way, pos);
    const CVector2D start = Add(dir, pos);
    const CVector2D delta = Sub(end, start);
    Matrix44 xf = {};
    xf.m[15] = 1.0f;
    xf.m[10] = 1.0f;
    xf.m[5] = 1.0f;
    xf.m[0] = 1.0f;
    xf.m[3] = start.x;
    xf.m[7] = start.y;
    xf.m[11] = 0.0f;
    if (SweepShapeAgainstCollisionTree(self->tree, self->mask, reinterpret_cast<UnkShape*>(&shape),
                                       reinterpret_cast<const UnkMtx44*>(&xf), reinterpret_cast<const Vec2*>(&delta),
                                       &swept, false)) {
        const UnkHitRef_lc74e4c object = swept.hit.object;
        const UnkHitRef_lc74e4c other = swept.hit.field_0x8;
        const u32 handle = swept.hit.handle;
        UnkWorld_lc74e4c* world = object.ptr->owner->world;
        if ((world != nullptr) & (world->vf_0x18() == 0x10)) {
            const CVector3D& normal = swept.hit.normal;
            UnkStruct_0x48* outline = ResolveHandleToPoolSlot(world->Outlines(), handle);
            const u32 index = handle & 0xffff;
            const CVector2D point = {swept.hit.point.x, swept.hit.point.y};
            // The circle's edge met the outline there; find where the ray itself does, from just outside it.
            const CVector2D from = Add(point, Flat(normal));
            const UnkCast_lc74e4c into(from, Add(Scale(dir, 2.0f), from));
            UnkQuery_lc74e4c met(pos, nullptr);
            const bool hit =
                fn_7100d5c518(self->tree, self->mask, reinterpret_cast<const UnkBox*>(&into), &met, 2);
            CVector2D place = point;
            if (hit) {
                place.x = met.hit.point.x;
                place.y = met.hit.point.y;
            }
            UnkNode_lc75684 node;
            return Place(node, self, place, outline, index);
        }
    }
    return UnkNode_lc75684();
}
