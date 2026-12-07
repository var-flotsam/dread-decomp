#pragma once

// GUI::DisplayState: where a display object sits and how it looks (0x40 bytes). GUI::CDisplayObject holds
// two (reflected/GUI/CDisplayObject.h): its own (local_state, +0x78), which its reflected properties read
// and set, and the same composed with its parent's (derived_state, +0x38) by fn_7100b1c56c
// (src/game/UnkGuiItemState.cpp). No reflection type, RTTI name or string names the type: its name and its
// members' are inferred from those readers. The display object's constructor (fn_71011cce1c) sets both
// copies to the values below.
//
// What the readers show:
//   - x_mode and y_mode say which point of the object x and y give, as the reflected property getters
//     (src/game/GUI/CDisplayObject/CDisplayObject_PlaceGetters_b44.cpp) and setters read them: 0 the
//     position (X, Y), 1 the centre (CenterX, CenterY), 2 the left or top edge (LeftX, TopY), 3 the right
//     or bottom edge (RightX, BottomY); each getter returns NaN when the mode is another one;
//   - angle, size, scale, depth and color are what the properties Angle, SizeX and SizeY, ScaleX and
//     ScaleY, Depth and ColorR to ColorA read (their getters, fn_71011d5184 to fn_71011d576c and
//     fn_71011d4ea8); the composition adds angles and depths and multiplies scales and colours;
//   - stage_key is the key of the GUI root's stage the object is drawn on: the StageID property's getter
//     (fn_71011d3cec) gives the name of the root's entry with this key (fn_71011b7a4c), and the
//     composition takes the parent's when it is INT32_MAX;
//   - enabled and visible are what the Enabled and Visible properties read (fn_71011d38ac, fn_71011d3954);
//     the composition keeps each only where both the object and its parent have it.

#include "base/math/CVector.h"
#include "types.h"

namespace GUI {

struct DisplayState {
    u32 x_mode = 0;
    u32 y_mode = 0;
    base::math::CVector2D position = {0.0f, 0.0f};
    f32 angle = 0.0f;
    base::math::CVector2D size = {1.0f, 1.0f};
    base::math::CVector2D scale = {1.0f, 1.0f};
    f32 depth = 0.0f;
    f32 color[4] = {1.0f, 1.0f, 1.0f, 1.0f};  // red, green, blue, alpha
    s32 stage_key = 0x7fffffff;
    bool enabled = true;
    bool visible = true;
    // Documented unknown: the constructor (fn_71011cce1c) clears it in both copies and the composition
    // (fn_7100b1c56c) copies the parent's; no other writer was found. Eight loads in the GUI root's unit and
    // five in the display object's test it on the derived copy (data/documented_unknowns.csv).
    bool field_0x3e = false;
};
static_assert(sizeof(DisplayState) == 0x40, "GUI::DisplayState layout");

}  // namespace GUI
