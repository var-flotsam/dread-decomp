// Unit 2661 (CCutscene::CTunableCutscene): while the cutscene plays, finds the take with the given id, seeks
// to its start frame (snapped to whole frames) and starts the cutscene when its time has come.
// Names and layouts are placeholders.
#include <math.h>
#include "types.h"

struct UnkCutscene_l06a57c;
void fn_710106a57c(UnkCutscene_l06a57c* self);

struct UnkTakeId {
    u64 id;
};

struct UnkTakeEntry {
    UnkTakeId* take;
    u8 pad_0x8[0x4];
    s32 field_0xc;
    u8 pad_0x10[0x8];
};

struct UnkSeekCutscene {
    u8 pad_0x0[0x118];
    f32 field_0x118;
    u8 pad_0x11c[0x128 - 0x11c];
    UnkTakeEntry* takes;
    u32 take_count;
    u8 pad_0x134[0x4b0 - 0x134];
    s32 state;
    s32 field_0x4b4;
    s32 field_0x4b8;
    f32 field_0x4bc;

    bool IsPlaying() const { return (u32)(state - 1) < 4 || state == 6; }
};
static_assert(__builtin_offsetof(UnkSeekCutscene, state) == 0x4b0, "state");

void fn_7101069a6c(UnkSeekCutscene* self, f32 time, bool flag_a, bool flag_b);

void fn_7101068f7c(UnkSeekCutscene* self, const u64* id) {
    if (!self->IsPlaying())
        return;

    UnkTakeEntry* begin = self->takes;
    u32 count = self->take_count;
    UnkTakeEntry* it = begin;
    if (count != 0 && !(it->take->id == *id)) {
        for (++it; it != begin + count; ++it) {
            if (it->take->id == *id)
                break;
        }
    }
    if (it == begin + count)
        return;

    if (!self->IsPlaying())
        return;

    f32 frame = (f32)it->field_0xc * (1.0f / 30.0f) * 30.0f;
    frame = roundf(frame * 100.0f) / 100.0f;
    f32 whole = ceilf(frame);
    if (frame - 0.01f <= whole && frame + 0.01f >= whole)
        frame = whole;
    fn_7101069a6c(self, frame * (1.0f / 30.0f), true, false);

    if (self->state == 4)
        self->state = 2;
    if (self->state != 6 && self->field_0x4b4 == 1)
        return;

    f32 now = self->field_0x118 * (f32)self->field_0x4b8;
    f32 start = self->field_0x4bc;
    if (start + 1e-05f >= now && start - 1e-05f <= now)
        start = now;
    if (start >= now)
        fn_710106a57c(reinterpret_cast<UnkCutscene_l06a57c*>(self));
}
