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
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSlots.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU253.h"
#include "game/UnkTU341.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkWeightActivatedPlatform_7100a0b86c.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector4D;

struct UnkCollisionContainer_b42;
struct UnkWap_la0c900;

struct UnkWapSlotsOwner_la0c900 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;
};

struct UnkWapSlotsComp_la0c900 {
    u8 pad_0x0[0x50];
    UnkWapSlotsOwner_la0c900* owner;
};

static inline UnkWapSlotsOwner_la0c900* SlotsOwner(UnkActor* actor) {
    return static_cast<UnkWapSlotsComp_la0c900*>(actor->field_0x228)->owner;
}

void fn_7100a0c900(UnkWap_la0c900* self_) {
    auto* self = reinterpret_cast<UnkWeightActivatedPlatform_7100a0b86c*>(self_);
    auto* animation = static_cast<UnkAnimationComponent*>(self->field_0x30->field_0x220);
    u64 hash = GameManagerIdTable().field_0x1c80.data->Key();
    u64 kind = self->field_0x5a0;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0x82;
    CVector4D colour;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, kind, &mode, &g_action_blend_time_zero, &g_anim_time_ref_start, &mask);

    UnkWapSlotsOwner_la0c900* slotsOwner = SlotsOwner(self->field_0x30);
    u32 slot = self->field_0x170;
    fn_71001c2764(slotsOwner->slots, slot, 1, &self->field_0x160, 1, true);

    if (WeakHandle* usable = self->usable) {
        if (auto* object = reinterpret_cast<UnkSmartObjectActor*>(usable->target)) {
            fn_71007cfd8c(object);
            UnkWapSlotsOwner_la0c900* owner = SlotsOwner(self->field_0x30);
            colour.x = 1.0f;
            colour.y = 1.0f;
            colour.z = 1.0f;
            colour.w = 1.0f;
            fn_71001c287c(owner->slots, self->field_0x174, 0, &colour, 1);
            colour.w = 0.0f;
            u32 linkedSlot = self->field_0x174;
            fn_71001c2764(owner->slots, linkedSlot, 0, &colour, 1, true);
        }
    }

    if (!self->field_0x5a8) {
        fn_7100d7c828(self->field_0x30, &g_unk_710164b4c0, false);
        self->field_0x5a8 = true;
    }
    if (void* part = self->field_0x30->field_0x2a0) {
        fn_7100861fc8(part, false);
        fn_7100861710(static_cast<UnkCollisionContainer_b42*>(part), true);
    }
    fn_7100232864(reinterpret_cast<UnkEntityState*>(self->field_0x30), false);
}
