// Unit 2566 (CMinimapManager): a minimap callback that hands a copy of the given id entry to
// fn_7100e9d0b8 and reports false. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkMinimapIdEntry {
    CStrId id;
    u32 field_0x8;
    u8 field_0xc;
};

void fn_7100e9d0b8(void* self, const UnkMinimapIdEntry& entry);

bool fn_7100eb33c8(void* self, const UnkMinimapIdEntry& entry) {
    const UnkMinimapIdEntry copy = entry;
    fn_7100e9d0b8(self, copy);
    return false;
}
