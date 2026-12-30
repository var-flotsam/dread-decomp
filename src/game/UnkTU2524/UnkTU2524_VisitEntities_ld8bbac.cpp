// Unit 2524 (no reliable name): hands a callback each entity that has its flag at +0x1b4 set, first those of the
// table's current slot, then those of the array at +8, with a time made from the entity's factor and capped by the
// table's total time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// The original has several copies of libc++'s std::__throw_bad_function_call; this unit calls the one at
// 0x7100d8c4d0, so it is declared under that address before <functional> defines it.
// Only the matching compiler needs the label: elsewhere one copy serves every unit.
#if defined(__clang__) && __clang_major__ <= 9
namespace std {
inline namespace __1 {
[[noreturn]] void __throw_bad_function_call() asm("fn_7100d8c4d0");
}  // namespace __1
}  // namespace std
#endif

#include <algorithm>
#include <functional>

#include "base/FixedVector.h"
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

struct UnkEntities_ld8bbac : CRntVector<UnkEntity_ld8bbac*> {
    UnkEntities_ld8bbac() : CRntVector(0xf) {}
};
using UnkCallback_ld8bbac = std::function<void(UnkEntity_ld8bbac*, f32, bool)>;

struct UnkSlotTable_ld8bbac {
    u32 id;
    f32 total_time;
    UnkEntities_ld8bbac all;    // 0x8
    base::FixedVector<UnkEntities_ld8bbac, 5> slots;  // 0x30
    u32 current;                // 0xfc
};
static_assert(__builtin_offsetof(UnkSlotTable_ld8bbac, current) == 0xfc, "layout");

// Hands an entity to the callback, its time capped by the table's, if its own flag is set.
static inline void Visit(const UnkSlotTable_ld8bbac* self, UnkEntity_ld8bbac* entity,
                         const UnkCallback_ld8bbac& callback, f32 scale) {
    if (entity->field_0x1b4) {
        const f32 time = fn_7100d7ce40(reinterpret_cast<UnkFactorEntity*>(entity)) * scale + entity->field_0x3a8;
        callback(entity, std::min(time, self->total_time), false);
    }
}

void fn_7100d8bbac(void* table, UnkSmallFunction_b205* f, f32 scale) {
    UnkSlotTable_ld8bbac* self = static_cast<UnkSlotTable_ld8bbac*>(table);
    const UnkCallback_ld8bbac& callback = *reinterpret_cast<const UnkCallback_ld8bbac*>(f);
    u32 i = 0;
    while (i != self->slots.count) {
        UnkEntities_ld8bbac& slot = self->slots.At(i);
        const bool is_current = i == self->current;
        for (UnkEntity_ld8bbac** it = slot.begin(); it != slot.end(); ++it) {
            if (is_current)
                Visit(self, *it, callback, scale);
        }
        ++i;
    }
    for (UnkEntity_ld8bbac** it = self->all.begin(); it != self->all.end(); ++it)
        Visit(self, *it, callback, scale);
}
