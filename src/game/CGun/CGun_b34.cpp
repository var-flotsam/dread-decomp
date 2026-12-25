// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/CGun.h"
#include "types.h"

// Slot 0x128: the component lets the gun go. The gun's timelines are stopped (slot 0x1d0).
void fn_7100835908(CGun* self) {
    bool* possessed = &self->possessed;
    *possessed = false;
    reinterpret_cast<void (*)(CGun*)>((*reinterpret_cast<void***>(self))[0x1d0 / 8])(self);
    self->hold_fire = false;
    self->hold_fire_requested = false;
}
