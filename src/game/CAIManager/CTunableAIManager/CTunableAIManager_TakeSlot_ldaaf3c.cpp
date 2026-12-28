// CTunableAIManager's unit: takes the first free slot of the kind named by its hash (from one of two sets, by
// the flag), marks it as used, switches its object on and returns it; null if no slot is free.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/UnkSwitchObject.h"
#include "types.h"

struct UnkModelSlot_ldaaf3c {
    UnkSwitchObject* object;
    bool free;
};

struct UnkModelSlots_ldaaf3c : base::FixedVector<UnkModelSlot_ldaaf3c, 64> {
    UnkModelSlot_ldaaf3c* begin() { return items(); }
    UnkModelSlot_ldaaf3c* end() { return items() + count; }

    UnkSwitchObject* Take() {
        for (UnkModelSlot_ldaaf3c& slot : *this) {
            if (slot.free) {
                slot.free = false;
                fn_7100145e94(slot.object, true);
                return slot.object;
            }
        }
        return nullptr;
    }
};
static_assert(sizeof(UnkModelSlots_ldaaf3c) == 0x404, "layout");

struct UnkAIManagerSlots_ldaaf3c {
    u8 pad_0x0[0xbf8];
    UnkModelSlots_ldaaf3c slots_a[3];  // 0xbf8
    UnkModelSlots_ldaaf3c slots_b[3];  // 0x1804
};
static_assert(__builtin_offsetof(UnkAIManagerSlots_ldaaf3c, slots_b) == 0x1804, "layout");

UnkSwitchObject* fn_7100daaf3c(UnkManager_71726af468* manager, const u64* key, bool flag) {
    auto* self = reinterpret_cast<UnkAIManagerSlots_ldaaf3c*>(manager);
    u64 kind;
    switch (*key) {
    case 0x30f533832421eb88ull:
        kind = 0;
        break;
    case 0x775f496a8fc614bcull:
        kind = 1;
        break;
    case 0xc47105d48c614bd3ull:
        kind = 2;
        break;
    default:
        return nullptr;
    }
    return (flag ? self->slots_b : self->slots_a)[kind].Take();
}
