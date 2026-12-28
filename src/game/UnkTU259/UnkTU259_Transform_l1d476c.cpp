// Unit 259 (the graphics system): builds a scale-and-offset matrix for the render target and
// uploads it as a vertex uniform.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/tunable/CTunable.h"
#include "game/UnkRenderTargetA1.h"
#include "game/UnkTU178.h"
#include "game/UnkTU179.h"
#include "game/UnkTU181.h"
#include "types.h"

// The uniform fields of the render target this function reads.
struct UnkTargetUniforms_l1d476c {
    u8 pad_0x0[0x317ae18];
    u64 field_0x317ae18;  // the matrix uniform's location
    u8 pad_0x317ae20[0x317af68 - 0x317ae20];
    UnkUniformTables* field_0x317af68;  // the program state
};
static_assert(__builtin_offsetof(UnkTargetUniforms_l1d476c, field_0x317af68) == 0x317af68, "layout");

// Scales the matrix by x and y in place (the scale on the left).
inline void ScaleMatrix(base::math::Matrix44* m, f32 x, f32 y) {
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100079138(x, y, 1.0f), *m));
}

void fn_71001d476c(UnkRenderTargetA1* target, f32 a, f32 b, f32 c, f32 d) {
    UnkTargetUniforms_l1d476c* self = reinterpret_cast<UnkTargetUniforms_l1d476c*>(target);
    if (!self->field_0x317ae18)
        return;

    base::math::Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;

    ScaleMatrix(&m, c, fn_7100132fb0() * d);

    f32 scale = fn_7100132fb0();
    m.m[3] += a;
    m.m[7] += scale * b;
    m.m[11] += 0.0f;
    if (fn_710015c460() == 1)
        m.m[5] = -m.m[5];

    fn_710015bf40(&m, fn_7100132fa0());
    fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317ae18, 4, 1, &m, 1);
}
