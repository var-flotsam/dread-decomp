// Unit 2702 (CAIComponent): whether any slot of the component's slot set has both of its ids set, while the
// two flags allow it. Names and layouts are placeholders.
#include "types.h"

struct UnkRobotSoldierAI_b49;

struct UnkSlotSet_l10a0a4 {
    void** vtable;
    u32 vf_0x28() { return reinterpret_cast<u32 (*)(UnkSlotSet_l10a0a4*)>(vtable[0x28 / 8])(this); }
};

struct UnkSlot_l10a0a4 {
    u8 pad_0x0[0x1c];
    s16 first_id;  // 0x1c
    u8 pad_0x1e[0x1a];
    s16 second_id;  // 0x38
    u8 pad_0x3a[0xe6];
};
static_assert(sizeof(UnkSlot_l10a0a4) == 0x120, "UnkSlot_l10a0a4 layout");

// A block of two flags: the slots count only while both are set.
struct UnkSlotGate_l10a0a4 {
    bool enabled;  // 0x0
    u8 pad_0x1[0xf];
    bool active;  // 0x10
    u8 pad_0x11[7];

    bool Open() const { return enabled & active; }
};
static_assert(sizeof(UnkSlotGate_l10a0a4) == 0x18, "UnkSlotGate_l10a0a4 layout");

struct UnkSlotSelf_l10a0a4 {
    u8 pad_0x0[0x19c0];
    UnkSlotGate_l10a0a4 gate;  // 0x19c0
    UnkSlotSet_l10a0a4 set;  // 0x19d8
    u8 pad_0x19e0[2];
    UnkSlot_l10a0a4 slots[1];  // 0x19e2
};

bool fn_710110a0a4(UnkRobotSoldierAI_b49* ai) {
    UnkSlotSelf_l10a0a4* self = reinterpret_cast<UnkSlotSelf_l10a0a4*>(ai);
    if (!self->gate.Open())
        return false;
    for (u64 i = 0; i < self->set.vf_0x28(); ++i) {
        const UnkSlot_l10a0a4& slot = self->slots[i];
        if (slot.first_id != -1 && slot.second_id != -1)
            return true;
    }
    return false;
}
