// Unit 2702 (CAIComponent): caps a requested value at a minimum while the owner stands at the near end of its
// path, close to it, or close to where its chase state is heading.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CEnemyMovement.h"
#include "game/UnkTU2702.h"
#include "types.h"

extern f32 g_unk_7101cb1dc0;
extern f32 g_unk_7101cb1dc4;

// The movement's chase state (at +0x8e8 of the movement).
struct UnkChaseState_1037bc {
    u8 pad_0x0[0x89];
    bool useHigh;  // 0x89
    u8 pad_0x8a[0x2];
    base::math::CVector2D pos;  // 0x8c
    u8 pad_0x94[0xac];
    u32 hasTarget;  // 0x140
    u8 pad_0x144[0x4];
    base::math::CVector2D target;  // 0x148
};

struct UnkMovement_1037bc {
    u8 pad_0x0[0x8e8];
    UnkChaseState_1037bc chase;  // 0x8e8
};

struct UnkOwner_1037bc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1a0];
    UnkMovement_1037bc* movement;  // 0x218
};

struct UnkPathPoint_1037bc {
    base::math::CVector2D pos;
    f32 z;
};

struct UnkAI_1037bc {
    u8 pad_0x0[0x30];
    UnkOwner_1037bc* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkPathPoint_1037bc* points;  // 0x68
    u32 count;                    // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94
    u8 pad_0x95[0x133d];
    bool checkLimits;  // 0x13d2

    // The path's points other than a closing one.
    u32 Open() const {
        bool open = closed == 0;
        return (count != 0) & open;
    }
};

// x of the path's first point.
static inline void FirstX_l1037bc(const UnkAI_1037bc* self, f32* out) {
    UnkPathPoint_1037bc* points = self->points;
    UnkSegment2D seg(points[0].pos, self->count == 1 ? points[0].pos : points[1].pos);
    *out = seg.start.x;
}

// x of the end of the path's last segment, 0 when there is none.
static inline void LastX_l1037bc(const UnkAI_1037bc* self, f32* out) {
    u32 n = self->count - self->Open();
    if (n == 0) {
        *out = 0.0f;
        return;
    }
    u32 last = n - 1;
    UnkPathPoint_1037bc* points = self->points;
    UnkSegment2D seg(points[last].pos, self->Open() ? points[n].pos : points[0].pos);
    *out = seg.end.x;
}

// x of the path's end the owner faces; false when the path has no segment (fn_71010fc39c, inlined).
static inline bool FacedEndX_l1037bc(const UnkAI_1037bc* self, f32* out) {
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    if (m.m[2] > 0) {
        if (self->count == self->Open())
            return false;
        f32 x;
        LastX_l1037bc(self, &x);
        *out = x;
    } else {
        if (self->count == self->Open())
            return false;
        FirstX_l1037bc(self, out);
    }
    return true;
}

static inline bool Within_l1037bc(f32 dx, f32 dy) {
    return dx * dx + dy * dy < g_unk_7101cb1dc4 * g_unk_7101cb1dc4;
}

static inline bool PathLimits_l1037bc(UnkAI_1037bc* self, const UnkChaseState_1037bc* chase, base::math::CVector3D* low,
                                      base::math::CVector3D* high) {
    *low = {};
    *high = {};
    u32 kind;
    if (chase) {
        kind = 1;
        if (fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(self), reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                          reinterpret_cast<UnkBigFistLimit_ovb0050*>(low),
                          reinterpret_cast<UnkBigFistLimit_ovb0050*>(high)))
            return true;
    }
    return false;
}

static inline bool NearLimit_l1037bc(UnkAI_1037bc* self, const UnkChaseState_1037bc* chase, base::math::CVector3D& low,
                                     base::math::CVector3D& high) {
    base::math::CVector2D p;
    if (!PathLimits_l1037bc(self, chase, &low, &high))
        return false;
    fn_710007b430(&p, chase->useHigh ? &high : &low);
    return Within_l1037bc(p.x - chase->pos.x, p.y - chase->pos.y);
}

static inline void NearEdge_l1037bc(UnkAI_1037bc* self, const UnkChaseState_1037bc* chase, f32 d,
                                    base::math::CVector3D& low, base::math::CVector3D& high, bool* out) {
    if (d * d < g_unk_7101cb1dc4 * g_unk_7101cb1dc4) {
        *out = true;
        return;
    }
    *out = self->checkLimits && NearLimit_l1037bc(self, chase, low, high);
}

// Whether the owner stands near the path's end at x `edge`, or near the limit the chase heads for.
static inline bool AtEnd_l1037bc(UnkAI_1037bc* self, const UnkChaseState_1037bc* chase, f32 edge,
                                 base::math::CVector3D& low, base::math::CVector3D& high) {
    f32 x = self->owner->transform.m[3];
    if (fabsf(x - edge) > -0.001f) {
        bool near;
        NearEdge_l1037bc(self, chase, x - edge, low, high, &near);
        return near;
    }
    return false;
}

f32 fn_71011037bc(UnkAI_1037bc* self, const base::math::CVector3D* request) {
    f32 value = request->z;
    UnkMovement_1037bc* movement = self->owner->movement;
    UnkChaseState_1037bc* chase = movement && fn_71010cc3a4(movement) == 1 ? &movement->chase : nullptr;
    if (!(g_unk_7101cb1dc0 < value))
        return value;

    base::math::CVector3D low;
    base::math::CVector3D high;
    f32 edge;
    bool near = FacedEndX_l1037bc(self, &edge) && AtEnd_l1037bc(self, chase, edge, low, high);
    if (!near && chase && chase->hasTarget != 0)
        near |= Within_l1037bc(chase->target.x - chase->pos.x, chase->target.y - chase->pos.y);
    return near ? g_unk_7101cb1dc0 : value;
}
