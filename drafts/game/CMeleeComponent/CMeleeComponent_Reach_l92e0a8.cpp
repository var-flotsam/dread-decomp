// CMeleeComponent unit: whether the owner reaches a target with a melee hit: either of two points in reach
// with a clear line to it, or the target moving towards the owner's front. Names and layouts are placeholders.
#include "game/UnkGameManager.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkXformNode.h"
#include "types.h"

#include <math.h>

struct UnkMeleePoint_l92e0a8 {
    f32 x;
    f32 y;
};

// A line from the owner to a point: both ends and the difference.
struct UnkMeleeSegment_l92e0a8 {
    UnkMeleePoint_l92e0a8 from;
    UnkMeleePoint_l92e0a8 to;
    UnkMeleePoint_l92e0a8 delta;
};

bool fn_710092e5c0(const base::math::Vector3* position, const base::math::Vector3* angle,
                   const UnkMeleePoint_l92e0a8* point, bool flag, f32 value);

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
    return a + kMeleeEpsilon >= b && a - kMeleeEpsilon <= b;
}

static inline bool IsStill(const UnkKraidCreatureVec& v) {
    return NearlyEqual(v.x, 0.0f) && NearlyEqual(v.y, 0.0f) && NearlyEqual(v.z, 0.0f);
}

bool fn_710092e0a8(UnkMeleeComponent_l92e0a8* self, const UnkMeleePoint_l92e0a8* front,
                   UnkMeleeTarget_l92e0a8* target, const UnkMeleePoint_l92e0a8* back, bool flag, f32 value) {
    bool hasTarget = target && target->field_0x1d0;
    void* tracker = g_unk_7101d47310->field_0x608->field_0x820;

    // The front point: in reach and nothing in the way.
    base::math::Vector3 position = self->owner->transform.GetTranslation();
    bool frontInReach;
    {
        base::math::Vector3 angle = self->owner->transform.GetAngle();
        frontInReach = fn_710092e5c0(&position, &angle, front, flag, value);
    }
    if (frontInReach) {
        if (!hasTarget)
            return true;
        UnkMeleeOwner_l92e0a8* o = self->owner;
        UnkMeleeSegment_l92e0a8 segment;
        segment.from.x = o->transform.m[0][3];
        segment.from.y = o->transform.m[1][3];
        segment.to = *front;
        segment.delta.x = segment.to.x - segment.from.x;
        segment.delta.y = segment.to.y - segment.from.y;
        if (!fn_7100d5c518(static_cast<UnkTree*>(tracker), o->layer->collision_mask,
                           reinterpret_cast<const UnkBox*>(&segment), nullptr, 2))
            return true;
    }

    // The back point likewise.
    position = self->owner->transform.GetTranslation();
    bool backInReach;
    {
        base::math::Vector3 angle = self->owner->transform.GetAngle();
        backInReach = fn_710092e5c0(&position, &angle, back, flag, value);
    }
    if (backInReach) {
        if (!hasTarget)
            return true;
        UnkMeleeOwner_l92e0a8* o = self->owner;
        UnkMeleeSegment_l92e0a8 segment;
        segment.from.x = o->transform.m[0][3];
        segment.from.y = o->transform.m[1][3];
        segment.to = *back;
        segment.delta.x = segment.to.x - segment.from.x;
        segment.delta.y = segment.to.y - segment.from.y;
        return !fn_7100d5c518(static_cast<UnkTree*>(tracker), o->layer->collision_mask,
                              reinterpret_cast<const UnkBox*>(&segment), nullptr, 2);
    }
    if (frontInReach || !target)
        return false;

    // Otherwise the target must be moving towards the owner's front.
    if (!NearlyEqual(value, 1.0f))
        return false;
    if (IsStill(fn_7100d7be08(target)))
        return false;

    f32 dirX, dirY, dirZ;
    {
        UnkKraidCreatureVec moving = fn_7100d7be08(target);
        f32 scale = 1.0f / (sqrtf(moving.x * moving.x + moving.y * moving.y + moving.z * moving.z) + 0.0001f);
        dirX = moving.x * scale;
        dirY = moving.y * scale;
        dirZ = moving.z * scale;
    }

    f32 facing = self->owner->transform.GetAngle().y;
    f32 sign = (f32)((facing > 0.0f) - (facing < 0.0f));
    f32 sideX = sign;
    f32 sideY = sign * 0.0f;
    f32 sideZ = sign * 0.0f;
    // The owner's front, tilted upwards.
    f32 frontX = sideX * 0x1.c4dbc6p-1f;
    f32 frontY = sideY * 0x1.ddc20cp-2f;
    f32 frontZ = sideZ * 0.0f;
    return dirX * frontX + dirY * frontY + dirZ * frontZ < -kMeleeEpsilon;
}
