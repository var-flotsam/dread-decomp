// UnkTU811 (CEmmyAIComponent's unit): picks the search point of a navigation cell that the E.M.M.I. goes to.
// Points it would have to turn round for are set aside, unless the target is close and stands with its feet
// towards the E.M.M.I.; the first point met is kept as the fallback. Null when the cell has none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU367.h"
#include "game/UnkTU55.h"
#include "game/UnkTU811.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkVec3;

Vector3 fn_7100ad0098(const CVector2D& v);  // The point in space: z is 0.

struct UnkSearchPoint_l555ff4 {
    CVector2D position;
    u8 pad_0x8[0x10];
    UnkNavMeshCell* cell;  // 0x18
    u8 pad_0x20[0x60];
};
static_assert(sizeof(UnkSearchPoint_l555ff4) == 0x80, "layout");

struct UnkSearchPoints_l555ff4 {
    u8 pad_0x0[0x30];
    UnkSearchPoint_l555ff4* data;  // 0x30
    u32 count;                     // 0x38

    UnkSearchPoint_l555ff4* begin() { return data; }
    UnkSearchPoint_l555ff4* end() { return data + count; }
};

struct UnkSearchMovement_l555ff4;
struct UnkSearchMovementVtable_l555ff4 {
    void* pad_0x0[0x280 / 8];
    Vector3 (*GetUp)(UnkSearchMovement_l555ff4* self);  // 0x280
};

struct UnkSearchMovement_l555ff4 {
    UnkSearchMovementVtable_l555ff4* vtable;
};

struct UnkSearchActor_l555ff4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f8 - 0x94];
    UnkSearchMovement_l555ff4* movement;  // 0x1f8
    u8 pad_0x200[0x37c - 0x200];
    f32 radius;  // 0x37c

    CVector3D Position() const { return CVector3D{xform.m[0][3], xform.m[1][3], xform.m[2][3]}; }
};
static_assert(__builtin_offsetof(UnkSearchActor_l555ff4, radius) == 0x37c, "layout");

// A counted reference to an actor's weak handle.
struct UnkSearchActorRef_l555ff4 {
    WeakHandle* handle;

    UnkSearchActorRef_l555ff4(const UnkSearchActorRef_l555ff4& other) : handle(nullptr) {
        if (WeakHandle* h = other.handle) {
            ++h->ref_count;
            handle = h;
        }
    }
    ~UnkSearchActorRef_l555ff4() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }

    UnkSearchActor_l555ff4* Get() const {
        return handle ? reinterpret_cast<UnkSearchActor_l555ff4*>(handle->target) : nullptr;
    }
    UnkSearchActor_l555ff4* operator->() const { return Get(); }
};

struct UnkSearchFilter_l555ff4 {
    u8 pad_0x0[0x58];
    UnkSearchActorRef_l555ff4 target;  // 0x58
    u32 cell_flags;                    // 0x60

    UnkSearchActorRef_l555ff4 Target() const { return target; }
};

struct UnkSearch_l555ff4 {
    UnkSearchPoints_l555ff4* points;
    bool picky;    // 0x8: cleared, the first point met will do
    u32 attempts;  // 0xc
    UnkSearchPoint_l555ff4* fallback;  // 0x10
    bool has_ahead;                    // 0x18: the fallback is a point ahead
    base::global::CRntVector<UnkSearchPoint_l555ff4*> rejected;  // 0x20
};

struct UnkSearchContext_l555ff4 {
    u8 pad_0x0[0x611];
    bool field_0x611;
};

struct UnkEmmyAI_l555ff4 {
    u8 pad_0x0[0x30];
    UnkSearchActor_l555ff4* owner;  // 0x30
    u8 pad_0x38[0x296c0 - 0x38];
    UnkSearch_l555ff4 search;  // 0x296c0
    u8 pad_0x29708[0x29ee0 - 0x29708];
    UnkSearchContext_l555ff4* context;  // 0x29ee0
};
static_assert(__builtin_offsetof(UnkEmmyAI_l555ff4, context) == 0x29ee0, "layout");

