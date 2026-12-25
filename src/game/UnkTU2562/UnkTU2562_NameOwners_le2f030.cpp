// Dropped-item manager's unit (2562): hands the owner to every active slot with its flag (bit 1) set, under
// the name "DC_RootMotion".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkPickable_ovb0083;
void fn_7100f05a5c(UnkPickable_ovb0083* self, UnkWeakTarget* owner, const CStrId& name);
void* fn_7100856b98(void* owner);

struct UnkSlot_le2f030 {
    u8 pad_0x0[0x75];
    bool active;  // 0x75
    u8 pad_0x76[0xa9 - 0x76];
    u8 flags;  // 0xa9
    u8 pad_0xaa[0xf0 - 0xaa];

    bool HasFlag(u32 bit) const { return (flags >> bit) & 1; }
};
static_assert(sizeof(UnkSlot_le2f030) == 0xf0, "size");

struct UnkSlotManager_le2f030 {
    u8 pad_0x0[8];
    UnkSlot_le2f030 slots[128];  // 0x8
};

void fn_7100e2f030(void* manager, void* actor) {
    if (!actor || !fn_7100856b98(actor))
        return;
    CStrId name("DC_RootMotion", true);
    UnkSlotManager_le2f030* self = static_cast<UnkSlotManager_le2f030*>(manager);
    UnkSlot_le2f030* next = self->slots;
    while (next != self->slots + 128) {
        UnkSlot_le2f030& slot = *next++;
        UnkPickable_ovb0083* pickable = reinterpret_cast<UnkPickable_ovb0083*>(&slot);
        if (!slot.active || !slot.HasFlag(1))
            continue;
        fn_7100f05a5c(pickable, static_cast<UnkWeakTarget*>(actor), name);
    }
}
