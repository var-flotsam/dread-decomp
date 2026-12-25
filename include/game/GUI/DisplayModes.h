#pragma once

// The modes the GUI's display objects are drawn in. The enums' names are inferred; so are the names of TextBorder's
// values. The others' values have the names the game gives them, which the reflected properties read and set the modes by.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace GUI {

// BlendMode of GUI::CSprite and GUI::CSpriteGrid (the names at 0x7101cb6858).
enum class SpriteBlendMode : s32 { AlphaBlend, Additive };

// USelMode and VSelMode of GUI::CSprite (the names at 0x7101cb6868): what of the image is shown along one axis when the
// object is not as large as it. Scale stretches the whole image; the others keep its size and cut it to the object, from
// its start, around its centre or up to its end.
enum class TextureFit : s32 { Scale, Ini, Center, End };

// TextAlignment of GUI::CLabel and GUI::CText (the names fn_7100b87860 stores at 0x7172768948).
enum class TextAlignment : s32 { Left, Centered, Right };

// TextVerticalAlignment of GUI::CLabel (the names fn_7100b87860 stores at 0x7172768960).
enum class TextVerticalAlignment : s32 { Top, Centered, Bottom };

// What fn_71001c54d4 draws in black behind a label's text: one copy set off by 4 or by 7 units, or ten copies in a circle
// of 4 or of 7 units.
enum class TextBorder : s32 { None, Shadow, LargeShadow, Outline, LargeOutline };

}  // namespace GUI
