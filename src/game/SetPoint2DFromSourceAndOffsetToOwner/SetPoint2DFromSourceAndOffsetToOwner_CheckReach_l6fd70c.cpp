// Unit 1118: walks the kept request's points, recording the distance (in the plane) of the nearest one its
// first callback accepts, and stops at the first one within reach that its second callback accepts, putting
// the owner on it (fn_7100d7d0a0) when it lies behind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU83.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

template <class T>
struct UnkCopiedVector;
struct UnkThreeWords;

// The points: assigned out of line, freed when they go out of scope.
struct UnkReachPoints_l6fd70c : base::global::CRntVector<base::math::Vector3> {
    UnkReachPoints_l6fd70c() : CRntVector(15) {}
    ~UnkReachPoints_l6fd70c() { Free(); }
    UnkReachPoints_l6fd70c& operator=(const UnkReachPoints_l6fd70c& other) {
        fn_71000cbcf0(reinterpret_cast<UnkCopiedVector<UnkThreeWords>*>(this),
                      reinterpret_cast<const UnkCopiedVector<UnkThreeWords>*>(&other));
        return *this;
    }
};

// The x and y of a point (fn_710007b430).
struct UnkInPlane_l6fd70c : CVector2D {
    explicit UnkInPlane_l6fd70c(const base::math::Vector3& v) {
        fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v));
    }
};

// A callback asked about a point, with the context it is called with.
struct UnkPointCallback_l6fd70c {
    void* context;
    bool (*fn)(void* context, const CVector3D* point);

    bool Call(CVector3D point) const { return fn(context, &point); }
};
struct UnkOptPointCallback_l6fd70c {
    UnkPointCallback_l6fd70c value;
    bool has;
};

struct UnkReachOwner_l6fd70c {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38

    // Turns towards a point.
    void vf_0xd0(const base::math::Vector3* point, bool flag) {
        reinterpret_cast<void (*)(UnkReachOwner_l6fd70c*, const base::math::Vector3*, bool)>(vtable[0xd0 / 8])(
            this, point, flag);
    }
};

struct UnkReachParams_l6fd70c {
    u8 pad_0x0[0x64];
    f32 reach;  // 0x64
};

struct UnkReachState_l6fd70c {
    u8 pad_0x0[0x30];
    UnkReachOwner_l6fd70c* owner;  // 0x30
    u8 pad_0x38[0x18];
    f32 field_0x50;
    u8 pad_0x54[0x14];
    UnkReachParams_l6fd70c* params;  // 0x68
    u8 pad_0x70[0x74];
    CVector2D forward;  // 0xe4
    u8 pad_0xec[0x60];
    f32 reach;  // 0x14c
    bool has_reach;
    u8 pad_0x151[0x57];
    UnkOptPointCallback_l6fd70c accept;   // 0x1a8
    UnkOptPointCallback_l6fd70c nearest;  // 0x1c0
    UnkReachPoints_l6fd70c points;        // 0x1d8
    bool has_points;                      // 0x200
    u8 pad_0x201[0x12a9f];
    f32 nearest_dist;  // 0x12ca0
};
static_assert(__builtin_offsetof(UnkReachState_l6fd70c, points) == 0x1d8, "points");
static_assert(__builtin_offsetof(UnkReachState_l6fd70c, nearest_dist) == 0x12ca0, "nearest_dist");

bool fn_71006fd70c(UnkReachState_l6fd70c* self) {
    UnkReachPoints_l6fd70c points;
    if (self->has_points)
        points = self->points;
    if (!self->has_points || !self->nearest.has || !self->accept.has)
        return false;
    const f32& default_reach = self->params->reach;
    const f32& reach = self->has_reach ? self->reach : default_reach;
    f32 reach_sq = reach * reach;
    UnkPointCallback_l6fd70c nearest = self->nearest.value;
    UnkPointCallback_l6fd70c accept = self->accept.value;
    for (base::math::Vector3 point : points) {
        UnkInPlane_l6fd70c flat(point);
        UnkInPlane_l6fd70c owner_flat(self->owner->xform.GetTranslation());
        CVector2D offset = base::math::operator-(flat, owner_flat);
        f32 dist_sq = base::math::LengthSq(offset);
        f32 dist = sqrtf(dist_sq);
        if (nearest.fn && nearest.Call(reinterpret_cast<const CVector3D&>(point)) && dist < self->nearest_dist)
            self->nearest_dist = dist;
        if (accept.fn && dist_sq - 0.001f <= reach_sq && accept.Call(reinterpret_cast<const CVector3D&>(point))) {
            if (base::math::Dot(offset, self->forward) < 0.0f) {
                self->field_0x50 = 0.0f;
                self->owner->vf_0xd0(&point, true);
            }
            return true;
        }
    }
    return false;
}
