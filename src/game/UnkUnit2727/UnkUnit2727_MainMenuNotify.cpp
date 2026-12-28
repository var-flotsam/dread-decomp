// Unit 2727 (near gui/scripts/msemenu_mainmenu.lua's strings): unless the GUI object
// (g_unk_7101d47330) answers fn_7101196fd8, passes the value and a set flag to the game manager
// (g_unk_7101d47310) through fn_7100dec69c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "types.h"

void fn_7101190838(f32 value) {
    if (fn_7101196fd8(g_unk_7101d47330))
        return;
    fn_7100dec69c(g_unk_7101d47310, value, true);
}
