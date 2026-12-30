// build-flags: debug-info
// Unit 437 (CAimComponent): steps the aim record for the stick's direction: the direction and angle, eased back
// towards the plain angle or snapped, and the first thing the aim hits. Returns the angle, up from the way the
// owner faces. The bits of `mode` choose the steps.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/UnkTU53.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkAimTurn_ovb0198g;
struct UnkAimTarget_ovb0198f;
struct UnkMovedRecord;
void fn_7100347a70(UnkAimTurn_ovb0198g* self, f32* out, f32 step, f32 b, bool flag);
bool fn_710033fe10(UnkAimTarget_ovb0198f* target);
UnkMovedRecord* fn_71003478c4(UnkMovedRecord* self, UnkMovedRecord* other);

// An angle in radians, copied as a word.
struct UnkAngle_l3460ec {
    f32 radians;

    explicit UnkAngle_l3460ec(f32 radians_) : radians(radians_) {}
    UnkAngle_l3460ec(const UnkAngle_l3460ec& other) { *this = other; }
    UnkAngle_l3460ec& operator=(const UnkAngle_l3460ec& other) {
        reinterpret_cast<u32&>(radians) = reinterpret_cast<const u32&>(other.radians);
        return *this;
    }
};

// The aim record.
struct UnkAimFrame_l3460ec {
    f32 offset;              // 0x0: what is still to be eased away
    f32 field_0x4;
    UnkAngle_l3460ec angle;  // 0x8
    Vector3 last_direction;  // 0xc
    Vector3 direction;       // 0x18
    Vector3 hit_point;       // 0x24
    Vector3 hit_center;      // 0x30: the middle of what was hit
    u8 pad_0x3c[0x4];
    base::global::CStrId hit_name;  // 0x40
    WeakHandle* hit_owner;          // 0x48
    CVector3D origin;               // 0x50
};
static_assert(__builtin_offsetof(UnkAimFrame_l3460ec, hit_name) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkAimFrame_l3460ec, origin) == 0x50, "layout");

// The aim record as it is made, all zero.
struct UnkAimRecord_l3460ec {
    u64 field_0x0 = 0;
    u64 field_0x8[2] = {};
    u64 field_0x18[2] = {};
    u64 field_0x28[2] = {};
    u32 field_0x38 = 0;
    base::global::CStrId name;        // 0x40
    base::RefCounted* ref = nullptr;  // 0x48
    u64 field_0x50[10] = {};
    u32 field_0xa0 = 0;

    UnkAimRecord_l3460ec() : name(g_empty_text, true) {}
    ~UnkAimRecord_l3460ec() {
        if (base::RefCounted* p = ref) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};
static_assert(__builtin_offsetof(UnkAimRecord_l3460ec, field_0xa0) == 0xa0, "layout");

// ---- the collision-tree segment query ----

struct UnkHitRef_l3460ec {
    base::RefCounted* ptr;

