// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkSize_ovb0245.h"
#include "game/UnkTU54.h"
#include "game/UnkView_ovb0245.h"
#include "game/UnkXformNode.h"
#include "types.h"
#include "game/UnkTU178.h"
#include "game/UnkTU53.h"

static_assert(__builtin_offsetof(UnkView_ovb0245, matrix_valid) == 0x1ac, "layout");

static inline bool Differs(f32 current, f32 value) {
    f32 low = current - 0.001f;
    f32 high = current + 0.001f;
    return !(high >= value) || !(low <= value);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
base::math::Matrix44 fn_710019da10(UnkView_ovb0245* self, UnkSize_ovb0245* size, f32 x, f32 y) {
    base::math::Matrix44 result;
    __builtin_memset(&result, 0, sizeof(result));
    result.m[15] = 1.0f;
    result.m[10] = 1.0f;
    result.m[5] = 1.0f;
    result.m[0] = 1.0f;
    f32 width = (f32)size->width;
    f32 height = (f32)size->height;
    f32 aspect = width / height;
    base::math::Vector3 base = self->position;
    f32 py = y / aspect / height;
    py += base.y;
    base::math::Vector3 position(x / width + base.x, py, base.z);
    base::math::Matrix44 m = fn_71000791a8(position, base::math::Vector3(0.0f, 0.0f, 0.0f), self->scale);
    base::math::CopyMatrix(&result, m);
    fn_710015bf40(&result, aspect);
    return result;
}
