// In the CDroppablePowerBombComponent unit: the same top-up as fn_71007bc738
// (CDroppableMissileComponent_2.cpp): the amount of the item at +0xb8 plus 5, capped by the item at
// +0xa8 and never below zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"

struct UnkInventory;

struct UnkDroppablePowerBombOwner {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;
};

struct UnkDroppablePowerBombComponent {
    u8 pad_0x0[0xa8];
    CGameBBPropID max_item;
    u8 pad_0xa8_end[0xb8 - 0xa8 - sizeof(CGameBBPropID)];
    CGameBBPropID item;
};

void fn_71007bd808(UnkDroppablePowerBombComponent* self, UnkDroppablePowerBombOwner* owner) {
    if (!owner)
        return;
    UnkInventory* inventory = owner->inventory;
    if (!inventory)
        return;
    f32 amount = fn_7101142928(inventory, self->item) + 5.0f;
    f32 max = fn_7101142928(inventory, self->max_item);
    f32 value = 0.0f;
    if (!(amount <= 0.0f))
        value = amount >= max ? max : amount;
    fn_7101142a28(inventory, self->item, value, true, true, true, 0.0f);
}
