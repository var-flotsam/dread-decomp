// CCharacterMovement unit: contact handler. Runs the contact query, then removes from the
// velocity (at +0x2c) its component into the contact normal (at +0x20).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/CCharacterMovement.h"
#include "types.h"

struct UnkContact_l9778e8 {
    u8 pad_0x0[0x20];
    base::math::CVector3D normal;
};

struct UnkMoveState_l9778e8 {
    u8 pad_0x0[0x2c];
    base::math::CVector3D velocity;
};

u32 fn_7100977864(UnkContact_l9778e8* contact, void* a, void* b, void* c, void* d, UnkMoveState_l9778e8* state,
                  void* extra) {
    fn_710097762c(contact, b, b, d, state, extra);
    f32 into = base::math::Dot(state->velocity, contact->normal);
    into = !(into < 0.0f) ? into : 0.0f;
    const base::math::CVector3D push = contact->normal * into;
    state->velocity.x -= push.x;
    state->velocity.y -= push.y;
    state->velocity.z -= push.z;
    return 1;
}
