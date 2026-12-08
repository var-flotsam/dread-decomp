// In the CDoorEmmyFXComponent unit: switches the door's effect on or off. Hands the actor one of two timeline
// ids picked by the game manager's cooldown flag, adds or removes a unit-local id in the key list, passes the
// state on to fn_71007b5c48 and returns 0. Names and layouts are placeholders.
#include "game/CDoorEmmyFXComponent.h"
#include "game/UnkCooldownManager_ldf2b68.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

extern base::global::CStrId g_unk_717271a590 __attribute__((visibility("hidden")));

struct UnkDoorEmmyFX {
    u8 pad_0x0[0x30];
    UnkActor* actor;
    u8 pad_0x38[0x38];
    UnkGuiKeyList field_0x70;
};

u32 fn_71007b70d8(UnkDoorEmmyFX* self, bool on) {
    u64 cooldownId = 0x9eae371e1be1ed9dull;
    u64 normalId = 0x8f9678a4d47dbbbbull;
    bool cooldown = reinterpret_cast<UnkCooldownManager_ldf2b68*>(g_unk_7101d47310)->cooldown;
    fn_7100d7c828(self->actor, cooldown ? &cooldownId : &normalId, false);
    if (on)
        fn_710002fd10(&self->field_0x70, &g_unk_717271a590);
    else
        fn_710002ffb4(&self->field_0x70, &g_unk_717271a590);
    fn_71007b5c48(self, on);
    return 0;
}
