// UnkTU811 (CEmmyAIComponent's unit): the distance from the owner's movement to where it is heading
// (the nearer of the path's end and the navigation target ahead of it). Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CEnemyMovement.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

bool fn_7100707c80(char* self);

struct UnkMovement_l546738 {
    u8 pad_0x0[0x974];
    CVector2D position;  // 0x974
    u8 pad_0x97c[0xa28 - 0x97c];
    u32 pathLength;  // 0xa28
    u8 pad_0xa2c[4];
    CVector2D pathEnd;  // 0xa30
};

// The two kinds of navigation target: each has a path query and the point it is heading to.
struct UnkNavTargetA_l546738 {
    u8 pad_0x0[0x140];
    char query[0x3810c - 0x140];  // 0x140
    CVector3D point;              // 0x3810c
};
struct UnkNavTargetB_l546738 {
    u8 pad_0x0[0x150];
    char query[0x3811c - 0x150];  // 0x150
    CVector3D point;              // 0x3811c
};

struct UnkNavInfo_l546738 {
    u8 pad_0x0[0x10];
    u32 kind;  // 0x10
};
struct UnkNavRecord_l546738 {
    u8 pad_0x0[0x10];
    UnkNavInfo_l546738* info;  // 0x10
};
struct UnkNavTargets_l546738 {
    UnkNavRecord_l546738* record;    // 0x0
    UnkNavTargetA_l546738* targetA;  // 0x8
    u8 pad_0x10[0x28];
    UnkNavTargetB_l546738* targetB;  // 0x38
};
struct UnkNavigation_l546738 {
    u8 pad_0x0[0xb0];
    UnkNavTargets_l546738* targets;  // 0xb0
};

struct UnkOwner_l546738 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38 (the start of the transform)
    u8 pad_0x78[0x218 - 0x78];
    UnkMovement_l546738* movement;  // 0x218
    u8 pad_0x220[0x298 - 0x220];
    UnkNavigation_l546738* navigation;  // 0x298
};

struct UnkEmmyAI_l546738 {
    u8 pad_0x0[0x30];
    UnkOwner_l546738* owner;  // 0x30
};

inline f32 Distance_l546738(const CVector2D& a, const CVector2D& b) {
    return sqrtf((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

inline bool IsClose_l546738(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

// The z axis of a transform matrix.
inline CVector3D Forward_l546738(const base::math::Matrix44& m) {
    return CVector3D{m.m[2], m.m[6], m.m[10]};
}

struct UnkNavKind_l546738 {
    u8 pad_0x0[0x10];
    s32 value;  // 0x10
    bool IsFar() const { return value == 7; }
};

// The point the navigation is heading to, when its path query has one.
inline const CVector3D* TargetPoint_l546738(const UnkNavTargets_l546738* targets) {
    if (targets->record && targets->record->info) {
        const UnkNavInfo_l546738* info = targets->record->info;
        if (info->kind == 1 && targets->targetA) {
            UnkNavTargetA_l546738* target = targets->targetA;
            if (fn_7100707c80(target->query))
                return &target->point;
        } else if (reinterpret_cast<const UnkNavKind_l546738*>(info)->IsFar() && targets->targetB) {
            UnkNavTargetB_l546738* target = targets->targetB;
            if (fn_7100707c80(target->query))
                return &target->point;
        }
    }
    return nullptr;
}

bool fn_7100546738(UnkEmmyAI_l546738* self, f32* distance) {
    *distance = -1.0f;
    if (self->owner->movement) {
        if (fn_71010cc3a4(self->owner->movement) == 4) {
            *distance = 0.0f;
            return true;
        }
        UnkMovement_l546738* movement = self->owner->movement;
        if (movement && fn_71010cc3a4(movement) == 1) {
            CVector2D forward;
            {
                const CVector3D axis = Forward_l546738(fn_710002614c(&self->owner->transform));
                fn_710007b430(&forward, &axis);
            }

            const f32 pathDistance = movement->pathLength ? Distance_l546738(movement->pathEnd, movement->position) : -1.0f;

            f32 targetDistance = -1.0f;
            if (const CVector3D* point = TargetPoint_l546738(self->owner->navigation->targets)) {
                CVector2D target;
                {
                    const CVector3D copy{point->x, point->y, point->z};
                    fn_710007b430(&target, &copy);
                }
                if (IsClose_l546738(target.x, movement->position.x) && IsClose_l546738(target.y, movement->position.y)) {
                    targetDistance = 0.0f;
                } else {
                    f32 dx = target.x - movement->position.x;
                    f32 dy = target.y - movement->position.y;
                    const f32 length = sqrtf(dx * dx + dy * dy);
                    if (length != 0.0f) {
                        dx /= length;
                        dy /= length;
                    }
                    if (dx * forward.x + dy * forward.y > 0.99f)
                        targetDistance = Distance_l546738(target, movement->position);
                }
            }

            if (pathDistance >= 0.0f && targetDistance >= 0.0f)
                *distance = pathDistance < targetDistance ? pathDistance : targetDistance;
            else if (pathDistance >= 0.0f)
                *distance = pathDistance;
            else if (targetDistance >= 0.0f)
                *distance = targetDistance;
        }
    }
    return *distance >= 0.0f;
}
