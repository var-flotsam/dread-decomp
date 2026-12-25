// CTeleporterUsableComponent's unit (tools/tu_map.py unit 1600): stops the effect of every mode in the
// mode-to-effect table (the effects fn_7100a8e4c0 starts).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkFxId_b0233.h"
#include "game/UnkTU1600.h"
#include "game/UnkTeleporterFxEntry_b0233.h"
#include "game/UnkTeleporterFx_b0233.h"
#include "game/UnkTeleporterSelf_b0233.h"
#include "types.h"

using base::global::StringPoolEntry;


void fn_7100a8e614(UnkTeleporterSelf_b0233* self) {
#pragma clang loop unroll(full)
    for (UnkTeleporterFxEntry_b0233& entry : g_unk_7172751a60) {
        UnkFxId_b0233 name = entry.id;
        void* component = self->actor->field_0x228;
        u64 hash = name.data->Key();
        fn_71011738f8(static_cast<UnkEnergyWaveFxComp_b49*>(component), &hash, 0);
    }
}
