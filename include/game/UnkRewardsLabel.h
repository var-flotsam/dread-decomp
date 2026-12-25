#pragma once

// The labels of the rewards screens (tools/tu_map.py unit 2596), kept in the tables g_unk_71729dc270 and
// g_unk_71729dc2a8 of game/UnkTU2596.h.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CStrId.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiLabel.h"
#include "types.h"

// Shows the text of a localization key.
static inline void ShowText(UnkGuiLabel* label, const char* key) {
    base::global::CStrId text(key, true);
    fn_71011ecfbc(label, reinterpret_cast<const char32_t*>(&text));
}
