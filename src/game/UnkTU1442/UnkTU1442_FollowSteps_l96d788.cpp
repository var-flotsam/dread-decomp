// Unit 1442: walks the object's list of path steps up to the first one that isn't passed yet, cutting the wanted
// motion short at each, and hands out the step reached, if any (its wait then shortens the time left).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1442.h"
#include "game/UnkTU376.h"
#include "reflected/CCharClassIgnoreSmartLinkRulesTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkMovement_l96d788 {
    void** vtable;

    base::math::Vector3 Facing() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkMovement_l96d788*)>(vtable[0x370 / 8])(this);
    }
};

// One step, seen as the 0x100-byte payload that fn_71002b5c90 copies.
struct UnkStep_l96d788 {
    u8 pad_0x0[4];
    CVector2D position;  // 0x4
    u8 pad_0xc[0xf4];
};
static_assert(sizeof(UnkStep_l96d788) == 0x100, "UnkStep_l96d788 layout");

struct UnkLinkSteps_l96d788 {
    u32 count;                  // 0x0
    UnkStep_l96d788 items[11];  // 0x4
    const UnkStep_l96d788& operator[](u64 i) const { return items[i]; }
};

struct UnkFollower_l96d788 {
    u8 pad_0x0[0x30];
    UnkActor* owner;                // 0x30
    UnkMovement_l96d788* movement;  // 0x38
    u8 pad_0x40[0x4c];
    f32 field_0x8c;  // the position followed from
    f32 field_0x90;
    u8 pad_0x94[0xac];
    UnkLinkSteps_l96d788 steps;  // 0x140
    u8 pad_0xc44[0x3c];
    f32 time_left;  // 0xc80
    bool has_time;  // 0xc84

    void SetTimeLeft(f32 time) {
        has_time = true;
        time_left = time;
    }
};
static_assert(__builtin_offsetof(UnkFollower_l96d788, steps) == 0x140, "UnkFollower_l96d788 layout");
static_assert(__builtin_offsetof(UnkFollower_l96d788, time_left) == 0xc80, "UnkFollower_l96d788 layout");

struct UnkSelf_l96f05c;
struct UnkTarget_l96f05c;
// Whether a step is behind.
bool fn_710096f05c(UnkSelf_l96f05c* self, UnkTarget_l96f05c* target, const CVector2D* from, bool near_only,
                   f32* out_distance);

// A 3D position or direction seen in the plane.
struct UnkProjected_l96d788 : CVector2D {
    explicit UnkProjected_l96d788(const CVector3D& v) { fn_710007b430(this, &v); }
    explicit UnkProjected_l96d788(const base::math::Vector3& v)
        : UnkProjected_l96d788(reinterpret_cast<const CVector3D&>(v)) {}
};

static inline CVector3D PositionOf(const UnkActor* actor) {
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    return CVector3D{x, y, z};
}

static inline bool IsNear(f32 value, f32 center, f32 tolerance) {
    f32 high = value + tolerance;
    f32 low = value - tolerance;
    return low <= center && high >= center;
}

static inline f32 Clamp(f32 value, f32 low, f32 high) {
    return value <= low ? low : value >= high ? high : value;
}

void fn_710096d788(char* self, __attribute__((noescape)) u64* a, char* list, __attribute__((noescape)) u32* out, bool flag) {
    UnkFollower_l96d788* follower = reinterpret_cast<UnkFollower_l96d788*>(self);
    CVector2D* motion = reinterpret_cast<CVector2D*>(a);
    bool go_on = true;
    for (u64 i = 0; i < follower->steps.count; ++i) {
        const UnkStep_l96d788& step = follower->steps[i];
        CVector2D position = {follower->field_0x8c, follower->field_0x90};
        const UnkProjected_l96d788 owner_position(PositionOf(follower->owner));

        f32 distance_sq = LengthSq(position - step.position);
        f32 distance = sqrtf(distance_sq);
        f32 wait;
        if (fn_710096f05c(reinterpret_cast<UnkSelf_l96f05c*>(follower),
                          reinterpret_cast<UnkTarget_l96f05c*>(const_cast<UnkStep_l96d788*>(&step)), &position,
                          i == follower->steps.count - 1, &wait)) {
            UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(follower->owner->field_0x220);
            if (!animation ||
                !fn_710117b348(animation, CCharClassIgnoreSmartLinkRulesTrack::refl_GetClass())) {
                if (LengthSq(*motion) > distance_sq)
                    *motion = *motion * (distance / Length(*motion));

                CVector2D direction = step.position - position;
                Normalize(direction);
                const UnkProjected_l96d788 facing(follower->movement->Facing());
                f32 facing_dot = Dot(direction, facing);
                // There, or a step close by that is faced from behind, and that only if asked.
                const bool behind = IsNear(facing_dot, -1.0f, 0.1f);
                if (IsNear(distance_sq, 0.0f, 0.1f) || (behind && flag && IsNear(distance, 0.0f, 10.0f))) {
                    *reinterpret_cast<bool*>(out) = true;
                    go_on = false;
                    if (!fn_71010cab0c(follower->movement)) {
                        fn_71002b5c90(reinterpret_cast<UnkObject_0x100*>(list),
                                      reinterpret_cast<const UnkObject_0x100*>(&step));
                        if (follower->has_time && follower->time_left != 3.4028235e38f)
                            follower->SetTimeLeft(Clamp(follower->time_left - wait, 0.0f, follower->time_left));
                    }
                }
            }
        }
        if (!go_on)
            break;
    }
}
