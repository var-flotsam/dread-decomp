// Unit 2732 (tools/tu_map.py): hands the captured controller states to every listener as button
// events, empties the capture table, and when nothing was pressed lets an animated camera know.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/input/InputListener.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::input::InputListener;

struct UnkFrameClock_l19b2fc {
    u8 pad_0x0[0x2c];
    f32 time;
};

// Adds an event to the listener unless it holds kMaxEvents.
inline void PushEvent_l19b2fc(InputListener* listener, u32 button, u32 phase, f32 value, const u32& controller) {
    if (listener->event_count >= InputListener::kMaxEvents)
        return;
    const f32 time = reinterpret_cast<UnkFrameClock_l19b2fc*>(g_unk_7101d47328)->time;
    const u32 source = controller;
    listener->events[listener->event_count].button = button;
    listener->events[listener->event_count].phase = phase;
    listener->events[listener->event_count].time = time;
    listener->events[listener->event_count].value = value;
    listener->events[listener->event_count].controller = source;
    listener->event_count++;
}

struct UnkPadListenerNode_l19b2fc {
    InputListener* listener;
    UnkPadListenerNode_l19b2fc* next;
};

struct UnkPadCapture_l19b2fc {
    u32 held;
    u32 released;
    u32 pressed;
    f32 values[32];
    u32 controller;
};

struct UnkItemList_l19b2fc {
    u8 pad_0x0[0x10];
    UnkPadListenerNode_l19b2fc* listeners;
    u8 pad_0x18[0x18];
    UnkPadCapture_l19b2fc captures[60];
    u32 count;
    bool enabled;
    u8 pad_0x21f5[0xb];
    bool wasPaused;
};
static_assert(__builtin_offsetof(UnkItemList_l19b2fc, wasPaused) == 0x2200, "");

void fn_710119b2fc(UnkItemList_l19b2fc* self) {
    if (!self->enabled)
        return;
    bool paused = fn_7100decc5c(g_unk_7101d47310);
    bool any = false;
    for (u32 i = 0; i < self->count; i++) {
        // Any button state, or any analog value off centre, counts as input.
        any = any || self->captures[i].held || self->captures[i].released || self->captures[i].pressed;
        u32 k = 0;
        while (!any && k < 32) {
            any = any || self->captures[i].values[k] > 0.01f || self->captures[i].values[k] < -0.01f;
            k++;
        }
        for (UnkPadListenerNode_l19b2fc* node = self->listeners; node; node = node->next) {
            if (!(node->listener->heard_while_paused || !paused)) {
                if (!self->wasPaused)
                    PushEvent_l19b2fc(node->listener, 0x80000, 1, 0.0f, self->captures[i].controller);
            } else {
                if (node->listener->frames_to_wait > 0)
                    continue;
                for (u32 bit = 0; bit < 32; bit++) {
                    const u32 button = 1u << bit;
                    if (!(node->listener->buttons & button))
                        continue;
                    if (self->captures[i].pressed & button)
                        PushEvent_l19b2fc(node->listener, button, 1, self->captures[i].values[bit],
                                          self->captures[i].controller);
                    if (self->captures[i].held & button)
                        PushEvent_l19b2fc(node->listener, button, 2, self->captures[i].values[bit],
                                          self->captures[i].controller);
                    if (self->captures[i].released & button)
                        PushEvent_l19b2fc(node->listener, button, 3, self->captures[i].values[bit],
                                          self->captures[i].controller);
                }
            }
        }
    }
    self->wasPaused = paused;
    for (UnkPadListenerNode_l19b2fc* node = self->listeners; node; node = node->next) {
        s32 frames = node->listener->frames_to_wait;
        node->listener->frames_to_wait = frames > 0 ? frames - 1 : 0;
    }
    self->count = 0;
    if (any)
        return;
    if (fn_7101196fd8(g_unk_7101d47330))
        return;
    if (fn_7100ded930(g_unk_7101d47310))
        return;
    CCameraComponent* cameras = fn_7100defcec(g_unk_7101d47310);
    if (!cameras)
        return;
    UnkCameraCtrl* camera = fn_71010e2080(cameras);
    if (!camera)
        return;
    if (!fn_710009d50c(camera->vf_0x0(), fn_71010e7f90()))
        return;
    // Slot 0x60 of the animated camera controller.
    reinterpret_cast<void (*)(UnkCameraCtrl*)>(camera->vtable[12])(camera);
}
