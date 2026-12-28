// Unit 2584 (tools/tu_map.py; no reflected class): fn_7100f04434 updates the object by the frame time (fn_7100f04520),
// then hands every listener in its list (data +0x8, count +0x10) a pair built from +0x30 and the word at
// +0x38 (fn_7100f035dc, in the CHearingSensor unit).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkHearingEvent_b49.h"
#include "types.h"

struct UnkHearingSource_b49 {
    u8 pad_0x0[0x8];
    UnkHearingListener_b49** listeners;
    u32 count;
    u8 pad_0x14[0x1c];
    u64 field_0x30;
    u32 field_0x38;
};

void fn_7100f04520(UnkHearingSource_b49* self, f32 dt);

// The caller passes the frame time (s0), which reaches fn_7100f04520 untouched.
void fn_7100f04434(UnkHearingSource_b49* self, f32 dt) {
    fn_7100f04520(self, dt);
    if (u32 n = self->count) {
        UnkHearingListener_b49** it = self->listeners;
        UnkHearingListener_b49** end = it + n;
        do {
            UnkHearingListener_b49* l = *it++;
            UnkHearingEvent_b49 event;
            event.data = reinterpret_cast<UnkHearingSource**>(self->field_0x30);
            event.count = self->field_0x38;
            fn_7100f035dc(l, &event);
        } while (it != end);
    }
}
