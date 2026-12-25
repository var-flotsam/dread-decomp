// Unit 2755, as src/game/UnkGuiAnchor.cpp: a GUI item's extents, the smallest and the largest corner. A
// turned item takes them from its four corners; otherwise they are its offset and that plus its scaled
// size.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkGuiItemState.h"
#include "types.h"

using base::math::CVector2D;

void fn_71011f6624(const UnkGuiItemState* state, UnkGuiPos* corners);

// A corner copied word by word, as base::math::Vector3 copies.
struct UnkCorner_l1f638c {
    f32 x;
    f32 y;

    explicit UnkCorner_l1f638c(const CVector2D& other) {
        ((a_u32*)this)[0] = ((const a_u32*)&other)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&other)[1];
    }
};

// The item's extents: `min` gets its smallest corner and `max` its largest.
void fn_71011f638c(const UnkGuiAnchor* self, CVector2D* min, CVector2D* max) {
    const UnkGuiItemState* state = reinterpret_cast<const UnkGuiItemState*>(self);
    if (state->angle != 0.0f) {
        UnkGuiPos corners[4] = {UnkGuiPos(0.0f, 0.0f), UnkGuiPos(0.0f, 0.0f), UnkGuiPos(0.0f, 0.0f),
                                UnkGuiPos(0.0f, 0.0f)};
        fn_71011f6624(state, corners);
        *min = {__FLT_MAX__, __FLT_MAX__};
        *max = {-__FLT_MAX__, -__FLT_MAX__};
        for (u32 i = 0; i < 4; ++i) {
            const f32 x = corners[i].x;
            if (x > max->x)
                max->x = x;
            if (x < min->x)
                min->x = x;
            const f32 y = corners[i].y;
            if (y > max->y)
                max->y = y;
            if (y < min->y)
                min->y = y;
        }
    } else {
        const UnkGuiPos corner(0.0f, 0.0f);
        f32 x = state->scale_x * corner.x;
        f32 y = state->scale_y * corner.y;
        x += state->anchor.offset.x;
        y += state->anchor.offset.y;
        min->x = x;
        min->y = y;
        const f32 width = state->width * state->scale_x;
        const f32 height = state->height * state->scale_y;
        const UnkCorner_l1f638c origin(*min);
        max->x = width + origin.x;
        max->y = height + origin.y;
    }
}
