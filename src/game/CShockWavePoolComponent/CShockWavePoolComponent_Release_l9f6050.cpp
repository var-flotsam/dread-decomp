// CShockWavePoolComponent unit: a release step that hands the owner's +0x30 back to the player actor's life
// component when it was taken, then removes the two render items.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkRenderManager.h"
#include "types.h"

u64 fn_7101139134(u32 index);

struct UnkShockWavePoolPlayer_l9f6050 {
    u8 pad_0x0[0x30];
    UnkActor* actor;
};

struct UnkShockWavePoolSlot_l9f6050 {
    u8 pad_0x0[0x10];
    UnkShockWavePoolPlayer_l9f6050** player;
};

struct UnkShockWavePoolRenderItem_l9f6050 {
    u8 pad_0x0[0x8];
    u8 item[0x8];
};

struct UnkShockWavePoolRelease_l9f6050 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x244 - 0x38];
    bool field_0x244;
    u8 pad_0x245[0x318 - 0x245];
    UnkShockWavePoolRenderItem_l9f6050* field_0x318;
    u32 field_0x320;
    bool taken;
    UnkShockWavePoolRenderItem_l9f6050* field_0x328;
};

inline UnkActor* PlayerActor() {
    auto* slot = reinterpret_cast<UnkShockWavePoolSlot_l9f6050*>(fn_7101139134(1));
    if (slot->player && *slot->player)
        return (*slot->player)->actor;
    return nullptr;
}

inline void RemoveRenderItem(UnkShockWavePoolRenderItem_l9f6050*& item) {
    if (item) {
        fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(item->item), 0);
        item = nullptr;
    }
}

void fn_71009f6050(UnkShockWavePoolRelease_l9f6050* self) {
    fn_71010c4230(reinterpret_cast<UnkHandleOwner_71010c4230*>(self));
    if (self->field_0x244) {
        UnkActor* actor = PlayerActor();
        if (self->taken && actor) {
            if (actor->field_0x1c0) {
                fn_710116a170(actor->field_0x1c0, self->owner->field_0x30);
                self->field_0x320 = 0;
            }
        }
        self->taken = false;
    }
    RemoveRenderItem(self->field_0x328);
    RemoveRenderItem(self->field_0x318);
}
