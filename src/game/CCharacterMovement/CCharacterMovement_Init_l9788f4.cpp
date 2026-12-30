// Unit 1445 (CCharacterMovement): starts a MovementStep (game/MovementStep.h) from a time and a source's transform:
// start and end both that transform, no displacement, an identity rotation and end_valid set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/MovementStep.h"
#include "types.h"

struct UnkMoveParams_l9788f4 {
    f32 values[23];

    UnkMoveParams_l9788f4& operator=(const UnkMoveParams_l9788f4& other) {
        for (u32 i = 0; i < 23; ++i)
            values[i] = other.values[i];
        return *this;
    }
};
static_assert(sizeof(UnkMoveParams_l9788f4) == 0x5c, "layout");

struct UnkMoveState_l9788f4;

struct UnkMoveSource_l9788f4 {
    u8 unk_0x0[0x38];
    UnkMoveParams_l9788f4 params;  // 0x38
};

void fn_71009788f4(UnkMoveState_l9788f4* state, f32 time, const UnkMoveSource_l9788f4* source) {
    auto* self = reinterpret_cast<MovementStep*>(state);
    self->time = time;
    *reinterpret_cast<UnkMoveParams_l9788f4*>(&self->start) = source->params;
    self->rotation = base::math::Matrix44{};
    self->full_displacement.x = 0.0f;
    self->full_displacement.y = 0.0f;
    self->full_displacement.z = 0.0f;
    self->displacement.x = 0.0f;
    self->displacement.y = 0.0f;
    self->displacement.z = 0.0f;
    self->rotation.m[15] = 1.0f;
    self->rotation.m[10] = 1.0f;
    self->rotation.m[5] = 1.0f;
    self->rotation.m[0] = 1.0f;
    *reinterpret_cast<UnkMoveParams_l9788f4*>(&self->end) = source->params;
    self->end_valid = 1;
}
