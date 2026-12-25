// CWeightActivatedPlatformSmartObjectComponent unit (tools/tu_map.py): when the platform is one a nearby EMMY disables
// (+0x558), runs fn_7100a0a2dc when an EMMY comes near and the object at +0x190 is not in state 6, or
// fn_7100a09cd4 when it is gone and there is no object or it is in state 6.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CWeightActivatedPlatformSmartObjectComponent.h"
#include "types.h"

struct UnkWeightPlatformState_b49a4 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkWeightPlatform_b49a4 {
    u8 pad_0x0[0x190];
    UnkWeightPlatformState_b49a4* field_0x190;
    u8 pad_0x198[0x558 - 0x198];
    bool bDisableWhenEmmyNearby;
};

void CWeightActivatedPlatformSmartObjectComponent_RequestState6AndClearFinished(UnkWeightPlatform_b49a4* self);

bool CWeightActivatedPlatformSmartObjectComponent_SetDisabledByEmmyNearby(UnkWeightPlatform_b49a4* self,
                                                                       bool emmy_nearby) {
    if (self->bDisableWhenEmmyNearby) {
        UnkWeightPlatformState_b49a4* s = self->field_0x190;
        if (emmy_nearby) {
            if (s != nullptr && s->state != 6)
                CWeightActivatedPlatformSmartObjectComponent_RequestState6AndClearFinished(self);
        } else {
            if (s == nullptr || s->state == 6)
                CWeightActivatedPlatformSmartObjectComponent_RequestState5AndClearFinished(self);
        }
    }
    return false;
}
