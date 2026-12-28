// CDaivoAIComponent (unit 766): probes the navigation mesh ahead of the owner, then along a
// fallback direction when the first probe fails.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/Matrix44.h"
#include "game/CDaivoSpitAttack.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkGrappleAnswer_b50.h"

struct UnkVec3_71004df920 {
    f32 x;  // 0x0
    f32 y;  // 0x4
    f32 z;  // 0x8
    UnkVec3_71004df920(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkVec2_71004df920 {
    f32 x;  // 0x0
    f32 y;  // 0x4
};

struct UnkOwner_71004df920 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 field_0x38;  // 0x38
    u8 pad_0x78[0x1b0];
    void* field_0x228;  // 0x228
};

struct UnkDaivoAIComponent_71004df920 {
    u8 pad_0x0[0x30];
    UnkOwner_71004df920* field_0x30;  // 0x30
};

struct UnkNavPoint_b0012;

char* fn_71004e05cc();
bool fn_71004e05d8(const UnkNavPoint_b0012* pos, const UnkNavPoint_b0012* dir, const UnkNavPoint_b0012* up);

static inline bool Probe(const UnkVec3_71004df920& pos, const UnkVec3_71004df920& dir,
                         const UnkVec3_71004df920& up) {
    return fn_71004e05d8(reinterpret_cast<const UnkNavPoint_b0012*>(&pos),
                         reinterpret_cast<const UnkNavPoint_b0012*>(&dir),
                         reinterpret_cast<const UnkNavPoint_b0012*>(&up));
}

static inline s32 SignOf(f32 value) {
    return (value > 0.0f) - (value < 0.0f);
}

static inline void Normalize(UnkVec3_71004df920& v) {
    f32 length = __builtin_sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    f32 inv = 1.0f / (length + 0.0001f);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
}

struct ReflectedObject;

bool fn_71004df920(ReflectedObject* ai) {
    UnkDaivoAIComponent_71004df920* self = reinterpret_cast<UnkDaivoAIComponent_71004df920*>(ai);
    UnkVec3_71004df920 pos(0.0f, 0.0f, 0.0f);
    fn_710117364c(self->field_0x30->field_0x228, &g_unk_7101649be0, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
    pos.z = 0.0f;

    const base::math::Matrix44& m = fn_710002614c(&self->field_0x30->field_0x38);
    UnkVec3_71004df920 dir(m.m[2], m.m[6], m.m[10]);
    const base::math::Matrix44& m2 = fn_710002614c(&self->field_0x30->field_0x38);
    UnkVec3_71004df920 up(m2.m[1], m2.m[5], 0.0f);
    dir.z = 0.0f;

    UnkVec3_71004df920 ahead(dir.x * 50.0f, dir.y * 50.0f, dir.z * 50.0f);
    pos.x += ahead.x;
    pos.y += ahead.y;
    pos.z += ahead.z;
    if (Probe(pos, dir, up))
        return true;

    const UnkVec2_71004df920* side = reinterpret_cast<const UnkVec2_71004df920*>(fn_71004e05cc());
    f32 x = side->x * (f32)SignOf(dir.x);
    dir.y = side->y;
    dir.z = 0.0f;
    dir.x = x;
    Normalize(dir);
    return Probe(pos, dir, up);
}
