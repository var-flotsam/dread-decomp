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
//     the composition keeps each only where both the object and its parent have it;
//   - in_root_tree: see the member.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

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
    // Set only on the GUI manager's root object: its set-up (fn_71011b2f58) builds the root and sets it
    // through fn_71011d0030, the one writer of the local copy besides the constructor (fn_71011cce1c),
    // which clears both. The composition (fn_7100b1c56c) takes the parent's, so in the derived copy it says
    // the object hangs, through its parents, under that root (the name is inferred). The readers gate on it
    // so: the Enabled and Disabled events (kinds 0 and 1) follow derived enabled together with it
    // (fn_71011cdce8 and the parent setter fn_71011cef74), the root gives focus only to an object that has
    // it (fn_71011b6bbc), and a Focusable change reaches the root only while it is set (fn_71011cf2a4).
    bool in_root_tree = false;
};
static_assert(sizeof(DisplayState) == 0x40, "GUI::DisplayState layout");

}  // namespace GUI
