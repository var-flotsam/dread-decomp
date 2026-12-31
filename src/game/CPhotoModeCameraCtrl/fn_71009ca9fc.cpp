// CPhotoModeCameraCtrl's unit (tools/tu_map.py unit 1490): fn_71009ca9fc constructs the input listener the
// camera controllers own: its name key, the buttons it is told about and an empty queue of 120 input events.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNamedRegistry.h"
#include "base/input/InputListener.h"
#include "game/CPhotoModeCameraCtrl.h"
#include "types.h"

using base::input::InputEvent;
using base::input::InputListener;

void fn_71009ca9fc(InputListener* self, const char* name, u32 buttons) {
    CRntString_ConstructFromCString(reinterpret_cast<base::UnkNamedEntry*>(&self->name), name);
    self->buttons = buttons;
    self->heard_while_paused = false;
    for (InputEvent& event : self->events)
        event = {0, 0, 0.0f, 0.0f, 0xfe};
    self->event_count = 0;
    self->frames_to_wait = 1;
}
