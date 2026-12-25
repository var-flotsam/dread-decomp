// UnkTU2772 (nn::atk): resolves a packed id (kind in the top byte, index in the low 24 bits) through
// the reference table for that kind and returns the first word of the entry, or -1. A kind 2 entry
// starts with the id of a kind 1 entry, whose word is returned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkHolder.h"
#include "game/UnkAtkRef.h"
#include "game/UnkAtkRefTable.h"
#include "types.h"

// An entry of any kind, by its first word.
struct UnkAtkFirstWord {
    u32 value;
};

static inline const UnkAtkFirstWord* FindEntry(const UnkAtkHolder* self, u32 kind, const s32& tableOffset, u32 id) {
    if ((id >> 24) != kind)
        return nullptr;
    u32 index = id & 0xffffff;
    const UnkAtkRefTable* table =
        reinterpret_cast<const UnkAtkRefTable*>(reinterpret_cast<const u8*>(self) + tableOffset);
    if (index >= table->count)
        return nullptr;
    return reinterpret_cast<const UnkAtkFirstWord*>(reinterpret_cast<const u8*>(table) + table->refs[index].offset);
}

s32 fn_710120fe24(const UnkAtkHolder* self, u32 id) {
    switch (id >> 24) {
    case 1: {
        const UnkAtkFirstWord* entry = FindEntry(self, 1, self->table1, id);
        if (entry == nullptr)
            return -1;
        return entry->value;
    }
    case 2: {
        const UnkAtkFirstWord* group = FindEntry(self, 2, self->table2, id);
        if (group == nullptr)
            return -1;
        const UnkAtkFirstWord* entry = FindEntry(self, 1, self->table1, group->value);
        if (entry == nullptr)
            return -1;
        return entry->value;
    }
    case 3: {
        const UnkAtkFirstWord* entry = FindEntry(self, 3, self->table3, id);
        if (entry == nullptr)
            return -1;
        return entry->value;
    }
    case 5: {
        const UnkAtkFirstWord* entry = FindEntry(self, 5, self->table5, id);
        if (entry == nullptr)
            return -1;
        return entry->value;
    }
    case 6: {
        const UnkAtkFirstWord* entry = FindEntry(self, 6, self->table6, id);
        if (entry == nullptr)
            return -1;
        return entry->value;
    }
    default:
        return -1;
    }
}
