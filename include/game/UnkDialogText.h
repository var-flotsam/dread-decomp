#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/WideString.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkGuiLabel.h"
#include "types.h"

// The text the language gives for a key (fn_710119d040), with its destructor.
struct UnkDialogText : UnkGuiText {
    ~UnkDialogText() { fn_7100066e44(this); }
    const u32* Chars() const {
        return reinterpret_cast<const u32*>(reinterpret_cast<const base::WideString*>(this)->characters);
    }
};
