// CCharacterMovement unit: base contact handler. Runs the contact query, then removes from the
// velocity (at +0x2c) its component into the contact normal (at +0x20). Names and layouts are placeholders.
#include "types.h"

struct UnkCharacterMovement_l9778e8 {
    u8 pad_0x0[0x3f8];
    u8 field_0x3f8;
};

struct UnkContact_l9778e8 {
    u8 pad_0x0[0x20];
    f32 normal[3];
};

struct UnkMoveState_l9778e8 {
    u8 pad_0x0[0x2c];
    f32 velocity[3];
};

void fn_710097762c(UnkContact_l9778e8* contact, void* b, void* a, void* d, UnkMoveState_l9778e8* state, void* extra);

u32 fn_71009778e8(UnkCharacterMovement_l9778e8* self, UnkContact_l9778e8* contact, void* a, void* b, void* c, void* d,
                  UnkMoveState_l9778e8* state) {
    fn_710097762c(contact, b, a, d, state, &self->field_0x3f8);
    f32 nx = contact->normal[0];
    f32 ny = contact->normal[1];
    f32 nz = contact->normal[2];
    f32 vx = state->velocity[0];
    f32 vy = state->velocity[1];
    f32 vz = state->velocity[2];
    f32 into = vx * nx + vy * ny + vz * nz;
    into = !(into < 0.0f) ? into : 0.0f;
    state->velocity[0] = vx - nx * into;
    state->velocity[1] = vy - ny * into;
    state->velocity[2] = vz - nz * into;
    return 1;
}
