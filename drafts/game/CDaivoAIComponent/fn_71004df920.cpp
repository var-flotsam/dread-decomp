#include "types.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkCameraCallbackBase_ovb0070.h"
#include "game/UnkTU341.h"
#include "base/math/Matrix44.h"
#include "game/UnkGrappleAnswer_b50.h"

struct Unk2_71004df920 {
    f32 field_0x0;  // 0x0
    f32 field_0x4;  // 0x4
};

struct Unk3_71004df920 {
    f32 field_0x0;  // 0x0
    f32 field_0x4;  // 0x4
    f32 field_0x8;  // 0x8
};

struct Unk0_71004df920 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 field_0x38;  // 0x38
    u8 pad_0x78[0x1b0];
    void* field_0x228;  // 0x228
};

struct UnkDaivoAIComponent_71004df920 {
    u8 pad_0x0[0x30];
    Unk0_71004df920* field_0x30;  // 0x30
};

extern const u64 g_unk_7101649be0;
const Unk2_71004df920& fn_71004e05cc();
bool fn_71004e05d8(const Unk3_71004df920* pos, const Unk3_71004df920* dir, const Unk3_71004df920* up);

static inline s32 SignOf(f32 value) {
    return (value > 0.0f) - (value < 0.0f);
}

static inline Unk3_71004df920 ScaledBy(const Unk3_71004df920& v, f32 s) {
    Unk3_71004df920 r = {v.field_0x0 * s, v.field_0x4 * s, v.field_0x8 * s};
    return r;
}

static inline void AddTo(Unk3_71004df920& a, const Unk3_71004df920& b) {
    a.field_0x0 += b.field_0x0;
    a.field_0x4 += b.field_0x4;
    a.field_0x8 += b.field_0x8;
}

static inline void NormalizeVec(Unk3_71004df920& v) {
    f32 length = __builtin_sqrtf(v.field_0x0 * v.field_0x0 + v.field_0x4 * v.field_0x4 + v.field_0x8 * v.field_0x8);
    f32 inv = 1.0f / (length + 0.0001f);
    v.field_0x0 *= inv;
    v.field_0x4 *= inv;
    v.field_0x8 *= inv;
}

bool fn_71004df920(UnkDaivoAIComponent_71004df920* self) {
    Unk3_71004df920 pos = {0.0f, 0.0f, 0.0f};
    fn_710117364c(self->field_0x30->field_0x228, &g_unk_7101649be0, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
    pos.field_0x8 = 0.0f;

    const base::math::Matrix44& m = fn_710002614c(&self->field_0x30->field_0x38);
    Unk3_71004df920 dir = {m.m[2], m.m[6], m.m[10]};
    const base::math::Matrix44& m2 = fn_710002614c(&self->field_0x30->field_0x38);
    Unk3_71004df920 up = {m2.m[1], m2.m[5], 0.0f};
    dir.field_0x8 = 0.0f;

    AddTo(pos, ScaledBy(dir, 50.0f));
    if (fn_71004e05d8(&pos, &dir, &up))
        return true;

    const Unk2_71004df920& v = fn_71004e05cc();
    dir = Unk3_71004df920{v.field_0x0 * (f32)SignOf(dir.field_0x0), v.field_0x4, 0.0f};
    NormalizeVec(dir);
    return fn_71004e05d8(&pos, &dir, &up);
}
