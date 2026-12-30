// behaviortree::CChaseTargetAction's unit (471): picks the side of its target the chaser is to attack from. It
// sweeps the chaser's circle up both sides of the target and keeps a side that is free and inside the AI's outline.
#include <math.h>

#include "base/UnkDestructors.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU365.h"
#include "game/UnkTU55.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkChaseAction_ovb0132;
bool fn_710037bb64(UnkChaseAction_ovb0132* self, CVector3D* a, f32* b, CVector3D* c);

// The kind of limits asked for (an 8-byte slot).
struct UnkBigFistKind_ovb0050 {
    u32 value;
    u32 unk_0x4;
};

// A point in the plane, made from or set to a 3D point's projection.
struct UnkPoint2D_l37bb64 : CVector2D {
    UnkPoint2D_l37bb64(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    UnkPoint2D_l37bb64(const UnkPoint2D_l37bb64& other) {
        y = other.y;
        x = other.x;
    }
    UnkPoint2D_l37bb64& operator+=(const UnkPoint2D_l37bb64& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    UnkPoint2D_l37bb64& operator*=(f32 s) {
        x *= s;
        y *= s;
        return *this;
    }
    explicit UnkPoint2D_l37bb64(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
    UnkPoint2D_l37bb64& operator=(const UnkPoint2D_l37bb64& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
    UnkPoint2D_l37bb64& operator=(const Vector3& v) {
        fn_710007b444(this, reinterpret_cast<const UnkVec3*>(&v));
        return *this;
    }
};

// A reference to a counted object, released when the count drops to zero.
struct UnkChaseRef_l37bb64 {
    base::RefCounted* ptr;

    UnkChaseRef_l37bb64() : ptr(nullptr) {}
    ~UnkChaseRef_l37bb64() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkChaseVec_l37bb64 {
    f32 x, y, z;

    UnkChaseVec_l37bb64(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkChaseHit_l37bb64 {
    UnkChaseRef_l37bb64 object;
    UnkChaseRef_l37bb64 field_0x8;
    s32 id;
    UnkChaseVec_l37bb64 point;
    UnkChaseVec_l37bb64 field_0x20;
    UnkChaseVec_l37bb64 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkChaseHit_l37bb64()
        : id(-1),
          point(0.0f, 0.0f, 0.0f),
          field_0x20(0.0f, 0.0f, 0.0f),
          normal(0.0f, 0.0f, 0.0f),
          fraction(0),
          flags(0),
          field_0x40(0) {}
};
static_assert(sizeof(UnkChaseHit_l37bb64) == 0x48, "UnkChaseHit_l37bb64 layout");

// The hit query a sweep fills.
struct UnkChaseQuery_l37bb64 {
    void** vtable;
    UnkChaseHit_l37bb64 hit;
    bool field_0x50;

    UnkChaseQuery_l37bb64() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkChaseQuery_l37bb64() { vtable = g_unk_7101a20ed8 + 2; }
};

// What the side search fills.
struct UnkChaseSearchOut_l37bb64 {
    CVector2D a;
    CVector2D b;
    f32 distance;

    UnkChaseSearchOut_l37bb64() : a{0.0f, 0.0f}, b{0.0f, 0.0f}, distance(-1.0f) {}
};

// The target: its transform is all that is read through this.
struct UnkChaseTarget_l37bb64 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkChaseTuning_l37bb64 {
    u8 pad_0x0[0x128];
    f32 slope;   // 0x128, degrees from the horizontal
    f32 radius;  // 0x12c
    f32 margin;  // 0x130
};

struct UnkChaseAI_l37bb64 {
    u8 pad_0x0[0x68];
    u8 follower[8];  // 0x68, the path follower and its outline
    u8 pad_0x70[0x1610 - 0x70];
    UnkChaseTuning_l37bb64* tuning;  // 0x1610
};

struct UnkChaseMovement_l37bb64 {
    u8 pad_0x0[0x58];
    Vector3 direction;  // 0x58
    u8 pad_0x64[0x3c8 - 0x64];
    u32 mask;  // 0x3c8
    u8 pad_0x3cc[0x1c08 - 0x3cc];
    bool field_0x1c08;
};

// The object the last hit was on.
struct UnkChaseHitObject_l37bb64 : base::RefCounted {
    void* target;  // 0x10
};

struct UnkChaseAction_l37bb64 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x78 - 0x20];
    UnkChaseHitObject_l37bb64* hitObject;  // 0x78
    u8 pad_0x80[0xc];
    f32 hitX;  // 0x8c
    u8 pad_0x90[0xd0 - 0x90];
    CVector3D destination;  // 0xd0
};
static_assert(__builtin_offsetof(UnkChaseAction_l37bb64, destination) == 0xd0, "layout");

// The circle the chaser is swept as.
struct UnkChaseCircle_l37bb64 : UnkLavaDropsShape_A2_b71 {
    UnkChaseCircle_l37bb64(const CVector2D& center, f32 radius)
        : UnkChaseCircle_l37bb64(Vector3(center.x, center.y, 0.0f), radius) {}
    UnkChaseCircle_l37bb64(const Vector3& center, f32 radius) : UnkLavaDropsShape_A2_b71(&center, radius) {}
};

// An actor's position alone.
struct UnkChasePlaced_l37bb64 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0x54 - 0x48];
    f32 y;
    u8 pad_0x58[0x64 - 0x58];
    f32 z;
};

static inline Vector3 PositionOf(const UnkChasePlaced_l37bb64* actor) { return Vector3(actor->x, actor->y, actor->z); }

static inline Vector3 PositionOf(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// The direction the actor faces: the third column of its transform.
static inline Vector3 FacingOf(const UnkActor* actor) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

// Where the target stands, at the x of the obstacle in between if there is one.
static inline UnkPoint2D_l37bb64 ChasePoint(const UnkChaseAction_l37bb64* self) {
    UnkPoint2D_l37bb64 point(PositionOf(self->actor));
    if (UnkActor* target = fn_7100d7c990(self->actor)) {
        point = PositionOf(target);
        if (self->hitObject && self->hitObject->target)
            point.x = self->hitX;
    }
    return point;
}

// The downward direction turned by `angle`.
static inline void TurnDown(UnkPoint2D_l37bb64& direction, f32 angle) {
    const UnkVec2Result turned = RotateVec2ByAngle(reinterpret_cast<const UnkVec2Result&>(direction), angle);
    direction.y = turned.y;
    direction.x = turned.x;
    base::math::Normalize(direction);
}

// Whether the circle moved by `delta` hits something.
static inline bool Sweep(UnkTree* tree, const UnkChaseMovement_l37bb64* movement, UnkLavaDropsShape_A2_b71& circle,
                         const CVector2D& delta, UnkChaseQuery_l37bb64& query) {
    return base::math::LengthSq(delta) > 0.001f &&
           SweepShapeAgainstCollisionTree(tree, movement->mask, reinterpret_cast<UnkShape*>(&circle),
                                          reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680),
                                          reinterpret_cast<const Vec2*>(&delta), &query, false);
}

// The target's turn about the vertical.
static inline f32 AngleOf(UnkChaseTarget_l37bb64* target) { return target->xform.GetAngle().y; }

// How long a line at `angle` from the vertical is between two heights, and 10 more.
static inline f32 SlantLength(f32 top, f32 bottom, f32 angle) {
    const f32 slant = cosf(angle);
    if (slant > 0.001f)
        return (top - bottom) / slant + 10.0f;
    return 0.0f;
}

static inline void Set(CVector3D* out, const Vector3& v) { *reinterpret_cast<Vector3*>(out) = v; }

static inline Vector3 Minus(const CVector3D& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }

static inline bool IsNearZero(f32 v) { return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f; }

static inline bool Limits(UnkChaseAI_l37bb64* ai, u32 which, Vector3* min, Vector3* max) {
    UnkBigFistKind_ovb0050 kind;
    kind.value = which;
    return fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(ai), &kind,
                         reinterpret_cast<UnkBigFistLimit_ovb0050*>(min),
                         reinterpret_cast<UnkBigFistLimit_ovb0050*>(max));
}

static inline UnkChaseAI_l37bb64* AIOf(const UnkChaseAction_l37bb64* self) {
    return self->actor ? static_cast<UnkChaseAI_l37bb64*>(self->actor->field_0x240) : nullptr;
}

static inline UnkActor* TargetOf(const UnkChaseAction_l37bb64* self) {
    return self->actor ? fn_7100d7c990(self->actor) : nullptr;
}

static inline UnkChaseMovement_l37bb64* MovementOf(const UnkChaseAction_l37bb64* self) {
    return self->actor ? static_cast<UnkChaseMovement_l37bb64*>(self->actor->field_0x218) : nullptr;
}

// The plane point as a 3D one.
static inline Vector3 To3D(const CVector2D& v) { return Vector3(v.x, v.y, 0.0f); }

// Puts the plane point in a 3D one, as whole words.
static inline void SetPoint(CVector3D* out, const CVector2D& v) {
    reinterpret_cast<u32*>(out)[0] = reinterpret_cast<const u32*>(&v)[0];
    reinterpret_cast<u32*>(out)[1] = reinterpret_cast<const u32*>(&v)[1];
    out->z = 0.0f;
}

bool fn_710037bb64(UnkChaseAction_ovb0132* action, CVector3D* offset, f32* reach, CVector3D* point) {
    UnkChaseAction_l37bb64* self = reinterpret_cast<UnkChaseAction_l37bb64*>(action);
    UnkChaseAI_l37bb64* ai = AIOf(self);
    UnkChaseTuning_l37bb64* tuning = ai ? ai->tuning : nullptr;
    UnkActor* target = TargetOf(self);
    void* targetMovement = target ? target->field_0x208 : nullptr;
    UnkChaseMovement_l37bb64* movement = MovementOf(self);

    {
        Vector3 min = PositionOf(reinterpret_cast<const UnkChasePlaced_l37bb64*>(self->actor));
        Vector3 max = min;
        if (!movement || !target || !tuning || !ai || !Limits(ai, 2, &min, &max))
            return false;
        UnkPoint2D_l37bb64 aim(PositionOf(target));
        aim = ChasePoint(self);
        UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
        UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;
        if (tree) {
            const f32 angle = (f32)((90.0f - tuning->slope) * 3.141592653589793 / 180.0);
            const f32 radius = tuning->radius;
            const UnkPoint2D_l37bb64 down(0.0f, -1.0f);
            UnkPoint2D_l37bb64 rightward = down;
            TurnDown(rightward, angle);
            UnkPoint2D_l37bb64 leftward = down;
            TurnDown(leftward, -angle);

            // Where the path to the target stops.
            UnkPoint2D_l37bb64 stop(0.0f, 0.0f);
            u32 forward;
            bool blocked;
            s32 edgeFrom = -1;
            s32 edgeTo = -1;
            f32 distance = -1.0f;
            UnkChaseSearchOut_l37bb64 out;
            if (!fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(ai->follower),
                               &static_cast<const CVector2D&>(UnkPoint2D_l37bb64(PositionOf(self->actor))), &aim,
                               &static_cast<const CVector2D&>(UnkPoint2D_l37bb64(movement->direction)),
                               &static_cast<const CVector2D&>(UnkPoint2D_l37bb64(FacingOf(self->actor))),
                               movement->field_0x1c08, &stop, &forward, 0.0f, &blocked,
                               reinterpret_cast<f32*>(&edgeFrom), reinterpret_cast<f32*>(&edgeTo),
                               reinterpret_cast<u32*>(&distance), reinterpret_cast<UnkAIPathSearchOut*>(&out),
                               std::function<void()>()))
                return true;

            // Sweep the circle from above the target down both sides as far as the stop's height.
            UnkPoint2D_l37bb64 left(0.0f, 0.0f);
            UnkPoint2D_l37bb64 right(0.0f, 0.0f);
            UnkPoint2D_l37bb64 rightEnd(0.0f, 0.0f);
            UnkPoint2D_l37bb64 rightStart(0.0f, 0.0f);
            UnkPoint2D_l37bb64 leftEnd(0.0f, 0.0f);
            UnkPoint2D_l37bb64 leftStart(0.0f, 0.0f);
            const f32 length = SlantLength(aim.y, stop.y, angle);
            rightStart = aim;
            rightStart.y += 20.0f;
            rightEnd = rightward;
            rightEnd *= length;
            rightEnd += aim;
            leftStart = rightStart;
            leftEnd = leftward;
            leftEnd *= length;
            leftEnd += aim;
            UnkChaseCircle_l37bb64 circle(To3D(rightStart), radius);
            UnkPoint2D_l37bb64 delta(0.0f, 0.0f);
            if (targetMovement && fn_71009e12d0(targetMovement)) {
                if (AngleOf(reinterpret_cast<UnkChaseTarget_l37bb64*>(target)) > 0.0f) {
                    leftStart = UnkPoint2D_l37bb64(0.0f, 0.0f);
                    leftEnd = UnkPoint2D_l37bb64(0.0f, 0.0f);
                } else if (AngleOf(reinterpret_cast<UnkChaseTarget_l37bb64*>(target)) < 0.0f) {
                    rightStart = UnkPoint2D_l37bb64(0.0f, 0.0f);
                    rightEnd = UnkPoint2D_l37bb64(0.0f, 0.0f);
                }
            }

            bool rightWithin = false;
            bool rightOpen = false;
            delta = UnkPoint2D_l37bb64(rightEnd.x - rightStart.x, rightEnd.y - rightStart.y);
            UnkChaseQuery_l37bb64 rightQuery;
            if (Sweep(tree, movement, circle, delta, rightQuery)) {
                right = reinterpret_cast<const Vector3&>(rightQuery.hit.point);
                f32 apart = 3.40282347e+38f;
                const bool near = fn_71001176e8(reinterpret_cast<UnkShakernautArea_b65a4*>(ai->follower), &right,
                                                reinterpret_cast<u32*>(&apart), nullptr, 1, 3.40282347e+38f);
                rightOpen = near && apart < 10.0f;
                if (rightOpen) {
                    if (right.x > max.x) {
                        right = PositionOf(self->actor);
                        right.x = max.x;
                    } else {
                        rightWithin = true;
                    }
                }
            } else {
                right = PositionOf(self->actor);
                right.x = self->destination.x;
            }

            bool leftWithin = false;
            bool leftOpen = false;
            delta = UnkPoint2D_l37bb64(leftEnd.x - leftStart.x, leftEnd.y - leftStart.y);
            UnkChaseQuery_l37bb64 leftQuery;
            if (Sweep(tree, movement, circle, delta, leftQuery)) {
                left = reinterpret_cast<const Vector3&>(leftQuery.hit.point);
                f32 apart = 3.40282347e+38f;
                const bool near = fn_71001176e8(reinterpret_cast<UnkShakernautArea_b65a4*>(ai->follower), &left,
                                                reinterpret_cast<u32*>(&apart), nullptr, 1, 3.40282347e+38f);
                leftOpen = near && apart < 10.0f;
                if (leftOpen) {
                    if (left.x < min.x) {
                        left = PositionOf(self->actor);
                        left.x = min.x;
                    } else {
                        leftWithin = true;
                    }
                }
            } else {
                left = PositionOf(self->actor);
                left.x = self->destination.x;
            }

            // The aim point and its offset from the side picked: the open side; with both open the one within the
            // limits, or the chaser's position if both or neither are within. With neither open only an offset that is
            // still zero is set.
            if (rightOpen != leftOpen) {
                SetPoint(point, aim);
                const CVector2D& side = rightOpen ? right : left;
                const f32 sx = side.x;
                const f32 sy = side.y;
                offset->z = 0.0f;
                offset->x = aim.x - sx;
                offset->y = aim.y - sy;
                *reach = 0.0f;
            } else if (rightOpen) {
                SetPoint(point, aim);
                if ((rightWithin && !leftWithin) || (!rightWithin && leftWithin)) {
                    const CVector2D& side = rightWithin ? right : left;
                    Set(offset, Vector3(point->x - side.x, point->y - side.y, 0.0f));
                } else {
                    Set(offset, Minus(*point, PositionOf(self->actor)));
                }
                *reach = 0.0f;
            } else {
                if (IsNearZero(offset->x) && IsNearZero(offset->y) && IsNearZero(offset->z)) {
                    SetPoint(point, aim);
                    const Vector3 at = PositionOf(self->actor);
                    offset->x = aim.x - at.x;
                    offset->y = aim.y - at.y;
                    offset->z = 0.0f - at.z;
                    *reach = 0.0f;
                }
                return true;
            }
            // The open side's distance along x, plus a margin.
            if (offset->x > 0.0f && leftOpen)
                *reach = point->x - left.x;
            else if (offset->x < 0.0f && rightOpen)
                *reach = right.x - point->x;
            *reach = tuning->margin + *reach;
            return true;
        }
    }
    return false;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
