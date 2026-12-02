// UnkTU2772 (nn::atk): resolves a packed id (kind in the top byte, index in the low 24 bits) through the
// reference table for that kind and returns the entry's value when its flag bit is set, else -1.
// Names and layouts are placeholders.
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
    u32 pad_0x28;
    s32 table4;  // 0x2c
};

// An entry whose flags byte sits at FlagOffset and whose value follows it by 4 bytes.
template <u32 FlagOffset>
struct UnkAtkFlaggedEntry {
    u8 pad[FlagOffset];
    u8 flags;
    u8 pad_flags[3];
    s32 value;
};

template <typename Entry>
static const Entry* FindEntry(const UnkAtkHolder* self, u32 kind, s32 tableOffset, u32 id) {
    u32 index = id & 0xffffff;
    if ((id >> 24) != kind)
        return nullptr;
    const UnkAtkRefTable* table = reinterpret_cast<const UnkAtkRefTable*>(reinterpret_cast<const u8*>(self) + tableOffset);
    if (index >= table->count)
        return nullptr;
    return reinterpret_cast<const Entry*>(reinterpret_cast<const u8*>(table) + table->refs[index].offset);
}

template <typename Entry>
static s32 FindValue(const UnkAtkHolder* self, u32 kind, s32 tableOffset, u32 id) {
    const Entry* entry = FindEntry<Entry>(self, kind, tableOffset, id);
    if (entry != nullptr && (entry->flags & 1))
        return entry->value;
    return -1;
}

s32 fn_710120ffc8(const UnkAtkHolder* self, u32 id) {
    switch (id >> 24) {
    case 1:
        return FindValue<UnkAtkFlaggedEntry<0x14>>(self, 1, self->table1, id);
    case 2:
        return FindValue<UnkAtkFlaggedEntry<0x18>>(self, 2, self->table2, id);
    case 3:
        return FindValue<UnkAtkFlaggedEntry<0xc>>(self, 3, self->table3, id);
    case 4:
        return FindValue<UnkAtkFlaggedEntry<4>>(self, 4, self->table4, id);
    case 5:
        return FindValue<UnkAtkFlaggedEntry<8>>(self, 5, self->table5, id);
    case 6:
        return FindValue<UnkAtkFlaggedEntry<4>>(self, 6, self->table6, id);
    default:
        return -1;
    }
}
