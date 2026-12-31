// game::logic::collision::CCircleShape2D unit (tools/tu_map.py): the circle's box in the world, its centre (the
// origin) moved by a transform's translation and grown by the radius (+0xa8), at the translation's z.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkBox2D.h"
#include "game/UnkBox3.h"
#include "game/UnkBoxTransform.h"
#include "game/UnkCircle2D.h"
#include "types.h"

using base::math::CVector2D;

struct UnkCircleShape2D_ld617d8 {
    u8 pad_0x0[0xa8];
    f32 radius;  // 0xa8
};

// A 2D box from its centre and size.
static inline UnkBox2D CenteredBox_d617d8(CVector2D center, CVector2D size) {
    CVector2D half = {size.x * 0.5f, size.y * 0.5f};
    return UnkBox2D{center.x - half.x, center.y - half.y, center.x + half.x, center.y + half.y};
}

UnkBox3 fn_7100d617d8(const UnkCircleShape2D_ld617d8* self, const UnkBoxTransform* transform) {
    UnkCircle2D circle = {0.0f, 0.0f, self->radius};
    circle.x += transform->m[0][3];
    circle.y += transform->m[1][3];
    f32 size = circle.radius + circle.radius;
    UnkBox2D box = CenteredBox_d617d8(CVector2D{circle.x, circle.y}, CVector2D{size, size});
    f32 z = transform->m[2][3];
    return UnkBox3{{box.x0, box.y0, z}, {box.x1, box.y1, z}};
}
