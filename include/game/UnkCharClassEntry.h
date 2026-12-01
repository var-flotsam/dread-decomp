#pragma once

// An entry of a character class component's table (CCharClassComponent::entries, 0x98 bytes): read from a file
// (fn_71011ad60c, src/game/CCharClassComponent/CCharClassComponent_Read_ovb0127.cpp), made by fn_71011ad29c and
// destroyed by fn_71011ad580 (src/game/UnkTU2742/UnkTU2742_CharEntry_ovb0216.cpp: a string id, an owned property
// bag, a command). Name and layout are placeholders.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkCharClassEntry_ovb0127 {
    u8 data[0x98];
};
