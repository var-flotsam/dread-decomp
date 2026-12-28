#pragma once

// The text of a GUI::CLabel as it is laid out (GUI::CLabel's pages): pages of lines, each line a scene text with the sprites
// and glyphs its tags name. The layout (fn_71011ed1e8) makes them and fn_71011ec314 deletes them. No reflection type, RTTI
// or string names the three structures: their names and their members' are inferred from those functions and from the
// alignment (fn_71011eec70) and the refresh (fn_71011ec768). Lengths and places are in the units of the stage.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/LinkedList.h"
#include "base/WideString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

class SceneText;

namespace GUI {

// A sprite or a font's glyph inside a line.
struct LabelGlyph {
    u32 kind;                       // 0x0: 0 a sprite, 1 a font's glyph, 0x7fffffff none
    base::global::CStrId sprite;    // 0x8: the sprite's name
    u8 font;                        // 0x10: which font the glyph is of
    u16 code;                       // 0x12: the glyph's code
    f32 x;                          // 0x14
    f32 y;                          // 0x18
    f32 line_offset;                // 0x1c: how far the alignment moves the line
    f32 scale;                      // 0x20
    s32 stage_key;                  // 0x24: the stage scene_object was made for, 0x7fffffff for none
    void* scene_object;             // 0x28: what shows it, given back to the GUI root with the glyph
};
static_assert(sizeof(LabelGlyph) == 0x30, "GUI::LabelGlyph layout");

struct LabelLine {
    s32 stage_key;                                // 0x0: the stage scene_text was made for
    base::WideString text;                        // 0x8
    f32 width;                                    // 0x28
    f32 x;                                        // 0x2c: where the line starts
    f32 y;                                        // 0x30
    f32 x_offset;                                 // 0x34: how far the label's text_alignment moves the line
    f32 y_offset;                                 // 0x38: how far its text_vertical_alignment does
    base::global::CRntVector<LabelGlyph> glyphs;  // 0x40
    SceneText* scene_text;                        // 0x68: the scene object that shows the text
};
static_assert(sizeof(LabelLine) == 0x70, "GUI::LabelLine layout");

struct LabelPage {
    f32 width;                           // 0x0
    f32 height;                          // 0x4
    base::LinkedList<LabelLine*> lines;  // 0x8
};
static_assert(sizeof(LabelPage) == 0x38, "GUI::LabelPage layout");

}  // namespace GUI
