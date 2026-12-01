#pragma once

// UnkNode: one definition for the 2 sources that each wrote it out. Name and layout are placeholders.
#include "base/core/CBaseObject.h"
#include "types.h"

struct UnkNode {
    void** vtable;
    u8 pad_0x8[0x20];
    u64 field_0x28;
    u64 field_0x30;
    base::global::CRntVector<void*> field_0x38;
    u64 field_0x60;
    u32 field_0x68;
};
