// UnkTU2772 (nn::atk): resolves a packed id (kind in the top byte, index in the low 24 bits) through the
// reference table for that kind and returns the first word of the entry, or -1. Kind 2 goes through
// an extra kind 1 id. Names and layouts are placeholders.
#include "game/UnkAtkRef.h"
#include "game/UnkAtkRefTable.h"
#include "types.h"

struct UnkAtkHolder {
    u32 field_0x0;
    s32 table1;  // 0x4
    u32 pad_0x8;
    s32 table2;  // 0xc
    u32 pad_0x10;
    s32 table3;  // 0x14
    u32 pad_0x18;
    s32 table5;  // 0x1c
    u32 pad_0x20;
    s32 table6;  // 0x24
};

template <typename Id>
static const u32* FindEntry(const UnkAtkHolder* self, u32 kind, s32 tableOffset, Id id) {
    if ((id >> 24) != kind)
        return nullptr;
    u32 index = id & 0xffffff;
    const UnkAtkRefTable* table = reinterpret_cast<const UnkAtkRefTable*>(reinterpret_cast<const u8*>(self) + tableOffset);
    if (index >= table->count)
        return nullptr;
    return reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(table) + table->refs[index].offset);
}

s32 fn_710120fe24(const UnkAtkHolder* self, u32 id) {
    const u32* entry;
    switch (id >> 24) {
    case 1:
        entry = FindEntry(self, 1, self->table1, id);
        break;
    case 2: {
        const u32* ref = FindEntry(self, 2, self->table2, id);
        if (ref == nullptr)
            return -1;
        u64 refId = *ref;
        entry = FindEntry(self, 1, self->table1, refId);
        if (entry == nullptr)
            return -1;
        return *entry;
    }
    case 3:
        entry = FindEntry(self, 3, self->table3, id);
        break;
    case 5:
        entry = FindEntry(self, 5, self->table5, id);
        break;
    case 6:
        entry = FindEntry(self, 6, self->table6, id);
        break;
    default:
        return -1;
    }
    if (entry == nullptr)
        return -1;
    return *entry;
}
