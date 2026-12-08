// CCharacterMovement unit: contact handler. Runs the contact query, then removes from the
// velocity (at +0x2c) its component into the contact normal (at +0x20). Names and layouts are placeholders.
#include "types.h"

struct UnkVec3_l977864 {
    f32 x, y, z;
};

struct UnkContact_l9778e8 {
    u8 pad_0x0[0x20];
    UnkVec3_l977864 normal;
};

struct UnkMoveState_l9778e8 {
    u8 pad_0x0[0x2c];
    UnkVec3_l977864 velocity;
};

void fn_710097762c(UnkContact_l9778e8* contact, void* b, void* a, void* d, UnkMoveState_l9778e8* state, void* extra);

static inline f32 Dot(const UnkVec3_l977864& a, const UnkVec3_l977864& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline UnkVec3_l977864 operator*(const UnkVec3_l977864& a, f32 s) {
    UnkVec3_l977864 r = {a.x * s, a.y * s, a.z * s};
    return r;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
u32 fn_7100977864(UnkContact_l9778e8* contact, void* a, void* b, void* c, void* d, UnkMoveState_l9778e8* state,
                  void* extra) {
    fn_710097762c(contact, b, b, d, state, extra);
    UnkVec3_l977864 v = state->velocity;
    UnkVec3_l977864 n = contact->normal;
    f32 into = Dot(v, n);
    into = !(into < 0.0f) ? into : 0.0f;
    UnkVec3_l977864 push = n * into;
    state->velocity.x = v.x - push.x;
    state->velocity.y = v.y - push.y;
    state->velocity.z = v.z - push.z;
    return 1;
}
