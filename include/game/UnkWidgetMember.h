#pragma once

// UnkWidgetMember: what the widget factories fn_7100151090..fn_7100151360 return. Each allocates
// an object and stores only its pointer at +0, so the member is 8 bytes. Name and layout are placeholders.
#include "types.h"

struct UnkWidgetMember {
    u8 data[8];
    UnkWidgetMember() {}
    UnkWidgetMember(const UnkWidgetMember&) {}
};
