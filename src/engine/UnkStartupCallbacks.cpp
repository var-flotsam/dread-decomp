// From unit 2 of tools/tu_map.py (0x7100001570-0x710000185c; the string hash fn_7100001570 is in
// src/base/global/): the two callbacks of the start-up settings record that src/engine/HostArguments.cpp
// builds, taken there PC-relatively.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRenderManager.h"
#include "game/UnkSubAreaDropTargetView.h"
#include "game/UnkTU0.h"
#include "game/UnkTU315.h"
#include "types.h"

// The manager at g_unk_7101d47318 as far as it is called here (src/game/CSubAreaManager.cpp calls
// the same slot).
struct UnkDropTarget;

void fn_71010c2080();  // tail-calls fn_7100132920, which sets a flag

__attribute__((visibility("hidden"))) void fn_7100001714() {
    fn_71010c2080();
}

__attribute__((visibility("hidden"))) void fn_7100001718() {
    fn_71002191a4(g_unk_7101d47300, 4);
    reinterpret_cast<UnkSubAreaDropTargetView*>(g_unk_7101d47318)->vf_0x38(0, 0);
}
