// Unit 2689 (the player movement): fn_71010da220 starts the held state (+0x18b0): registers the item at +0x18d8
// with the item list, locks the owner's input, plays the hold's timeline id, saves the movement state (+0x284)
// into +0x338 and adds the unit's key to g_unk_71726af0a8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>

#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CInputComponent.h"
#include "game/UnkPlayerMovementD_b0204.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2732.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

using base::global::CStrId;

struct UnkDoorKeyOwner_dae8a4;
extern CStrId g_unk_7172a03e20 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a03e38 __attribute__((visibility("hidden")));

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71010da220(UnkPlayerMovementD_b0204* self, f32 a, f32 b, f32 c) {
    if (self->hold.held)
        return;
    self->hold.field_0x20 = false;
    self->hold.held = true;
    self->hold.field_0x4 = 0.0f;
    self->hold.field_0x8 = 0.0f;
    self->hold.field_0xc = a;
    self->hold.field_0x10 = b;
    self->hold.field_0x14 = 0.0f;
    self->hold.field_0x18 = c;
    self->hold.field_0x1c = FLT_MAX;
    if (!g_unk_7172729910) {
        void* list = AllocateObject(0x2208, 0x3f);
        fn_710119aee8(list);
        g_unk_7172729910 = list;
    }
    fn_710119ba7c(static_cast<UnkItemList*>(g_unk_7172729910),
                  reinterpret_cast<UnkListedItem_710119ba7c*>(self->item));
    if (UnkInputComponent* input = self->owner->input)
        fn_7100872460(input, true, false, &g_unk_7172a03e20);
    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        base::reflection::UnkReflTypeIdArg mask;
        u64 key = self->ids->hold.data->Key();
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &key, &mask.id, false, -1.0f);
    }
    self->saved = self->current;
    fn_7100dae8a4(reinterpret_cast<UnkDoorKeyOwner_dae8a4*>(g_unk_71726af0a8), true, &g_unk_7172a03e38);
}
