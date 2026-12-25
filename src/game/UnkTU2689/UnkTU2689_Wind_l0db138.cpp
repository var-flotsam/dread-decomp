// UnkTU2689 (CPlayerMovement's unit): fn_71010db138 applies the game manager's active pull (a centre at +0x144
// and a direction at +0x160) to a movement step: it damps the movement's speeds, pushes the step's velocities
// along the pull, probes the way ahead and bounces or slows the velocities.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAbilityMultiLockon.h"
#include "game/UnkGameManager.h"
#include "game/UnkQueryBox.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

struct UnkMorphBallMovement_293c;
struct UnkMorphBallStep_293c;

namespace {

// The game manager's pull, as this function reads it.
struct UnkPull_l0db138 {
    u8 pad_0x0[0x13c];
    bool active;                       // 0x13c
    f32 time;                          // 0x140
    Vector3 center;                    // 0x144
    f32 strength;                      // 0x150
    f32 strengthRate;                  // 0x154
    f32 maxStrength;                   // 0x158
    f32 duration;                      // 0x15c
    Vector3 direction;                 // 0x160
    u8 pad_0x16c[0x4];
    UnkShape_7100d56604* probeShape;   // 0x170
};
static_assert(__builtin_offsetof(UnkPull_l0db138, probeShape) == 0x170, "UnkPull_l0db138 layout");

struct UnkPulledOwner_l0db138 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
};

struct UnkPulledMovement_l0db138 {
    u8 pad_0x0[0x30];
    UnkPulledOwner_l0db138* owner;  // 0x30
    u8 pad_0x38[0xd4];
    Vector3 field_0x10c;
    u8 pad_0x118[0xc0];
    Vector3 velocity;  // 0x1d8
    Vector3 field_0x1e4;
};
static_assert(__builtin_offsetof(UnkPulledMovement_l0db138, velocity) == 0x1d8, "UnkPulledMovement_l0db138 layout");

struct UnkPulledStep_l0db138 {
    u8 pad_0x0[0x60];
    Vector3 velocity;  // 0x60
    Vector3 field_0x6c;
};

struct UnkCollisionHit_l0db138 {
    s32 id;
    Vector3 point;
    Vector3 field_0x10;
    Vector3 normal;
    u32 field_0x28;
    u32 flags;

    UnkCollisionHit_l0db138()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x10(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x28(0),
          flags(0) {}
};

// What the probe found: the first contact, if any.
struct UnkSegmentHitQuery_l0db138 {
    void** vtable;
    UnkCollisionHit_l0db138 hit;
    bool found;  // 0x38
    u32 field_0x3c;
    Vector3 origin;  // 0x40
    u64 field_0x50;

    explicit UnkSegmentHitQuery_l0db138(const Vector3& from) {
        vtable = g_unk_7101a23080 + 2;
        found = false;
        origin = from;
        field_0x50 = 0;
    }
};

struct UnkHitSegment_l0db138 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l0db138(const Vector3& s, const Vector3& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

}  // namespace

static inline UnkShapeTester_A5_b68* Tester_l0db138() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

static inline base::math::Matrix44 Identity_l0db138() {
    base::math::Matrix44 m{};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    return m;
}

// The query takes the transform as fn_7100d56604 declares it.
static inline const UnkMtx34* AsMtx34_l0db138(const base::math::Matrix44& m) {
    return reinterpret_cast<const UnkMtx34*>(&m);
}

static inline f32 Min_l0db138(const f32& a, const f32& b) {
    return a < b ? a : b;
}

static inline f32 Lerp_l0db138(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

static inline void Scale_l0db138(Vector3& v, f32 s) {
    v.x *= s;
    v.y *= s;
    v.z *= s;
}

static inline void Add_l0db138(Vector3& v, const Vector3& o) {
    v.x += o.x;
    v.y += o.y;
    v.z += o.z;
}

static inline void Negate_l0db138(Vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}

static inline void Normalize_l0db138(Vector3& v) {
    Scale_l0db138(v, InvLengthEps(v));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71010db138(UnkMorphBallMovement_293c* self, UnkMorphBallStep_293c* step, f32 dt) {
    UnkPulledMovement_l0db138* movement = reinterpret_cast<UnkPulledMovement_l0db138*>(self);
    UnkPulledStep_l0db138* pulled = reinterpret_cast<UnkPulledStep_l0db138*>(step);
    const UnkPull_l0db138* pull = reinterpret_cast<const UnkPull_l0db138*>(g_unk_7101d47310);
    if (!pull->active)
        return;

    const f32 time = pull->time;
    const f32 duration = pull->duration;
    const f32 left = 1.0f - time / duration;
    const f32 fade = left > 0.0f ? left : 0.0f;
    const f32 damping = fade * fade;

    Vector3 toCenter = pull->center - movement->owner->transform.GetTranslation();
    Normalize_l0db138(toCenter);
    Vector3 direction = pull->direction;
    Normalize_l0db138(direction);
    const Vector3 away = -toCenter;
    const f32 facing = Dot(away, direction);
    if (facing < 0.996f)
        toCenter = -(away * 2.0f - direction * facing);

    const f32 strength = pull->strength + time * pull->strengthRate;
    const f32 maxStrength = pull->maxStrength;
    Scale_l0db138(movement->velocity, damping);
    Scale_l0db138(movement->field_0x10c, damping);
    Scale_l0db138(movement->field_0x1e4, damping);

    const Vector3 push = toCenter * (Min_l0db138(strength, maxStrength) * dt);
    Add_l0db138(pulled->field_0x6c, push);
    Add_l0db138(pulled->velocity, push);

    Vector3 heading = pulled->velocity;
    Normalize_l0db138(heading);
    const Vector3 position = movement->owner->transform.GetTranslation();
    const UnkHitSegment_l0db138 ray(position, position + heading * 250.0f);
    UnkSegmentHitQuery_l0db138 query(movement->owner->transform.GetTranslation());
    fn_7100d56604(reinterpret_cast<UnkWorld*>(Tester_l0db138()), reinterpret_cast<const UnkQueryBox*>(&ray),
                  pull->probeShape, AsMtx34_l0db138(Identity_l0db138()), &query, 2);

    const f32 along = Dot(toCenter, pulled->velocity);
    if (time > duration && along < 0.0f) {
        Negate_l0db138(pulled->field_0x6c);
        Negate_l0db138(pulled->velocity);
    } else if (query.found) {
        const Vector3 contact = query.hit.point;
        const f32 near = DistanceSq(contact, movement->owner->transform.GetTranslation()) / (250.0f * 250.0f);
        const f32 slowdown = near >= 1.0f ? 1.0f : Lerp_l0db138(near, 1.0f, 0.0f);
        Scale_l0db138(pulled->field_0x6c, slowdown);
        Scale_l0db138(pulled->velocity, slowdown);
    }
}
