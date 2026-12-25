// Sets the shown flag of a widget-like object; when it changes, tells the listener about the
// enabled and the effective-visible state (two notifier calls, the second one a tail call).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "engine/scene/UnkToggle.h"
#include "game/UnkTU272.h"

void fn_71001f3224(UnkToggle* self, bool on) {
    if (on != self->flag_0xf9) {
        self->flag_0xf9 = on;
        if (self->listener_0x8) {
            fn_71001eef58(self->listener_0x8, self, self->flag_0xf8 && on);
            fn_71001eef74(self->listener_0x8, self, self->flag_0xf9 && self->flag_0xf6);
        }
    }
}
