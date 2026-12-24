// CAutclastChargeAttack (tools/tu_map.py unit 555): its copy constructor, the implicit one with the list of
// charge entries at +0x90 copied entry by entry; the descriptor's copy and move constructors branch to it.
// Names and layouts are placeholders.
#include "game/CAttack.h"
#include "game/UnkChargeEntry_ovb0016.h"
#include "types.h"

// A list of charge entries whose copy reserves and appends through the out-of-line helpers.
struct UnkChargeList_l3b7704 : UnkChargeEntries_ovb0016 {
    UnkChargeList_l3b7704(const UnkChargeList_l3b7704& other) : UnkChargeEntries_ovb0016(SettingsOf{}, other) {
        fn_71003b78f8(this, other.capacity);
        for (const UnkChargeEntry_ovb0016& entry : other)
            fn_71003b7a64(this, entry);
    }
};

struct UnkHalves11_l3b7704 {
    u16 v[11];
};

struct UnkHalves3_l3b7704 {
    u16 v[3];
};

struct CAutclastChargeAttack : CAttack {  // vtable g_unk_7101a2ae00
    CAutclastChargeAttack(const CAutclastChargeAttack& other) asm("fn_71003b7704");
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

// Clang 9, the matching compiler, ignores the asm label on the constructor and emits its mangled symbol, so
// this alias gives the definition the address's name; a newer Clang (the port's) names it by its label.
#if defined(__clang__) && __clang_major__ <= 9
void fn_71003b7704(CAutclastChargeAttack*, const CAutclastChargeAttack*)
    __attribute__((alias("_ZN21CAutclastChargeAttackC1ERKS_")));
#endif

CAutclastChargeAttack::CAutclastChargeAttack(const CAutclastChargeAttack& other) = default;
