// Unit 218: setting one vector of a slot in the slot table (game/UnkSlots.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "game/UnkSlotRecord252.h"
#include "game/UnkSlots.h"
#include "types.h"

using base::math::CVector4D;
using base::math::UnkVector4D;

// The table's own copy of a slot's values: ten vectors per id.
struct UnkSlotRow_ovo0302 {
    CVector4D values[10];
};

static inline UnkSlotRecord252* RecordOf(void* table, u32 id) {
    return reinterpret_cast<UnkSlotRecord252**>(*reinterpret_cast<u8**>(static_cast<u8*>(table) + 0x48))[id];
}

bool fn_71001996e0(UnkSlotTable* table, u32 id, u32 kind, UnkVector4D value, u32 mode) {
    u8* base = reinterpret_cast<u8*>(table);
    UnkSlotRecord252* record = RecordOf(table, id);
    switch (mode) {
    case 0: {
        CVector4D* stored = reinterpret_cast<CVector4D*>(reinterpret_cast<u8*>(&reinterpret_cast<UnkSlotRow_ovo0302*>(base)[id].values[kind]) + 0x15b0);
        Assign(*stored, value);
        Assign(record->field_0x240[kind], *stored);
        if (UnkColorTarget252* target = record->field_0x2e0[kind])
            *target->color = *stored;
        return true;
    }
    case 1: {
        CVector4D* stored = reinterpret_cast<CVector4D*>(reinterpret_cast<u8*>(&reinterpret_cast<UnkSlotRow_ovo0302*>(base)[id].values[kind]) + 0x1b0);
        Assign(*stored, value);
        Assign(record->field_0x14c[kind], *stored);
        if (UnkColorTarget252* target = record->field_0x1f0[kind])
            *target->color = *stored;
        return true;
    }
    }
    return false;
}
