// Unit 224: a view's matrix with its position moved by (x, y) divided by the size, and the size's aspect ratio set.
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

base::math::Matrix44 fn_710019da10(UnkView_ovb0245* self, UnkSize_ovb0245* size, f32 x, f32 y) {
    base::math::Matrix44 result = {};
    result.m[15] = 1.0f;
    result.m[10] = 1.0f;
    result.m[5] = 1.0f;
    result.m[0] = 1.0f;
    f32 width = (f32)size->width;
    f32 height = (f32)size->height;
    f32 aspect = width / height;
    base::math::Vector3 position(x / width, y / aspect / height, 0.0f);
    position = base::math::Vector3(position.x + self->position.x, position.y + self->position.y, self->position.z);
    base::math::Matrix44 m = fn_71000791a8(position, base::math::Vector3(0.0f, 0.0f, 0.0f), self->scale);
    base::math::CopyMatrix(&result, m);
    fn_710015bf40(&result, aspect);
    return result;
}
