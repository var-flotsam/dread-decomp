// Unit 2557 (tools/tu_map.py; no reflected class).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "types.h"

struct UnkUnit2557Obj;

void fn_7100e10150(UnkUnit2557Obj* self);
void fn_7100e10aac(UnkUnit2557Obj* self);

// Switches the object on or off when the render manager's state differs from `on`.
void fn_7100e100f8(UnkUnit2557Obj* self, bool on) {
    if (fn_7100219970(g_unk_7101d47300) == on)
        return;
    if (on)
        fn_7100e10150(self);
    else
        fn_7100e10aac(self);
}
