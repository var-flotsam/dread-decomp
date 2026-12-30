// GUI::CSpriteGrid's unit: the size of one cell, the sprite sheet's texture size scaled by the model and
// then by the object's frame, or (-1, -1) when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/GUI/UnkGridSize_ovb0043.h"
#include "game/GUI/UnkSpriteGrid_ovb0043.h"
#include "game/GUI/UnkSpriteSheetItem_71011fd160.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "types.h"

// The model's texture size (width and height), scaled by the model and then by the frame `frame`.
static inline void GetScaledTextureSize(UnkGridSize_ovb0043* out, const UnkSpriteSheetItem_71011fd160* model,
                                        u32 width, u32 height, s32 frame) {
    base::math::CVector2D scale = {model->field_0x10, model->field_0x14};
    f32 h = (f32)height;
    f32 w = (f32)width;
    base::math::CVector2D size = {scale.x * w, scale.y * h};
    UnkLabelVec2 scaled = fn_71011b7fc8(g_unk_717271e8f8, frame, &size);
    out->y = scaled.y;
    out->x = scaled.x;
}

UnkGridSize_ovb0043 fn_71011fd160(UnkSpriteGrid_ovb0043* self) {
    UnkGridSize_ovb0043 result(-1.0f, -1.0f);
    UnkGridSize_ovb0043 cell(-1.0f, -1.0f);
    UnkGuiObjectState* state = fn_71011cde14(reinterpret_cast<UnkGuiDisplayObject*>(self));
    if (self->field_0x190 && state->stage_key != 0x7fffffff) {
        UnkSpriteSheetItem_71011fd160* model = self->field_0x1a0;
        u32 width = model->field_0x18->field_0x10;
        u32 height = model->field_0x18->field_0x14;
        if (width != 0 && height != 0) {
            GetScaledTextureSize(&cell, model, width, height, state->stage_key);
            if (cell.x >= 0.0f && cell.y >= 0.0f)
                result = fn_71011cf214(self, &cell);
        }
    }
    return result;
}
