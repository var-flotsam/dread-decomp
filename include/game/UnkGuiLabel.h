#pragma once

// GUI::CLabel (tools/tu_map.py unit 2752, named after the class by reflection) as the hand-written
// screens and menus use it: a display object (game/UnkGuiDisplayObject.h) that shows a text. Only
// the setters the callers share are declared; the names and the layout are placeholders.
//
// Names, layouts and comments in this file: (checked #1412)

#include "game/UnkGuiDisplayObject.h"
#include "types.h"

// A text of 32-bit characters as the label's text setter reads it (0x20 bytes: the characters at
// +0x8, null when empty, and their count at +0x10). The callers build it on derived types that add
// its constructor from UTF-32 text (fn_7100066a50) and its destructor (fn_7100066e44).
struct UnkGuiText {
    u8 unk_0x0[0x20];
};
static_assert(sizeof(UnkGuiText) == 0x20, "UnkGuiText placeholder layout");

struct UnkGuiLabel : UnkGuiDisplayObject {
    u8 pad_0x198[0x2f8 - 0x198];
    u32 field_0x2f8;
    u8 pad_0x2fc[0x340 - 0x2fc];
};
static_assert(sizeof(UnkGuiDisplayObject) == 0x198 && sizeof(UnkGuiLabel) == 0x340, "layout");

// Sets the label's text (+0x238; nothing happens when it is the same, unless `force`) and builds the text
// it shows from it (+0x218), the localization keys in it replaced by their texts; vf_0x88 runs when the
// shown text changes.
void fn_71011ec468(UnkGuiLabel* self, const UnkGuiText& text, bool force);

// Set the label's TextAlignment (+0x2b4: left, centred, right) and TextVerticalAlignment (+0x328: top,
// centred, bottom), both reflected; a change places the laid-out lines again (fn_71011ec768). Defined in the
// unit's generated code.
void fn_71011ed018(UnkGuiLabel* self, u32 value);
void fn_71011ed084(UnkGuiDisplayObject* self, u32 value);
