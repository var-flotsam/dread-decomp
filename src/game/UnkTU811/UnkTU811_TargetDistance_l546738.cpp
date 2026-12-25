// UnkTU811 (CEmmyAIComponent's unit): the distance from the owner's movement to where it is heading
// (the nearer of the path's end and the navigation target ahead of it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include <atomic>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkEmmyLabAI_A2_b70.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

bool fn_7100707c80(char* self);

struct UnkMovement_l546738 {
    u8 pad_0x0[0x974];
    CVector2D position;  // 0x974
    u8 pad_0x97c[0xa28 - 0x97c];
    u32 path_length;  // 0xa28
    u8 pad_0xa2c[4];
    CVector2D path_end;  // 0xa30
};

// A path query and the point it is heading to.
struct UnkPathQuery_l546738 {
    u8 pad_0x0[0x37fcc];
    Vector3 goal;  // 0x37fcc

    // The goal, null when the query has none.
    const Vector3* Goal() { return fn_7100707c80(reinterpret_cast<char*>(this)) ? &goal : nullptr; }
};

// The two kinds of navigation target.
struct UnkNavTargetA_l546738 {
    u8 pad_0x0[0x140];
    UnkPathQuery_l546738 query;  // 0x140
};
struct UnkNavTargetB_l546738 {
    u8 pad_0x0[0x150];
    UnkPathQuery_l546738 query;  // 0x150
};

// The navigation's current record; its kind is read again for each test.
struct UnkNavInfo_l546738 {
    u8 pad_0x0[0x10];
    std::atomic<s32> kind;  // 0x10

    s32 Kind() const { return kind.load(std::memory_order_relaxed); }
};
struct UnkNavRecord_l546738 {
    u8 pad_0x0[0x10];
    UnkNavInfo_l546738* info;  // 0x10
};
struct UnkNavTargets_l546738 {
    UnkNavRecord_l546738* record;     // 0x0
    UnkNavTargetA_l546738* target_a;  // 0x8
    u8 pad_0x10[0x28];
    UnkNavTargetB_l546738* target_b;  // 0x38
};
struct UnkNavigation_l546738 {
    u8 pad_0x0[0xb0];
    UnkNavTargets_l546738* targets;  // 0xb0
};

inline f32 Distance_l546738(const CVector2D& a, const CVector2D& b) {
    return sqrtf((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

inline bool IsClose_l546738(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

// The z axis of a transform matrix.
inline Vector3 Forward_l546738(const base::math::Matrix44& m) {
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

// The vector's projection on the plane.
inline void Project_l546738(CVector2D* out, const Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(&v));
}

// Gives the point the navigation is heading to; false when its path query has none.
// CLEANUP(steering): barrier: keeps z's load apart from y's
inline bool TargetPoint_l546738(const UnkNavTargets_l546738* targets, Vector3& out) {
    if (!targets->record || !targets->record->info)
        return false;
    const UnkNavInfo_l546738* info = targets->record->info;
    const Vector3* goal = nullptr;
    if (info->Kind() == 1 && targets->target_a)
        goal = targets->target_a->query.Goal();
    else if (info->Kind() == 7 && targets->target_b)
        goal = targets->target_b->query.Goal();
    if (!goal)
        return false;
    out.x = goal->x;
    out.y = goal->y;
    // Keeps z's load apart from y's.
    asm volatile("" ::: "memory");
    out.z = goal->z;
    return true;
}

// CLEANUP(steering): barrier: keeps the goal's z loaded on its own, after y is stored (in TargetPoint_l546738)
bool fn_7100546738(UnkEmmyLabAI_A2_b70* self, f32* distance, bool) {
    *distance = -1.0f;
    if (self->owner->field_0x218) {
        if (fn_71010cc3a4(self->owner->field_0x218) == 4) {
            *distance = 0.0f;
            return true;
        }
        UnkMovement_l546738* movement = static_cast<UnkMovement_l546738*>(self->owner->field_0x218);
        if (movement && fn_71010cc3a4(movement) == 1) {
            CVector2D forward;
            Project_l546738(&forward, Forward_l546738(fn_710002614c(
                                          reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38))));

            const f32 path_distance =
                movement->path_length ? Distance_l546738(movement->path_end, movement->position) : -1.0f;

            f32 target_distance = -1.0f;
            {
                Vector3 point;
                if (TargetPoint_l546738(static_cast<UnkNavigation_l546738*>(self->owner->field_0x298)->targets, point)) {
                    CVector2D target;
                    Project_l546738(&target, point);
                    if (IsClose_l546738(target.x, movement->position.x) &&
                        IsClose_l546738(target.y, movement->position.y)) {
                        target_distance = 0.0f;
                    } else {
                        CVector2D direction = {target.x - movement->position.x, target.y - movement->position.y};
                        const f32 length = sqrtf(direction.x * direction.x + direction.y * direction.y);
                        if (length != 0.0f) {
                            direction.x /= length;
                            direction.y /= length;
                        }
                        if (direction.x * forward.x + direction.y * forward.y > 0.99f)
                            target_distance = Distance_l546738(target, movement->position);
                    }
                }
            }

            if (path_distance >= 0.0f && target_distance >= 0.0f)
                *distance = path_distance < target_distance ? path_distance : target_distance;
            else if (path_distance >= 0.0f)
                *distance = path_distance;
            else if (target_distance >= 0.0f)
                *distance = target_distance;
        }
    }
    return *distance >= 0.0f;
}
