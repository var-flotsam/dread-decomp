// CCharacterMovement unit: contact handler. Runs the contact query, then removes from the
// velocity (at +0x2c) its component into the contact normal (at +0x20). Names and layouts are placeholders.
#include "base/math/CVectorOps.h"
#include "types.h"

struct UnkContact_l9778e8 {
    u8 pad_0x0[0x20];
    base::math::CVector3D normal;
};

struct UnkMoveState_l9778e8 {
    u8 pad_0x0[0x2c];
    base::math::CVector3D velocity;
};

void fn_710097762c(UnkContact_l9778e8* contact, void* b, void* a, void* d, UnkMoveState_l9778e8* state, void* extra);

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
