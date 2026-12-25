// CSamusAimAction's unit (tools/tu_map.py unit 2209): while the animation (+0xb0, its type's hash at +0x30) is one
// of two aim animations, the blend space at +0xc0 (a base::animation::CBlendSpace1D) is posed (fn_71000121b0)
// with an identity matrix and the arguments passed on. Always true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU19.h"
#include "types.h"

struct UnkAimBlendSpace_b8fb48 {
    virtual const base::reflection::CType* GetClass();
};

struct UnkAimAnimType_ovb0115 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkAimAnim_ovb0115 {
    UnkAimAnimType_ovb0115* type;
};

struct UnkSamusAimAction_ovb0115 {
    u8 pad_0x0[0xb0];
    UnkAimAnim_ovb0115* anim;  // 0xb0
    u8 pad_0xb8[0x8];
    UnkAimBlendSpace_b8fb48* blend;  // 0xc0
};

bool fn_7100c9adbc(UnkSamusAimAction_ovb0115* self, f32* angle, const base::math::Matrix44* frame, const u64* boneId,
                   const base::math::CVector3D* target, bool flag, bool) {
    u64 hash = self->anim->type->hash;
    if (hash == 0x56ffaa4887b8e2e8ull || hash == 0x46cb3337bfed7326ull) {
        UnkAimBlendSpace_b8fb48* blend = self->blend;
        if (blend && fn_710009d50c(blend->GetClass(), fn_71000062ac())) {
            base::math::Matrix44 m = {};
            m.m[15] = 1.0f;
            m.m[10] = 1.0f;
            m.m[5] = 1.0f;
            m.m[0] = 1.0f;
            fn_71000121b0(blend, angle, &m, frame, boneId, target, flag);
        }
    }
    return true;
}
