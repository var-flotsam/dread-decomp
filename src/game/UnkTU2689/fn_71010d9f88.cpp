// Unit 2689 (the player movement): fn_71010d9f88 starts the hold state (+0x18a4): clears its timers, plays two
// timeline ids on the owner, locks the owner's input, saves the current movement state (+0x284) into +0x338
// and adds the unit's key to g_unk_71726af0a8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CInputComponent.h"
#include "game/UnkPlayerMovementD_b0204.h"
#include "game/UnkTU2689.h"
#include "game/UnkTimelineCalls.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "types.h"

using base::global::CStrId;

struct UnkDoorKeyOwner_dae8a4;

void fn_71010d9f88(UnkPlayerMovementD_b0204* self) {
    if (self->field_0x18a4)
        return;
    self->field_0x18a4 = true;
    self->field_0x18a8 = 0.0f;
    self->field_0x18ac = 0.0f;
    // At function scope: neither shares its stack slot, as in the original.
    base::reflection::UnkReflTypeIdArg mask;
    base::reflection::UnkReflTypeIdArg mask2;
    auto playTimeline = [](UnkTimelineComponent* timeline, const u64* id, base::reflection::UnkReflTypeIdArg& value) {
        value.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, id, &value.id, false, -1.0f);
    };
    if (self->owner->timeline) {
        playTimeline(self->owner->timeline, &g_unk_710164cef8, mask);
        playTimeline(self->owner->timeline, &g_unk_710164cf00, mask2);
    }
    if (UnkInputComponent* input = self->owner->input)
        fn_7100872460(input, true, false, &g_unk_7172a03e18);
    self->saved = self->current;
    fn_7100dae8a4(reinterpret_cast<UnkDoorKeyOwner_dae8a4*>(g_unk_71726af0a8), true, &g_unk_7172a03e40);
}
