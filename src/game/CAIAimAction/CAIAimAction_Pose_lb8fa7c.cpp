// CAIAimAction's unit: when the blend space at +0xc0 is a base::animation::CBlendSpace1D, poses it
// (fn_71000121b0) with an identity matrix and the arguments passed on. Always true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIAimAction.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU19.h"
#include "types.h"

struct UnkAimBlendSpace_b8fb48 {
    virtual const base::reflection::CType* GetClass();
};

struct UnkAIAimAction_lb8fa7c {
    u8 pad_0x0[0xc0];
    UnkAimBlendSpace_b8fb48* blend;  // 0xc0
};

bool fn_7100b8fa7c(UnkAimAction* action, f32* angle, const base::math::Matrix44* matrix, u64* hash, UnkPosition* position,
                   bool flag, bool flag2) {
    UnkAimBlendSpace_b8fb48* blend = reinterpret_cast<UnkAIAimAction_lb8fa7c*>(action)->blend;
    if (blend && fn_710009d50c(blend->GetClass(), fn_71000062ac())) {
        base::math::Matrix44 m = {};
        m.m[15] = 1.0f;
        m.m[10] = 1.0f;
        m.m[5] = 1.0f;
        m.m[0] = 1.0f;
        fn_71000121b0(blend, angle, &m, matrix, hash, reinterpret_cast<const base::math::CVector3D*>(position), flag);
    }
    return true;
}
