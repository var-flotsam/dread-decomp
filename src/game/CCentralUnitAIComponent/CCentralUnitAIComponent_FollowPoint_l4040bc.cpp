// CCentralUnitAIComponent unit: moves the owner toward the point it follows, at 800 units a second, or 100 once that
// point has reached its goal; the point jumps to the goal when the owner has reached it or is over 50 units off the goal.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::Vector3;

struct UnkCentralUnitAI_l4040bc {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146dc];
    Vector3 goal;    // 0x14714
    Vector3 follow;  // 0x14720: the point that the owner follows
};
static_assert(__builtin_offsetof(UnkCentralUnitAI_l4040bc, goal) == 0x14714, "layout");
static_assert(__builtin_offsetof(UnkCentralUnitAI_l4040bc, follow) == 0x14720, "layout");

inline Vector3 PositionOf_l4040bc(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline bool Differs_l4040bc(const f32& a, const f32& b) {
    return a - 0.001f > b || a + 0.001f < b;
}


inline bool Differs_l4040bc(const Vector3& a, const Vector3& b) {
    return Differs_l4040bc(a.x, b.x) || Differs_l4040bc(a.y, b.y) || Differs_l4040bc(a.z, b.z);
}

// Whether each coordinate of `a` lies within 0.001 of that of `b`, as in base/math/IsNear.h.
inline bool IsNear_l4040bc(const Vector3& a, const Vector3& b) {
    return a.x - 0.001f <= b.x && a.x + 0.001f >= b.x &&
           a.y - 0.001f <= b.y && a.y + 0.001f >= b.y &&
           a.z - 0.001f <= b.z && a.z + 0.001f >= b.z;
}

inline f32 DistanceSq_l4040bc(const Vector3& a, const Vector3& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

inline bool IsWithin_l4040bc(const Vector3& a, const Vector3& b, f32 distance) {
    return DistanceSq_l4040bc(a, b) <= distance * distance;
}

// `value` moved toward `target` by `step` at most.
inline f32 Approach_l4040bc(const f32& value, const f32& target, f32 step) {
    if (target > value) {
        f32 moved = step + value;
        return target < moved ? target : moved;
    }
    f32 moved = value - step;
    return target > moved ? target : moved;
}

inline Vector3 Approach_l4040bc(const Vector3& from, const Vector3& to, f32 step) {
    return Vector3(Approach_l4040bc(from.x, to.x, step), Approach_l4040bc(from.y, to.y, step),
                   Approach_l4040bc(from.z, to.z, step));
}

void fn_71004040bc(UnkCentralUnitAI_l4040bc* self, f32 dt) {
    UnkActor* owner = self->owner;
    Vector3 position = PositionOf_l4040bc(owner);
    if (Differs_l4040bc(position, self->follow)) {
        const f32 step = (IsNear_l4040bc(self->follow, self->goal) ? 100.0f : 800.0f) * dt;
        position = Approach_l4040bc(position, self->follow, step);
        if (!IsWithin_l4040bc(position, self->goal, 50.0f))
            self->follow = self->goal;
        else
            owner->vf_0xd0(&position, true);
    } else if (Differs_l4040bc(self->follow, self->goal)) {
        self->follow = self->goal;
    }
}
