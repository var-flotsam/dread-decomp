// UnkTU2772 (nn::atk): returns the block an index names in the holder's second reference table, if the index
// is in range and the reference's type is 0x4900, else null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkHolder.h"
#include "game/UnkAtkRef.h"
#include "game/UnkAtkRefTable.h"
#include "types.h"

inline const void* GetReferredItem(const UnkAtkRefTable* table, u32 index, u16 type) {
    if (index >= table->count)
        return nullptr;
    const UnkAtkRef* ref = table->refs + index;
    if (ref->type != type)
        return nullptr;
    return reinterpret_cast<const u8*>(table) + ref->offset;
}

const void* fn_7101230724(const UnkAtkHolder* self, u32 index) {
    const UnkAtkRefTable* table = reinterpret_cast<const UnkAtkRefTable*>(reinterpret_cast<const u8*>(self) + self->table2);
    return GetReferredItem(table, index, 0x4900);
}
