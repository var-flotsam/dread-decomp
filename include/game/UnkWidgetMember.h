#pragma once

// UnkWidgetMember: what the widget factories fn_7100151090..fn_7100151360 return. Each allocates
// an object and stores only its pointer at +0, so the member is 8 bytes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkWidgetMember {
    u8 data[8];
    UnkWidgetMember() {}
    UnkWidgetMember(const UnkWidgetMember&) {}
};
