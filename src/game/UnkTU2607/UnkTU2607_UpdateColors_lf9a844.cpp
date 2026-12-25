// Unit 2607 of tools/tu_map.py: advances channel 8 of the environment's fades, blends its three colours from
// their start to their end and hands them to the object the environment manager keeps, when there is one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/reflection.h"
#include "game/UnkTU0.h"
#include "types.h"

using base::color::CColor4F;
using base::math::CVector4D;
using base::math::UnkVector4D;

struct UnkEnvironmentFade;

constexpr u32 kFadeChannels_lf9a844 = 29;

struct UnkFadePair_lf9a844 {
    UnkVector4D from;
    UnkVector4D to;
};

struct UnkFadeLayout_lf9a844 {
    u8 pad_0x0[0x10c];
    UnkFadePair_lf9a844 colors[3];  // 0x10c
    u8 pad_0x16c[0x348 - 0x16c];
    f32 progress[kFadeChannels_lf9a844];  // 0x348
    f32 duration[kFadeChannels_lf9a844];  // 0x3bc
    bool done[kFadeChannels_lf9a844];  // 0x430

    void Advance(u32 i, f32 dt) {
        if (duration[i] <= 0.001f) {
            progress[i] = 1.0f;
            done[i] = true;
        } else {
            progress[i] = dt / duration[i] + progress[i];
            if (progress[i] >= 0.99f) {
                progress[i] = 1.0f;
                done[i] = true;
            } else {
                done[i] = false;
            }
        }
    }
};
static_assert(__builtin_offsetof(UnkFadeLayout_lf9a844, progress) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkFadeLayout_lf9a844, done) == 0x430, "layout");

struct UnkColors_lf9a844 {
    u8 pad_0x0[0x3c];
    CVector4D field_0x3c;
    u8 pad_0x4c[0x10];
    CVector4D field_0x5c;
    CVector4D field_0x6c;
};

struct UnkInner_lf9a844 {
    u8 pad_0x0[0x78];
    UnkColors_lf9a844* field_0x78;  // 0x78
};

static inline f32 NonNegative(f32 v) { return v <= 0.0f ? 0.0f : v; }

struct Unk_lf9a844 {
    u8 pad_0x0[0x140];
    UnkInner_lf9a844* field_0x140;  // 0x140
};

struct UnkEnvManager_lf9a844 {
    u8 pad_0x0[0x498];
    Unk_lf9a844* field_0x498;  // 0x498
};

static inline UnkVector4D FadeLerp4(f32 t, const UnkVector4D& from, const UnkVector4D& to) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    UnkVector4D a = from * (1.0f - t);
    UnkVector4D b = to * t;
    return a + b;
}

static inline void ToColor(CColor4F* color, const UnkVector4D& v) {
    color->r = NonNegative(v.x);
    color->g = NonNegative(v.y);
    color->b = NonNegative(v.z);
    color->a = NonNegative(v.w);
}

static inline void SetColor(CVector4D* dst, const UnkVector4D& v) {
    UnkVector4D clamped(NonNegative(v.x), NonNegative(v.y), NonNegative(v.z), NonNegative(v.w));
    fn_710007b518(dst, &clamped);
}

void fn_7100f9a844(f32 dt, UnkEnvironmentFade* fade) {
    UnkFadeLayout_lf9a844* self = reinterpret_cast<UnkFadeLayout_lf9a844*>(fade);
    self->Advance(8, dt);
    auto* manager = static_cast<UnkEnvManager_lf9a844*>(g_unk_7101d47368);
    if (!manager) {
        manager = static_cast<UnkEnvManager_lf9a844*>(AllocateObject(0x4c8, 0x3f));
        fn_7100d8ced8(manager);
        g_unk_7101d47368 = manager;
    }
    Unk_lf9a844* target = manager->field_0x498;
    CColor4F first;
    ToColor(&first, FadeLerp4(self->progress[8], self->colors[0].from, self->colors[0].to));
    CColor4F second;
    ToColor(&second, FadeLerp4(self->progress[8], self->colors[1].from, self->colors[1].to));
    CColor4F third;
    ToColor(&third, FadeLerp4(self->progress[8], self->colors[2].from, self->colors[2].to));
    if (target) {
        {
            const UnkVector4D color = fn_7100030878(&first);
            SetColor(&target->field_0x140->field_0x78->field_0x3c, color);
        }
        {
            const UnkVector4D color = fn_7100030878(&second);
            SetColor(&target->field_0x140->field_0x78->field_0x5c, color);
        }
        {
            const UnkVector4D color = fn_7100030878(&third);
            SetColor(&target->field_0x140->field_0x78->field_0x6c, color);
        }
    }
}
