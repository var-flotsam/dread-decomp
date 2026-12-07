#include "types.h"
#include "base/UnkCloneHelpers.h"
#include "base/color/CColor4F.h"
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector4D.h"
#include "game/UnkGameManager.h"
#include "game/UnkPlayer.h"

struct UnkEnvironmentFade;
struct UnkEnvFadeColor;
void fn_7100f97f64(f32 time, UnkEnvironmentFade* self, const UnkEnvFadeColor* to);
void fn_7100f98f28(f32 to, f32 time, UnkEnvironmentFade* self);

struct Unk1_710118bd58 {
    u8 pad_0x0[0x260];
    u32 field_0x260;  // 0x260
    f32 field_0x264;  // 0x264
    f32 field_0x268;  // 0x268
    base::math::Matrix44 field_0x26c;  // 0x26c
};

struct UnkEnvManager_710118bd58 {
    u8 pad_0x0[0x28];
    u64 field_0x28;  // 0x28, the first word of the embedded UnkEnvironmentFade
};

struct Unk2_710118bd58 {
    u8 pad_0x0[0x38];
    Transform field_0x38;  // 0x38
};

// The fade of the environment manager singleton, which is created on first use.
static inline UnkEnvironmentFade* GetEnvFade_710118bd58() {
    void* env = g_unk_7101d47368;
    if (!env) {
        env = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(env);
        g_unk_7101d47368 = env;
    }
    return reinterpret_cast<UnkEnvironmentFade*>(&static_cast<UnkEnvManager_710118bd58*>(env)->field_0x28);
}

template <class T>
static inline s32 Sign_710118bd58(T v) {
    return (T(0) < v) - (v < T(0));
}

void fn_710118bd58(Unk1_710118bd58* self) {
    self->field_0x260 = 1;
    self->field_0x264 = 0.5f;

    UnkEnvironmentFade* fade = GetEnvFade_710118bd58();
    f32 time = self->field_0x264 * 0.5f;
    {
        base::color::CColor4F color(0.0f, 0.0f, 0.0f, 1.0f);
        base::math::UnkVector4D to = fn_7100030878(&color);
        fn_7100f97f64(time, fade, reinterpret_cast<const UnkEnvFadeColor*>(&to));
    }
    fade = GetEnvFade_710118bd58();
    fn_7100f98f28(-10.0f, self->field_0x264 * 0.5f, fade);

    Unk2_710118bd58* player = reinterpret_cast<Unk2_710118bd58*>(fn_7100dec788(g_unk_7101d47310));
    Transform* xform = &player->field_0x38;
    const base::math::Matrix44& matrix = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(xform));
    self->field_0x268 = static_cast<f32>(Sign_710118bd58(matrix.m[2])) * 1.5707964f;
    {
        base::math::CVector3D angle = xform->GetAngle();
        base::math::Matrix44 rotation = fn_7100078fc8(angle);
        base::math::CopyMatrix(&self->field_0x26c, rotation);
    }
}
