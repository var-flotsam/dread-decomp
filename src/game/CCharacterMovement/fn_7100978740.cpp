// Unit 1445 (CCharacterMovement): starts a MovementStep (game/MovementStep.h) from a time and a transform: start and
// end both that transform, no displacement, an identity rotation and end_valid set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/MovementStep.h"
#include "game/UnkMovementParams_l978740.h"
#include "types.h"

struct UnkMovementState_l978740;

static inline void CopyParams(Transform* to, const UnkMovementParams_l978740* from) {
    u32* words = reinterpret_cast<u32*>(to);
    for (u32 i = 0; i < 23; ++i)
        words[i] = from->values[i];
}

void fn_7100978740(UnkMovementState_l978740* state, f32 scale, const UnkMovementParams_l978740* params) {
    auto* self = reinterpret_cast<MovementStep*>(state);
    self->time = scale;
    CopyParams(&self->start, params);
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
    CopyParams(&self->end, params);
    self->end_valid = true;
}
