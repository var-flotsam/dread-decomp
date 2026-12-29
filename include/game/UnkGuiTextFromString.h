#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/CEvent.h"
#include "game/UnkGuiLabel.h"

// A text of 32-bit characters built from a string out of line (fn_7100066b38).
struct UnkGuiTextFromString {
    UnkGuiText text;

    explicit UnkGuiTextFromString(const char* str) { fn_7100066b38(reinterpret_cast<UnkWideStr_0x20*>(this), str); }
    ~UnkGuiTextFromString() { fn_7100066e44(this); }
};
