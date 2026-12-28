// State-change handler of a component (old state in w1, new one in w2). Going from state 1 to 2 flips the
// flag at +0x146e8 when the value at +0x146e4 is negative; going from 2 to 1 hands a parameter block
// (vtable g_unk_7101a25fb0, kind 6, carrying that flag) to fn_71006f4b0c and stores three components of
// the owner's matrix as a vector at +0x146e0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "game/behaviortree/CGoToSideAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkOwner_71003f832c {
    u8 pad_0x0[0x38];
    u8 field_0x38[0x1e0];
    void* field_0x218;
    u8 pad_0x220[0x78];
    void* field_0x298;
};

// The kind-6 block.
struct UnkParams6 {
    void** vtable;
    base::math::CVector3D field_0x8;
    bool field_0x14;
    u8 pad_0x15[3];
    f32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    void* field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 field_0x38;
    u8 field_0x39;
};

struct UnkState_3f832c {
    f32 field_0x0;
    u8 field_0x4;
};

struct UnkComponent_71003f832c {
    u8 pad_0x0[0x30];
    UnkOwner_71003f832c* field_0x30;
    u8 pad_0x38[0x146a8];
    u8 field_0x146e0[4];
    UnkState_3f832c field_0x146e4;
};

void fn_71003f832c(UnkComponent_71003f832c* self, u32 old_state, u32 new_state) {
    if (old_state == new_state)
        return;
    UnkState_3f832c* state = &self->field_0x146e4;
    if (old_state == 1 && new_state == 2) {
        if (state->field_0x0 < 0.0f)
            state->field_0x4 ^= 1;
        return;
    }
    if (old_state == 2 && new_state == 1) {
        UnkOwner_71003f832c* owner = self->field_0x30;
        if (owner->field_0x218) {
            UnkParams6 params;
            params.field_0x8 = {};
            params.field_0x14 = false;
            params.field_0x30 = 0;
            params.field_0x20 = nullptr;
            params.field_0x28 = nullptr;
            params.vtable = g_unk_7101a25fb0 + 2;
            params.field_0x34 = 6;
            params.field_0x38 = state->field_0x4;
            params.field_0x39 = 1;
            params.field_0x18 = 1.0f;
            params.field_0x1c = 1;
            fn_71006f4b0c(owner->field_0x298, &params, 1);
            const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->field_0x30->field_0x38));
            f32 x = m.m[1];  // the second column
            f32 y = m.m[5];
            f32 z = m.m[9];
            UnkVec3 v = {x, y, z};
            fn_710007b444(self->field_0x146e0, &v);
        }
    }
}
