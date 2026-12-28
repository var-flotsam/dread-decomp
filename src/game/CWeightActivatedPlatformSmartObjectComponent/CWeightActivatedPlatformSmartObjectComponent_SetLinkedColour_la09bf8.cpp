// CWeightActivatedPlatformSmartObjectComponent unit: fn_7100a09bf8 sets the linked object's colour slot (+0x174) to
// white, with an alpha that follows the given value, when the object's user is busy or the value is not near zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/CElectricReactionComponent.h"
#include "game/UnkSlots.h"
#include "game/UnkTU253.h"
#include "types.h"

using base::math::CVector4D;

struct UnkWapSlotsOwner_la09bf8 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;
};

struct UnkWapSlotsComp_la09bf8 {
    u8 pad_0x0[0x50];
    UnkWapSlotsOwner_la09bf8* owner;
};

struct UnkWapOwner_la09bf8 {
    u8 pad_0x0[0x228];
    UnkWapSlotsComp_la09bf8* slots;
};

struct UnkWapUser_la09bf8 {
    u8 pad_0x0[0xf8];
    bool busy;
};

struct UnkWapLink_la09bf8 {
    u8 pad_0x0[0x10];
    UnkSmartObjectActor* object;
};

struct UnkWap_la09bf8 {
    u8 pad_0x0[0x30];
    UnkWapOwner_la09bf8* owner;
    u8 pad_0x38[0xb0 - 0x38];
    UnkWapLink_la09bf8* link;
    u8 pad_0xb8[0x174 - 0xb8];
    u32 linkedSlot;
};

static inline bool IsNear(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

struct UnkPlatformUpdate_A5_b76;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100a09bf8(UnkPlatformUpdate_A5_b76* platform, bool force, f32 value) {
    UnkWap_la09bf8* self = reinterpret_cast<UnkWap_la09bf8*>(platform);
    UnkWapLink_la09bf8* link = self->link;
    if (!link)
        return;
    UnkSmartObjectActor* object = link->object;
    if (!object)
        return;
    bool busy = reinterpret_cast<UnkWapUser_la09bf8*>(fn_71007cfd8c(object))->busy;
    if (!busy && !force && !IsNear(value, 0.0f))
        return;

    UnkWapSlotsOwner_la09bf8* owner = self->owner->slots->owner;
    CVector4D colour;
    colour.x = 1.0f;
    colour.y = 1.0f;
    colour.z = 1.0f;
    colour.w = 1.0f;
    fn_71001c287c(owner->slots, self->linkedSlot, 0, &colour, 1);
    colour.w = value <= 0.0f ? 0.0f : value;
    u32 linkedSlot = self->linkedSlot;
    fn_71001c2764(owner->slots, linkedSlot, 0, &colour, 1, true);
}
