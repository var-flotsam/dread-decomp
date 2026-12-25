// Unit 2524 (no reliable name): hands a callback each entity that has its flag at +0x1b4 set, first those of the
// table's current slot, then those of the array at +8, with a time made from the entity's factor and capped by the
// table's total time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <functional>

#include "base/global/CRntVector.h"
#include "game/UnkTU2523.h"
#include "types.h"

using base::global::CRntVector;

struct UnkSmallFunction_b205;

struct UnkEntity_ld8bbac {
    u8 pad_0x0[0x1b4];
    bool field_0x1b4;
    u8 pad_0x1b5[0x3a8 - 0x1b5];
    f32 field_0x3a8;
};
static_assert(__builtin_offsetof(UnkEntity_ld8bbac, field_0x3a8) == 0x3a8, "layout");

using UnkEntities_ld8bbac = CRntVector<UnkEntity_ld8bbac*>;
using UnkCallback_ld8bbac = std::function<void(UnkEntity_ld8bbac*, f32, bool)>;

// A count followed by the slots in place, each a growable array of pointers.
struct UnkSlotList_ld8bbac {
    u32 count;
    u8 storage[5 * sizeof(UnkEntities_ld8bbac)];  // UnkEntities_ld8bbac entries, 4-byte aligned

    UnkEntities_ld8bbac* Items() { return reinterpret_cast<UnkEntities_ld8bbac*>(storage); }

    // Frees the slots past the new count, or adds empty ones up to it.
    void Resize(u32 n) {
        if (n <= count) {
            for (u32 i = n; i < count; ++i)
                Items()[i].Free();
        } else {
            for (u32 i = count; i < n; ++i)
                new (&Items()[i]) UnkEntities_ld8bbac(0xf);
        }
        count = n;
    }

    // The slot at `index`, adding empty ones up to it first.
    UnkEntities_ld8bbac& At(u32 index) {
        if (index + 1 > count)
            Resize(index + 1);
        return Items()[index];
    }
};

struct UnkSlotTable_ld8bbac {
    u32 id;
    f32 total_time;
    UnkEntities_ld8bbac all;    // 0x8
    UnkSlotList_ld8bbac slots;  // 0x30
    u32 current;                // 0xfc
};
static_assert(__builtin_offsetof(UnkSlotTable_ld8bbac, current) == 0xfc, "layout");

// Hands an entity to the callback, its time capped by the table's, if `active` and its own flag are set.
static inline void Visit(const UnkSlotTable_ld8bbac* self, UnkEntity_ld8bbac* entity, bool active,
                         const UnkCallback_ld8bbac& callback, f32 scale) {
    if (!active || !entity->field_0x1b4)
        return;
    const f32 time = fn_7100d7ce40(reinterpret_cast<UnkFactorEntity*>(entity)) * scale + entity->field_0x3a8;
    callback(entity, std::min(time, self->total_time), false);
}

void fn_7100d8bbac(void* table, UnkSmallFunction_b205* f, f32 scale) {
    UnkSlotTable_ld8bbac* self = static_cast<UnkSlotTable_ld8bbac*>(table);
    const UnkCallback_ld8bbac& callback = *reinterpret_cast<const UnkCallback_ld8bbac*>(f);
    for (u32 i = 0; i != self->slots.count; ++i) {
        UnkEntities_ld8bbac& slot = self->slots.At(i);
        const bool is_current = i == self->current;
        for (UnkEntity_ld8bbac** it = slot.data; it != slot.data + slot.count; ++it) {
            Visit(self, *it, is_current, callback, scale);
        }
    }
    for (UnkEntity_ld8bbac** it = self->all.data; it != self->all.data + self->all.count; ++it) {
        Visit(self, *it, true, callback, scale);
    }
}