    UnkHitRef_l3460ec() : ptr(nullptr) {}
    ~UnkHitRef_l3460ec() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkCollisionHit_l3460ec {
    UnkHitRef_l3460ec object;
    UnkHitRef_l3460ec field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l3460ec()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l3460ec) == 0x48, "layout");

struct UnkSegmentHitQuery_l3460ec {
    void** vtable;
    UnkCollisionHit_l3460ec hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l3460ec(CVector3D o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l3460ec() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_l3460ec {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l3460ec(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkPlanePoint_l3460ec : CVector2D {
    explicit UnkPlanePoint_l3460ec(const CVector3D& v) { fn_710007b430(this, &v); }
};

// ---- what the aim hits ----

struct UnkAimCollider_l3460ec;

struct UnkAimLife_l3460ec {
    void** vtable;
    bool vf_0x178(UnkAimCollider_l3460ec* collider) {
        return reinterpret_cast<bool (*)(UnkAimLife_l3460ec*, UnkAimCollider_l3460ec*)>(vtable[0x178 / 8])(this,
                                                                                                       collider);
    }
};

struct UnkAimActor_l3460ec {
    u8 pad_0x0[0x1b8];
    UnkAimLife_l3460ec* life;  // 0x1b8
};

struct UnkAimCollision_l3460ec : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkAimActor_l3460ec* owner;  // 0x30
};

struct UnkAimCollider_l3460ec {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkAimCollision_l3460ec* component;  // 0x10
    u8 pad_0x18[0x8];
    base::global::CStrId name;  // 0x20
    u8 pad_0x28[0x18];
    CVector2D low;  // 0x40: the bounds
    CVector2D high;
    u8 pad_0x50[0x10];
    bool bounds_dirty;  // 0x60

    void UpdateBounds() { reinterpret_cast<void (*)(UnkAimCollider_l3460ec*)>(vtable[0x98 / 8])(this); }
    Vector3 Center() {
        if (bounds_dirty)
            UpdateBounds();
        return Vector3((low.x + high.x) * 0.5f, (low.y + high.y) * 0.5f, 0.0f);
    }
};

struct UnkAimHitObject_l3460ec {
    u8 pad_0x0[0x10];
    UnkAimCollider_l3460ec* collider;  // 0x10
};

// ---- the component ----

struct UnkAimOwner_l3460ec {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x2a8 - 0x94];
    UnkComponent_710035131c* gun;  // 0x2a8
};
static_assert(__builtin_offsetof(UnkAimOwner_l3460ec, gun) == 0x2a8, "layout");

struct UnkAimTunable_l3460ec {
    u8 pad_0x0[0x5c];
    f32 length;  // 0x5c
};

struct UnkAim_l3460ec {
    u8 pad_0x0[0x30];
    UnkAimOwner_l3460ec* owner;  // 0x30
    u8 pad_0x38[0x2b0 - 0x38];
    UnkAimTunable_l3460ec* tunable;  // 0x2b0
    u8 pad_0x2b8[0x4];
    f32 side;                  // 0x2bc
    UnkAngle_l3460ec band_lo;  // 0x2c0
    UnkAngle_l3460ec band_hi;  // 0x2c4
    bool snaps;                // 0x2c8
    u8 pad_0x2c9[0x330 - 0x2c9];
    CVector2D input;  // 0x330
    u8 pad_0x338[0x10];
    CVector2D smoothed_input;  // 0x348
};
static_assert(__builtin_offsetof(UnkAim_l3460ec, input) == 0x330, "layout");
static_assert(__builtin_offsetof(UnkAim_l3460ec, smoothed_input) == 0x348, "layout");

static const f32 kHalfPi_l3460ec = 1.5707964f;
static const f32 kQuarterPi_l3460ec = 0.7853982f;
static const f32 kPi_l3460ec = 3.1415927f;
static const f32 kTwoPi_l3460ec = 6.2831855f;
static const f32 kNoPart_l3460ec = 3.40282347e+38f;  // FLT_MAX

static inline f32 Sign_l3460ec(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// Whether `a` lies within `range` of `b`.
static inline bool IsWithin_l3460ec(f32 a, f32 b, f32 range) {
    return a - range <= b && a + range >= b;
}

// Moves an angle inside the component's band of invalid angles to the band's nearer end.
static inline void LeaveBand_l3460ec(const UnkAim_l3460ec* self, UnkAngle_l3460ec& angle) {
    if (self->band_lo.radians >= 0.0f && self->band_hi.radians >= 0.0f) {
        f32 radians = angle.radians;
        f32 middle = self->band_lo.radians + (self->band_hi.radians - self->band_lo.radians) * 0.5f;
        if (radians > self->band_lo.radians && radians < middle)
            angle = self->band_lo;
        else if (radians >= middle && radians < self->band_hi.radians)
            angle = self->band_hi;
    }
}

// Eases the angle to the diagonals: in front along a curve, behind towards the vertical.
static inline void Snap_l3460ec(UnkAngle_l3460ec& angle) {
    f32 radians = angle.radians;
    f32 part = kNoPart_l3460ec;  // where it lies between straight down (0) and straight up (1), in front
    bool in_front = false;
    if (radians <= kHalfPi_l3460ec) {
        part = radians / kHalfPi_l3460ec * 0.5f + 0.5f;
        in_front = part != kNoPart_l3460ec;
    } else if (radians >= 4.712389f) {
        part = (kTwoPi_l3460ec - radians) / -kHalfPi_l3460ec * 0.5f + 0.5f;
        in_front = part != kNoPart_l3460ec;
    } else if (radians <= 2.3561945f) {
        angle = UnkAngle_l3460ec((1.0f - (2.3561945f - radians) / kQuarterPi_l3460ec) * kQuarterPi_l3460ec +
                                 kQuarterPi_l3460ec);
    } else if (radians >= 3.926991f) {
        angle = UnkAngle_l3460ec((1.0f - (4.712389f - radians) / kQuarterPi_l3460ec) * kQuarterPi_l3460ec + 4.712389f);
    }

    if (in_front) {
        f32 base = fn_7100076020(0.04f, "q");
        f32 eased;
        if (part < 0.5f)
            eased = (fn_7100076020(part * 2.0f * 0.96f + 0.04f, "q") - base) / (1.0f - base) * 0.5f;
        else {
            const f32 upper = (1.0f - (fn_7100076020((1.0f - (part - 0.5f) * 2.0f) * 0.96f + 0.04f, "q") - base) /
                                          (1.0f - base)) *
                              0.5f;
            eased = upper + 0.5f;
        }
        f32 up = (eased - 0.5f) * kHalfPi_l3460ec;
        angle = UnkAngle_l3460ec(eased >= 0.5f ? up : (0.5f - eased) * -kHalfPi_l3460ec + kTwoPi_l3460ec);
    }
}

static inline UnkAimActor_l3460ec* OwnerOf_l3460ec(UnkAimCollider_l3460ec* collider) {
    UnkAimCollision_l3460ec* component = collider->component;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()))
        return component->owner;
    return nullptr;
}

// NON_MATCHING(minor): the two instructions that zero the angle when there is no input are in the other order
f32 fn_71003460ec(UnkAimUpdate_b49* self_, void* aim, u32 mode, f32 dt) {
    UnkAim_l3460ec* self = reinterpret_cast<UnkAim_l3460ec*>(self_);
    UnkAimFrame_l3460ec* frame = static_cast<UnkAimFrame_l3460ec*>(aim);
    bool flag = mode & 2;  // passed on to fn_7100347a70
    Vector3 forward(self->side < 0.0f ? -1.0f : 1.0f, 0.0f, 0.0f);

    Vector3 direction;
    if (mode & 0x10)
        direction = Vector3(self->input.x, self->input.y, 0.0f);
    else
        direction = Vector3(self->smoothed_input.x, self->smoothed_input.y, 0.0f);
    bool idle = false;
    if (LengthSq(direction) < 0.33f * 0.33f) {
        if (mode & 4) {
            direction = Vector3(0.0f, 0.0f, 0.0f);
            idle = true;
        } else {
            direction = self->owner->xform.GetAngle().y > 0.0f ? Vector3(1.0f, 0.0f, 0.0f)
                                                               : -Vector3(1.0f, 0.0f, 0.0f);
        }
    }
    direction = Normalized(direction);
    frame->last_direction = frame->direction;
    frame->direction = direction;

    UnkAngle_l3460ec angle(0.0f);
    if (idle) {
        UnkAimRecord_l3460ec empty;
        fn_71003478c4(reinterpret_cast<UnkMovedRecord*>(frame), reinterpret_cast<UnkMovedRecord*>(&empty));
    } else {
        f32 radians = atan2f(frame->direction.y, frame->direction.x * Sign_l3460ec(forward.x));
        if (radians < 0.0f)
            radians += kTwoPi_l3460ec;
        angle = UnkAngle_l3460ec(radians);
        if (self->snaps) {
            Snap_l3460ec(angle);
            frame->direction = RotateVec3AboutZ(forward, angle.radians * Sign_l3460ec(forward.x));
        }
    }

    if (!idle && (mode & 1)) {
        LeaveBand_l3460ec(self, angle);
        frame->direction = RotateVec3AboutZ(forward, angle.radians * Sign_l3460ec(forward.x));
        fn_7100347a70(reinterpret_cast<UnkAimTurn_ovb0198g*>(self), &frame->offset, -1.0f, angle.radians, flag);
    } else {
        f32 offset = frame->offset;
        f32 target = angle.radians + offset;
        f32 last = frame->angle.radians;
        f32 distance;
        for (;;) {
            distance = target - last;
            if (distance > kPi_l3460ec)
                last += kTwoPi_l3460ec;
            else if (fabsf(distance) > kPi_l3460ec)
                last -= kTwoPi_l3460ec;
            else
                break;
        }
        distance = fabsf(distance);
        if ((idle || !IsWithin_l3460ec(target, last, 0.017453292f)) && !IsNear(offset, 0.0f)) {
            if ((offset < 0.0f && last > target) || (offset > 0.0f && last < target))
                distance *= 0.5f;
            if (offset > 0.0f) {
                frame->offset = offset - distance;
                if (frame->offset < 0.0f)
                    frame->offset = 0.0f;
            } else if (offset < 0.0f) {
                frame->offset = offset + distance;
                if (frame->offset > 0.0f)
                    frame->offset = 0.0f;
            }
        }
        frame->direction = RotateVec3AboutZ(forward, angle.radians * Sign_l3460ec(forward.x));
        UnkTree* tree;
        if ((mode & 8) && idle && (tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820))) {
            // Tests the way ahead and keeps what is hit, when its owner can be hit there.
            fn_7100347bd8(reinterpret_cast<UnkAimTurn_ovb0198g*>(self), 0.0f, &frame->offset);
            f32 facing = self->owner->xform.GetAngle().y;
            UnkComponent_710035131c* gun = self->owner->gun;
            // A wave beam is tested against fewer layers.
            u32 mask = 0x1080;
            if (gun) {
                auto* beam = static_cast<base::reflection::ReflectedObject*>(fn_710083cd30(gun));
                if (!beam || !fn_710009d50c(beam->refl_GetDynamicClass(), fn_7100866e88()))
                    mask = 0x81489;
            }
            UnkSegmentHitQuery_l3460ec query(frame->origin);
            UnkPlanePoint_l3460ec from(frame->origin);
            CVector3D ahead = {facing > 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f};
            UnkHitSegment_l3460ec segment(from, UnkPlanePoint_l3460ec(frame->origin + ahead * self->tunable->length));
            if (fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
                auto* object = reinterpret_cast<UnkAimHitObject_l3460ec*>(query.hit.object.ptr);
                UnkAimCollider_l3460ec* collider = object ? object->collider : nullptr;
                bool counts = fn_710033fe10(reinterpret_cast<UnkAimTarget_ovb0198f*>(collider));
                if (collider && counts) {
                    UnkAimActor_l3460ec* actor = OwnerOf_l3460ec(collider);
                    if (actor && actor->life && actor->life->vf_0x178(collider)) {
                        frame->hit_point = query.hit.point;
                        frame->hit_name = collider->name;
                        frame->hit_center = collider->Center();
                        AssignRef(&frame->hit_owner, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
                    }
                }
            }
        }
    }

    UnkAngle_l3460ec result(angle.radians + frame->offset);
    LeaveBand_l3460ec(self, result);
    frame->angle = result;
    return result.radians;
}
