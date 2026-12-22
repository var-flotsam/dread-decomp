// CAutclastChargeAttack (tools/tu_map.py unit 555): its copy constructor (fn_71003b7704), the implicit one with
// the list of charge entries at +0x90 copied entry by entry. Names and layouts are placeholders.
#include <new>

#include "game/CAttack.h"
#include "game/UnkChargeEntry_ovb0016.h"
#include "types.h"

// A list of charge entries whose copy reserves and appends through the out-of-line helpers.
struct UnkChargeList_l3b7704 : UnkChargeEntries_ovb0016 {
    UnkChargeList_l3b7704(const UnkChargeList_l3b7704& other) : UnkChargeEntries_ovb0016(SettingsOf{}, other) {
        fn_71003b78f8(this, other.capacity);
        if (other.count != 0) {
            const UnkChargeEntry_ovb0016* end = other.data + other.count;
            for (const UnkChargeEntry_ovb0016* p = other.data; p != end; ++p)
                fn_71003b7a64(this, *p);
        }
    }
};

struct UnkHalves11_l3b7704 {
    u16 v[11];
};

struct UnkHalves3_l3b7704 {
    u16 v[3];
};

struct CAutclastChargeAttack : CAttack {
    ~CAutclastChargeAttack() override;
    u64 field_0x28;
    u32 field_0x30;
    UnkAttackListener_7101a2aef8 field_0x38;
    UnkHalves11_l3b7704 field_0x58;
    UnkAttackWords<4> field_0x70;
    UnkHalves3_l3b7704 field_0x80;
    UnkAttackWords<2> field_0x88;
    UnkChargeList_l3b7704 field_0x90;
};

// CLEANUP(steering): flatten: keeps the implicit copy constructor inline
__attribute__((flatten)) void fn_71003b7704(CAutclastChargeAttack* self, const CAutclastChargeAttack* other) {
    new (self) CAutclastChargeAttack(*other);
}
