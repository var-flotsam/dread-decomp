// Unit 99 (sound system thread): the body of the sound update thread. Until the thread's state is 3
// (stopping), it passes the time since the last pass (clamped to 1/60..1/30 s) to the sound update
// and sleeps out the rest of a 33 ms period.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <atomic>

#include <nn/os.h>

#include "types.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU99.h"

s64 fn_7100080bd0(UnkGfxFrameSource* timer);
void fn_71000fabec(UnkIdMap* map, f32 seconds);

struct UnkSoundThread {
    u8 pad_0x0[0x1e4];
    std::atomic<s32> state;  // +0x1e4
};

void fn_71000f95b0(void* arg) {
    UnkSoundThread* self = static_cast<UnkSoundThread*>(arg);
    u32 last = fn_7100080bd0(g_unk_7101d47328);
    nn::os::GetCurrentThread();
    while (self->state != 3) {
        u32 prev = last;
        last = fn_7100080bd0(g_unk_7101d47328);
        UnkIdMap* map = g_unk_7101d685c8;
        u32 elapsed = last - prev;
        if (map != nullptr && elapsed != 0) {
            f32 seconds = elapsed * 0.001f;
            const f32 minStep = 1.0f / 60.0f;
            const f32 maxStep = 1.0f / 30.0f;
            fn_71000fabec(map, seconds <= minStep ? minStep : (seconds >= maxStep ? maxStep : seconds));
        }
        u32 spent = fn_7100080bd0(g_unk_7101d47328) - last;
        if (spent <= 32)
            fn_7100066854(self, 33 - spent);
    }
}
