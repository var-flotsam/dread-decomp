// Unit 2545 (tools/tu_map.py): adds the elapsed time to the flow's timer and, unless the game manager's
// effect player vetoes it, moves the flow's state machine to state 1 and switches the game to "MAINMENU".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/UnkGameManager.h"
#include "game/UnkStateMachine_7100dd6990.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2656.h"
#include "types.h"

struct UnkFlow_ldd8aec : UnkStateMachine_7100dd6990 {
    u32 field_0xac;
    f32 time;
};
static_assert(__builtin_offsetof(UnkFlow_ldd8aec, time) == 0xb0, "layout");

void fn_7100dd8aec(UnkFlow_ldd8aec* self, f32 dt) {
    self->time += dt;
    if (fn_7101053a98(g_unk_7101d47310->field_0x1040))
        return;
    self->RequestState(1);
    fn_7100deac9c(g_unk_7101d47310, base::global::CRntString("MAINMENU"));
}
