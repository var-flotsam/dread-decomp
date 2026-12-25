// Functions in the CCharClassBreakableScenarioComponent unit (tools/tu_map.py; the
// CBreakableScenarioComponent side).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBreakableVignetteComponent.h"
#include "game/CCharClassBreakableScenarioComponent.h"
#include "game/UnkBreakablePart.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkTU365.h"
#include "types.h"

struct UnkBreakableScenario {
    u8 pad_0x0[0x48];
    UnkBreakablePart* parts;  // 0x48
    u32 part_count;           // 0x50
};

// For each part whose virtual slot 4 says no, resolves its target's +0x10 (fn_7100751520) and passes
// what that finds to fn_710076351c. Always true.
bool fn_71007519d8(UnkBreakableScenario* self) {
    UnkBreakablePart* it = self->parts;
    UnkBreakablePart* end = it + self->part_count;
    for (; it != end; ++it) {
        if (!it->vf_0x20()) {
            UnkBreakableTarget* target = *fn_71002a76a4(it);
            if (void* obj = fn_7100751520(target ? target->field_0x10 : nullptr))
                CBreakableVignetteComponent_DisableVignette(obj);
        }
    }
    return true;
}
