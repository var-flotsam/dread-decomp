// CWeightActivatedPlatformSmartObjectComponent unit (tools/tu_map.py, unit 1516): fn_7100a0c900 sends the owner's
// animation the id table's slot 0x1c80 with mode 0x82, sets the slot colour (+0x170) from +0x160, resets the
// linked object's colour (+0x174) when there is one, gives the owner key g_unk_710164b4c0 once (flag +0x5a8),
// restarts the owner's part at +0x2a0 and clears the owner's state flag (fn_7100232864).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCollisionComponent.h"
#include "game/CElectricReactionComponent.h"
#include "game/CWeightActivatedPlatformSmartObjectComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSlots.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU253.h"
#include "game/UnkTU341.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::math::CVector4D;

struct UnkCollisionContainer_b42;

struct UnkWapSlotsOwner_la0c900 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;
};

struct UnkWapSlotsComp_la0c900 {
    u8 pad_0x0[0x50];
    UnkWapSlotsOwner_la0c900* owner;
};

struct UnkWapOwner_la0c900 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    UnkWapSlotsComp_la0c900* slots;    // 0x228
    u8 pad_0x230[0x2a0 - 0x230];
    void* part;  // 0x2a0
};

struct UnkWapLink_la0c900 {
    u8 pad_0x0[0x10];
    UnkSmartObjectActor* object;
};

struct UnkWap_la0c900 {
    u8 pad_0x0[0x30];
    UnkWapOwner_la0c900* owner;
    u8 pad_0x38[0xb0 - 0x38];
    UnkWapLink_la0c900* link;  // 0xb0
    u8 pad_0xb8[0x160 - 0xb8];
    CVector4D colour;  // 0x160
    u32 slot;          // 0x170
    u32 linkedSlot;    // 0x174
    u8 pad_0x178[0x5a0 - 0x178];
    u64 kind;  // 0x5a0
    bool field_0x5a8;
};

void fn_7100a0c900(UnkWap_la0c900* self) {
    UnkAnimationComponent* animation = self->owner->animation;
    u64 hash = GameManagerIdTable().field_0x1c80.data->Key();
    u64 kind = self->kind;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0x82;
    CVector4D colour;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, kind, &mode, &g_action_blend_time_zero, &g_anim_time_ref_start, &mask);

    UnkWapSlotsOwner_la0c900* slotsOwner = self->owner->slots->owner;
    u32 slot = self->slot;
    fn_71001c2764(slotsOwner->slots, slot, 1, &self->colour, 1, true);

    if (UnkWapLink_la0c900* link = self->link) {
        if (UnkSmartObjectActor* object = link->object) {
            fn_71007cfd8c(object);
            UnkWapSlotsOwner_la0c900* owner = self->owner->slots->owner;
            colour.x = 1.0f;
            colour.y = 1.0f;
            colour.z = 1.0f;
            colour.w = 1.0f;
            fn_71001c287c(owner->slots, self->linkedSlot, 0, &colour, 1);
            colour.w = 0.0f;
            u32 linkedSlot = self->linkedSlot;
            fn_71001c2764(owner->slots, linkedSlot, 0, &colour, 1, true);
        }
    }

    if (!self->field_0x5a8) {
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b4c0, false);
        self->field_0x5a8 = true;
    }
    if (void* part = self->owner->part) {
        fn_7100861fc8(part, false);
        fn_7100861710(static_cast<UnkCollisionContainer_b42*>(part), true);
    }
    fn_7100232864(reinterpret_cast<UnkEntityState*>(self->owner), false);
}
