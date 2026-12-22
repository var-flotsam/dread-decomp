// CCharacterMovement unit: base contact handler. Runs the contact query, then removes from the
// velocity (at +0x2c) its component into the contact normal (at +0x20). Names and layouts are placeholders.
#include "base/math/CVectorOps.h"
#include "types.h"

struct UnkCharacterMovement_l9778e8 {
    u8 pad_0x0[0x3f8];
    u8 field_0x3f8;
};

struct UnkContact_l9778e8 {
    u8 pad_0x0[0x20];
    base::math::CVector3D normal;
};

struct UnkMoveState_l9778e8 {
    u8 pad_0x0[0x2c];
    base::math::CVector3D velocity;
};

void fn_710097762c(UnkContact_l9778e8* contact, void* b, void* a, void* d, UnkMoveState_l9778e8* state, void* extra);

// The caller's names for the same objects, declared with these types in its file.
struct UnkEnemyMovement_p;
struct UnkContact_p;

u32 fn_71009778e8(UnkEnemyMovement_p* movement, UnkContact_p* hit, void* a, void* b, void* c, void* d, void* e) {
    UnkCharacterMovement_l9778e8* self = reinterpret_cast<UnkCharacterMovement_l9778e8*>(movement);
    UnkContact_l9778e8* contact = reinterpret_cast<UnkContact_l9778e8*>(hit);
    UnkMoveState_l9778e8* state = static_cast<UnkMoveState_l9778e8*>(e);
    fn_710097762c(contact, b, a, d, state, &self->field_0x3f8);
    f32 into = base::math::Dot(state->velocity, contact->normal);
    into = !(into < 0.0f) ? into : 0.0f;
    const base::math::CVector3D push = contact->normal * into;
    state->velocity.x -= push.x;
    state->velocity.y -= push.y;
    state->velocity.z -= push.z;
    return 1;
}
