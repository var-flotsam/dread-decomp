// CPhotoModeCameraCtrl unit (tools/tu_map.py unit 1490): consumes the queued input events, toggling the photo mode HUD and latching
// button and axis state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/input/InputListener.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;
using base::input::InputEvent;

extern CStrId g_unk_717273f970 __attribute__((visibility("hidden")));

struct UnkPhotoInputFrame_l9cb530 {
    bool button_0x200;     // 0x0
    bool button_0x100;     // 0x1
    bool button_0x200000;  // 0x2
    bool button_0x100000;  // 0x3
    f32 axis_0x400000;     // 0x4
    f32 axis_0x800000;     // 0x8
    f32 axis_0x1000000;    // 0xc
    f32 axis_0x2000000;    // 0x10
    bool pressed;          // 0x14

    void Clear() {
        button_0x200 = false;
        button_0x100 = false;
        button_0x200000 = false;
        button_0x100000 = false;
        axis_0x400000 = 0.0f;
        axis_0x800000 = 0.0f;
        axis_0x1000000 = 0.0f;
        axis_0x2000000 = 0.0f;
        pressed = false;
    }
};

struct UnkPhotoModeCameraCtrl_l9cb530 {
    void** vtable;
    u8 pad_0x8[0x248 - 0x8];
    InputEvent events[120];  // 0x248
    u32 event_count;         // 0xba8
    u8 pad_0xbac[0x4];
    UnkPhotoInputFrame_l9cb530 frame;  // 0xbb0
    u8 pad_0xbc8[0x18];
    bool hud_hidden;  // 0xbe0

    InputEvent& Event(s32 index) { return events[index]; }
    void ToggleHud() { hud_hidden = !hud_hidden; }
};
static_assert(__builtin_offsetof(UnkPhotoModeCameraCtrl_l9cb530, frame) == 0xbb0, "layout");
static_assert(__builtin_offsetof(UnkPhotoModeCameraCtrl_l9cb530, hud_hidden) == 0xbe0, "layout");

void fn_71009cb530(UnkPhotoModeCameraCtrl_l9cb530* self) {
    self->frame.Clear();
    u32 count = self->event_count;
    for (u32 i = 0; i != count; i++) {
        InputEvent& event = self->Event(i);
        if (event.phase == 1) {
            if (event.button == 0x800 || event.button == 0x400) {
                self->ToggleHud();
                fn_7100e8f9a0(static_cast<char*>(g_unk_7101d47310->field_0x2228), self->hud_hidden,
                              &g_unk_717273f970);
                fn_7100219d4c(g_unk_7101d47300, self->hud_hidden, 2);
            }
            if (event.button == 1 || event.button == 2)
                self->frame.pressed = true;
        }
        if (event.phase == 2) {
            if (event.button == 0x200)
                self->frame.button_0x200 = true;
            else if (event.button == 0x100)
                self->frame.button_0x100 = true;
            if (event.button == 0x200000)
                self->frame.button_0x200000 = true;
            else if (event.button == 0x100000)
                self->frame.button_0x100000 = true;
        }
        if (event.button == 0x400000)
            self->frame.axis_0x400000 = event.value;
        else if (event.button == 0x800000)
            self->frame.axis_0x800000 = event.value;
        else if (event.button == 0x1000000)
            self->frame.axis_0x1000000 = event.value;
        else if (event.button == 0x2000000)
            self->frame.axis_0x2000000 = event.value;
    }
    self->event_count = 0;
}