static inline const CVector3D& AsCVector_l555ff4(const Vector3& v) {
    return reinterpret_cast<const CVector3D&>(v);
}

static inline UnkHeading2D Flat_l555ff4(const Vector3& v) {
    return UnkHeading2D(AsCVector_l555ff4(v));
}

static inline Vector3 UpAxis_l555ff4(const base::math::Matrix44& m) {
    return Vector3(m.m[1], m.m[5], m.m[9]);
}

static inline Vector3 ForwardAxis_l555ff4(const base::math::Matrix44& m) {
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

// The way the path between two points sets out.
static inline UnkHeading2D PathHeading_l555ff4(UnkEmmyAI_l555ff4* self, const CVector2D& from, const CVector2D& to) {
    return fn_710055657c(reinterpret_cast<UnkEmmyAI_l51aaec*>(self), &from, &to, false);
}

static inline CVector2D Normalized_l555ff4(const CVector2D& v) {
    f32 length = base::math::Length(v);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        return CVector2D{v.x * inverse, v.y * inverse};
    }
    return v;
}

static inline void Normalize_l555ff4(CVector2D& v) {
    f32 length = base::math::Length(v);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        v.x = v.x * inverse;
        v.y = v.y * inverse;
    }
}

static inline bool Contains_l555ff4(const base::global::CRntVector<UnkSearchPoint_l555ff4*>& points,
                                    const UnkSearchPoint_l555ff4* point) {
    u32 count = points.count;
    for (u32 i = 0; i < count; ++i) {
        if (points.data[i] == point)
            return true;
    }
    return false;
}

UnkSearchPoint_l555ff4* fn_7100555ff4(UnkEmmyAI_l555ff4* self, UnkNavMeshCell* cell, UnkSearchFilter_l555ff4* filter) {
    if (!self->search.points)
        return nullptr;
    if (!fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(cell), filter->cell_flags))
        return nullptr;
    if (fn_71002b005c(cell) && !self->context->field_0x611)
        return nullptr;

    for (UnkSearchPoint_l555ff4& point : *self->search.points) {
        if (!point.cell || point.cell != cell)
            continue;
        if (!self->search.fallback)
            self->search.fallback = &point;
        if (Contains_l555ff4(self->search.rejected, &point))
            continue;
        if (!self->search.picky || --self->search.attempts == 0)
            return self->search.fallback;

        bool faces = false;
        if (filter->Target().Get()) {
            UnkHeading2D offset =
                UnkHeading2D(AsCVector_l555ff4(fn_7100ad0098(point.position)) - filter->Target()->Position());
            UnkHeading2D up = Flat_l555ff4(UpAxis_l555ff4(filter->Target()->xform.GetMatrix()));
            f32 radius = self->owner->radius;
            if (UnkSearchMovement_l555ff4* movement = filter->Target()->movement) {
                Vector3 axis = movement->vtable->GetUp(movement);
                fn_710007b444(&up, reinterpret_cast<const UnkVec3*>(&axis));
            }
            if (base::math::LengthSq(offset) < radius * radius)
                faces = base::math::Dot(CVector2D{-up.x, -up.y}, Normalized_l555ff4(offset)) > 0.9;
        }

        UnkHeading2D heading =
            PathHeading_l555ff4(self, Flat_l555ff4(self->owner->xform.GetTranslation()), point.position);
        bool forward =
            base::math::Dot(heading, Flat_l555ff4(ForwardAxis_l555ff4(self->owner->xform.GetMatrix()))) >= 0.3f;
        bool wanted = faces || forward;
        if (!wanted) {
            self->search.rejected.PushBack(&point);
            continue;
        }

        CVector2D direction = point.position - Flat_l555ff4(self->owner->xform.GetTranslation());
        Normalize_l555ff4(direction);
        bool ahead =
            base::math::Dot(direction, Flat_l555ff4(ForwardAxis_l555ff4(self->owner->xform.GetMatrix()))) >= 0.3f;
        if (faces | ahead)
            return &point;
        if (!self->search.has_ahead) {
            self->search.has_ahead = true;
            self->search.fallback = &point;
        }
    }
    return nullptr;
}
