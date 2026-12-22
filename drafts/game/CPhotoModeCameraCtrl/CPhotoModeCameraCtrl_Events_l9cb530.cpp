// CPhotoModeCameraCtrl unit: consumes the queued input events, toggling the photo mode HUD and latching
// button and axis state. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_717273f970 __attribute__((visibility("hidden")));

struct UnkPhotoInputEvent_l9cb530 {
    u32 key;    // 0x0
    u32 type;   // 0x4
    u32 field_0x8;
    u32 value;  // 0xc
    u32 field_0x10;
};

struct UnkPhotoInputFrame_l9cb530 {
    bool button_0x200;     // 0x0
    bool button_0x100;     // 0x1
    bool button_0x200000;  // 0x2
    bool button_0x100000;  // 0x3
    u32 axis_0x400000;     // 0x4
    u32 axis_0x800000;     // 0x8
    u32 axis_0x1000000;    // 0xc
    u32 axis_0x2000000;    // 0x10
    bool pressed;          // 0x14
};

struct UnkPhotoModeCameraCtrl_l9cb530 {
    u8 pad_0x0[0x248];
    UnkPhotoInputEvent_l9cb530 events[120];  // 0x248
    u32 event_count;                         // 0xba8
    u8 pad_0xbac[0x4];
    UnkPhotoInputFrame_l9cb530 frame;  // 0xbb0
    u8 pad_0xbc8[0x18];
    bool hud_hidden;  // 0xbe0

    UnkPhotoInputEvent_l9cb530& Event(s32 index) { return events[index]; }
};
static_assert(__builtin_offsetof(UnkPhotoModeCameraCtrl_l9cb530, frame) == 0xbb0, "layout");
static_assert(__builtin_offsetof(UnkPhotoModeCameraCtrl_l9cb530, hud_hidden) == 0xbe0, "layout");

// CLEANUP(steering): barrier: keeps the four axis stores apart in their switch cases
void fn_71009cb530(UnkPhotoModeCameraCtrl_l9cb530* self) {
    self->frame.pressed = false;
    self->frame.axis_0x2000000 = 0;
    self->frame.axis_0x1000000 = 0;
    self->frame.axis_0x800000 = 0;
    u32 count = self->event_count;
    self->frame.axis_0x400000 = 0;
    self->frame.button_0x100000 = false;
    self->frame.button_0x200000 = false;
    self->frame.button_0x100 = false;
    self->frame.button_0x200 = false;

    for (u32 i = 0; i != count; i++) {
        UnkPhotoInputEvent_l9cb530& event = self->Event(i);
        if (event.type == 1) {
            if (event.key == 0x800 || event.key == 0x400) {
                self->hud_hidden = !self->hud_hidden;
                fn_7100e8f9a0(static_cast<char*>(g_unk_7101d47310->field_0x2228), self->hud_hidden,
                              &g_unk_717273f970);
                fn_7100219d4c(g_unk_7101d47300, self->hud_hidden, 2);
            }
            if (event.key == 1 || event.key == 2)
                self->frame.pressed = true;
        }
        if (event.type == 2) {
            if (event.key == 0x100)
                self->frame.button_0x100 = true;
            else if (event.key == 0x200)
                self->frame.button_0x200 = true;
            if (event.key == 0x100000)
                self->frame.button_0x100000 = true;
            else if (event.key == 0x200000)
                self->frame.button_0x200000 = true;
        }
        switch (event.key) {
        case 0x400000:
            self->frame.axis_0x400000 = event.value;
            break;
        case 0x800000:
            self->frame.axis_0x800000 = event.value;
            break;
        case 0x1000000:
            self->frame.axis_0x1000000 = event.value;
            break;
        case 0x2000000:
            self->frame.axis_0x2000000 = event.value;
            // Keeps the four axis stores apart (the compiler would sink them into one store).
            asm("" ::: "memory");
            break;
        }
    }
    self->event_count = 0;
}
