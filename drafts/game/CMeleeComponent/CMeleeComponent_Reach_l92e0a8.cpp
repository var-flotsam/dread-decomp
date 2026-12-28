// CMeleeComponent unit: whether the owner reaches a target with a melee hit: either of two points in reach
// with a clear line to it, or the target moving towards the owner's front.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CMeleeComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkXformNode.h"
#include "types.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// A line from the owner to a point: both ends and the difference.
struct UnkMeleeSegment_l92e0a8 {
    CVector2D from;
    CVector2D to;
    CVector2D delta;

    UnkMeleeSegment_l92e0a8(const Transform& start, const Vector3& point) {
        from.x = start.m[0][3];
        from.y = start.m[1][3];
        to.x = point.x;
        to.y = point.y;
        delta.x = to.x - from.x;
        delta.y = to.y - from.y;
    }
};

bool fn_710092e5c0(const Vector3& origin, const Vector3& facing, const Vector3& target, bool clamp, f32 scale);

struct UnkMeleeLayer_l92e0a8 {
    u8 pad_0x0[0x3c8];
    u32 collision_mask;  // 0x3c8
};

struct UnkMeleeOwner_l92e0a8 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1f8 - 0x94];
    UnkMeleeLayer_l92e0a8* layer;  // 0x1f8
};
static_assert(__builtin_offsetof(UnkMeleeOwner_l92e0a8, layer) == 0x1f8, "layout");

struct UnkMeleeTarget_l92e0a8 {
    u8 pad_0x0[0x1d0];
    void* field_0x1d0;
};

struct UnkMeleeComponent_l92e0a8 {
    u8 pad_0x0[0x30];
    UnkMeleeOwner_l92e0a8* owner;  // 0x30
};

static const f32 kMeleeEpsilon = 0.001f;

static inline bool NearlyEqual(f32 a, f32 b) {
    return a - kMeleeEpsilon <= b && a + kMeleeEpsilon >= b;
}

static inline bool IsStill(const UnkKraidCreatureVec& v) {
    return NearlyEqual(v.x, 0.0f) && NearlyEqual(v.y, 0.0f) && NearlyEqual(v.z, 0.0f);
}

bool fn_710092e0a8(UnkMelee2_ovb0041* melee, const CVector3D* pos, UnkMeleeVictim_ovb0041* victim, void* extra,
                   bool meleeable, f32 scale) {
    auto* self = reinterpret_cast<UnkMeleeComponent_l92e0a8*>(melee);
    auto* target = reinterpret_cast<UnkMeleeTarget_l92e0a8*>(victim);
    const Vector3& front = *reinterpret_cast<const Vector3*>(pos);
    const Vector3& back = *static_cast<const Vector3*>(extra);
    bool hasTarget = target && target->field_0x1d0;
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);

    // Either point counts when it is in reach and nothing is in the way.
    Vector3 position = self->owner->transform.GetTranslation();
    bool frontInReach;
    {
        Vector3 angle = self->owner->transform.GetAngle();
        frontInReach = fn_710092e5c0(position, angle, front, meleeable, scale);
    }
    if (frontInReach) {
        if (!hasTarget)
            return true;
        UnkMeleeSegment_l92e0a8 segment(self->owner->transform, front);
        if (!fn_7100d5c518(tree, self->owner->layer->collision_mask, reinterpret_cast<const UnkBox*>(&segment),
                           nullptr, 2))
            return true;
    }

    position = self->owner->transform.GetTranslation();
    bool backInReach;
    {
        Vector3 angle = self->owner->transform.GetAngle();
        backInReach = fn_710092e5c0(position, angle, back, meleeable, scale);
    }
    if (backInReach) {
        if (!hasTarget)
            return true;
        UnkMeleeSegment_l92e0a8 segment(self->owner->transform, back);
        return !fn_7100d5c518(tree, self->owner->layer->collision_mask, reinterpret_cast<const UnkBox*>(&segment),
                           nullptr, 2);
    }

    // Otherwise the target must be moving against the owner's front.
    if (target && !frontInReach && NearlyEqual(scale, 1.0f) && !IsStill(fn_7100d7be08(target))) {
        f32 dirX, dirY, dirZ;
        {
            UnkKraidCreatureVec moving = fn_7100d7be08(target);
            f32 inv = 1.0f / (sqrtf(moving.x * moving.x + moving.y * moving.y + moving.z * moving.z) + 0.0001f);
            dirX = moving.x * inv;
            dirY = moving.y * inv;
            dirZ = moving.z * inv;
        }

        f32 facing = self->owner->transform.GetAngle().y;
        f32 sign = (f32)((facing > 0.0f) - (facing < 0.0f));
        f32 sideX = sign;
        f32 sideY = sign * 0.0f;
        f32 sideZ = sign * 0.0f;
        // The owner's front, tilted upwards.
        f32 frontX = sideX * 0.884489238f;
        f32 frontY = sideY * 0.466560543f;
        f32 frontZ = sideZ * 0.0f;
        if (dirX * frontX + dirY * frontY + dirZ * frontZ < -kMeleeEpsilon)
            return true;
    }
    return false;
}
