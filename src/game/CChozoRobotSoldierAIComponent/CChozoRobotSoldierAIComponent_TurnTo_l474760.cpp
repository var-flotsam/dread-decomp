// CChozoRobotSoldierAIComponent's unit: the direction the robot soldier has to turn to: towards the first point of
// its path that is not at its own x, else the direction it moves in. False when it faces that way already; out
// then holds the direction it faces.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkPathPoint_l474760 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const f32* vf_0x18();  // the point's position
    u8 pad_0x8[0x118];
};
static_assert(sizeof(UnkPathPoint_l474760) == 0x120, "layout");

struct UnkPathPoints_l474760 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 vf_0x28();  // the number of points
};

// The path-following component: its points lie one after another from +0x19e4, 4-byte aligned.
struct UnkPathAI_l474760 {
    u8 pad_0x0[0x19c0];
    bool has_path;  // 0x19c0
    u8 pad_0x19c1[0x17];
    u8 points[0xc];     // 0x19d8, an UnkPathPoints_l474760
    u8 point[1][0x120];  // 0x19e4, an UnkPathPoint_l474760 each

    UnkPathPoints_l474760* Points() { return reinterpret_cast<UnkPathPoints_l474760*>(points); }
    UnkPathPoint_l474760* Point(u64 i) { return reinterpret_cast<UnkPathPoint_l474760*>(point[i]); }
};
static_assert(__builtin_offsetof(UnkPathAI_l474760, point) == 0x19e4, "layout");

struct UnkMovement_l474760 {
    u8 pad_0x0[0x70];
    Vector3 direction;  // 0x70
};

struct UnkSoldierActor_l474760 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x178];
    UnkMovement_l474760* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    UnkPathAI_l474760* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkSoldierActor_l474760, ai) == 0x240, "layout");

struct UnkSoldierAI_l474760 {
    u8 pad_0x0[0x30];
    UnkSoldierActor_l474760* actor;  // 0x30
};

__attribute__((visibility("hidden"))) extern const f32 g_unk_7101649820[3];  // the x, y and z of right
__attribute__((visibility("hidden"))) extern const f32 g_unk_710164982c[3];  // and of left

static inline const Vector3& AsVector3(const f32* v) {
    return reinterpret_cast<const Vector3&>(*v);
}

static inline bool IsNear(f32 value, f32 target, f32 tolerance) {
    const f32 low = target - tolerance;
    const f32 high = target + tolerance;
    return (value <= high) & (value >= low);
}

static inline f32 Sign(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

// The x of the direction the actor faces.
static inline f32 FacingX(const UnkSoldierActor_l474760* actor) {
    return fn_710002614c(&actor->transform).m[2];
}

// The direction the soldier moves in, when it does not face that way.
static inline bool TurnToMovement(UnkSoldierAI_l474760* self, Vector3* out) {
    if (Sign(self->actor->movement->direction.x) != Sign(FacingX(self->actor))) {
        *out = self->actor->movement->direction;
        return true;
    }
    return false;
}

bool fn_7100474760(UnkSoldierAI_l474760* self, Vector3* out) {
    const Matrix44& world = fn_710002614c(&self->actor->transform);
    *out = Vector3(world.m[2], world.m[6], world.m[10]);

    UnkPathAI_l474760* ai = self->actor->ai;
    if (ai->has_path) {
        for (u64 i = 0; i < ai->Points()->vf_0x28(); i++) {
            const f32 point_x = *ai->Point(i)->vf_0x18();
            const f32 own_x = self->actor->transform.m[3];
            if (!IsNear(own_x, point_x, 0.001f)) {
                const f32 side = Sign(point_x - own_x);
                if (side != Sign(FacingX(self->actor))) {
                    *out = AsVector3(side > 0.0f ? g_unk_7101649820 : g_unk_710164982c);
                    return true;
                }
                return false;
            }
        }
        return TurnToMovement(self, out);
    }
    return TurnToMovement(self, out);
}
