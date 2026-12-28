// Unit 1443: one movement step. It requests the movement's action and, unless the cast along the velocity
// is blocked on the spot or the owner is held or frozen, plays it and applies the motion. The velocity is
// then clamped to the maximum speed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CFrozenComponent.h"
#include "game/CMovementComponent.h"
#include "types.h"

#include <float.h>

using base::math::CVector3D;
using base::math::Vector3;

// The movement: an action state at +0x6f8 and a cast between two points (vtable slot 0x390).
struct UnkMovement_970f2c {
    void** vtable;
    u8 pad_0x8[0x6f0];
    u32 state;  // 0x6f8

    // Casts from `from` to `to`; `hit` gets where it stopped. True when nothing was in the way.
    bool Cast(const Vector3* from, const Vector3* to, Vector3* hit) {
        typedef bool (*Fn)(UnkMovement_970f2c*, const Vector3*, const Vector3*, Vector3*);
        return reinterpret_cast<Fn>(vtable[0x390 / 8])(this, from, to, hit);
    }
};
static_assert(__builtin_offsetof(UnkMovement_970f2c, state) == 0x6f8, "UnkMovement_970f2c layout");

struct UnkHold_970f2c {
    u8 pad_0x0[0x70];
    u32 kind;  // 0x70
};

struct UnkMoveOwner_970f2c {
    u8 pad_0x0[0x1b8];
    UnkHold_970f2c* hold;  // 0x1b8
    u8 pad_0x1c0[0x60];
    UnkStruct_7101176ea8* animation;  // 0x220
    u8 pad_0x228[0xa0];
    void* frozen;  // 0x2c8
};
static_assert(__builtin_offsetof(UnkMoveOwner_970f2c, frozen) == 0x2c8, "UnkMoveOwner_970f2c layout");

struct UnkMover_970f2c {
    u8 pad_0x0[0x30];
    UnkMoveOwner_970f2c* owner;    // 0x30
    UnkMovement_970f2c* movement;  // 0x38
    u8 pad_0x40[0x60];
    f32 max_speed;     // 0xa0
    bool clamp_speed;  // 0xa4
};

// The step's state: the time, a transform (3x4, its translation in the last column), the motion and
// the velocity.
struct UnkMoveState_970f2c {
    f32 time;
    f32 transform[3][4];  // 0x4
    u8 pad_0x34[0x2c];
    CVector3D motion;    // 0x60
    CVector3D velocity;  // 0x6c
    u8 block_0x78[0x40];
    u8 block_0xb8[0x8];

    Vector3 Translation() const { return Vector3{transform[0][3], transform[1][3], transform[2][3]}; }
};
static_assert(__builtin_offsetof(UnkMoveState_970f2c, block_0xb8) == 0xb8, "UnkMoveState_970f2c layout");

struct UnkMovement3_ovb0048;
char* fn_71010c98ec(char* p0, char* p1, char* p2);

// The key of the empty id.
static constexpr u64 kEmptyKey = 0xf4061ff25a2163d6ull;

inline bool IsNearValue_970f2c(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

// Whether two points are within `tolerance` of each other on every axis.
template <class A, class B>
inline bool IsNearPoint_970f2c(const A& a, const B& b, f32 tolerance) {
    return IsNearValue_970f2c(a.x, b.x, tolerance) && IsNearValue_970f2c(a.y, b.y, tolerance) &&
           IsNearValue_970f2c(a.z, b.z, tolerance);
}

void fn_7100970f2c(UnkMover_970f2c* self, UnkMoveState_970f2c* state, void* out) {
    if (self->owner->animation) {
        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        UnkMovement_970f2c* movement = self->movement;
        fn_71010c98ec(reinterpret_cast<char*>(movement), reinterpret_cast<char*>(&movement->state),
                      reinterpret_cast<char*>(&request));
        if (request.action != -1) {
            Vector3 from = state->Translation();
            const CVector3D& v = state->velocity;
            auto tmp = v.x;
            auto x = from.x;
            auto z = v.z;
            Vector3 to(tmp + x, v.y + from.y, from.z + z);
            Vector3 hit = to;
            const CVector3D zero = {0.0f, 0.0f, 0.0f};
            if (!IsNearPoint_970f2c(state->velocity, zero, 0.1f) && !self->movement->Cast(&from, &to, &hit) &&
                IsNearPoint_970f2c(from, hit, 0.1f)) {
                // Blocked where it stands.
                self->movement->state = 6;
                state->velocity = zero;
                state->motion = zero;
            } else {
                UnkMoveOwner_970f2c* owner = self->owner;
                bool held = owner->hold && owner->hold->kind == 2;
                bool frozen = owner->frozen && fn_71007f9f20(owner->frozen);
                if (!held && !frozen &&
                    CAnimationComponent_SendActionRequestRecordToTrack(
                        self->owner->animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
                        kEmptyKey)) {
                    state->motion = zero;
                    state->velocity = zero;
                    fn_71010d1e88(reinterpret_cast<UnkMovement3_ovb0048*>(self->movement), state->block_0xb8,
                                  &state->motion, state->time, &state->velocity, state->block_0x78, out);
                }
            }
        }
    }

    CVector3D velocity = state->velocity;
    f32 length = base::math::Length(velocity);
    if (length > 0.0f && self->clamp_speed && self->max_speed < FLT_MAX && length > self->max_speed) {
        CVector3D clamped = velocity * self->max_speed * (1.0f / length);
        state->velocity = clamped;
        state->motion = clamped;
    }
}
