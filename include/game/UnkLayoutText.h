#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/CEvent.h"
#include "types.h"

// A text of 32-bit characters (game/UnkGuiLabel.h's UnkGuiText): the characters at +0x8, null when
// empty, and their count at +0x10. UnkLanguageText (game/UnkLanguageText.h), UnkDialogText
// (game/UnkDialogText.h), UnkGuiTextFromString (game/UnkGuiTextFromString.h) and base::WideString
// (base/WideString.h) are other views.
struct UnkLayoutText {
    u8 pad_0x0[0x8];
    const char32_t* chars;
    u32 count;
    u8 pad_0x14[0xc];

    explicit UnkLayoutText(const char32_t* text) { fn_7100066a50(this, text); }
    explicit UnkLayoutText(const char* text) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), text); }
    ~UnkLayoutText() { fn_7100066e44(this); }
};
static_assert(sizeof(UnkLayoutText) == 0x20, "UnkLayoutText layout");
