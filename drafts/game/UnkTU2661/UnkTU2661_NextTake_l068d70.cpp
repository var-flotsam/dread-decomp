// Unit 2661 (CCutscene::CTunableCutscene): while the cutscene plays, seeks to the take after the current one
// (wrapping to the first), snapped to whole frames, and starts the cutscene when its time has come.
// Names and layouts are placeholders.
#include <math.h>
#include "types.h"

struct UnkCutscene_l06a57c;
void fn_710106a57c(UnkCutscene_l06a57c* self);

struct UnkNextTakeId {
    u64 id;
};

struct UnkNextTakeEntry {
    UnkNextTakeId* take;
    u8 pad_0x8[0x4];
    s32 frame;
    u8 pad_0x10[0x8];
};

struct UnkNextTakeCutscene;
void fn_7101069a6c(UnkNextTakeCutscene* self, f32 time, bool flag_a, bool flag_b);

static inline f32 RoundToHundredths(f32 value) {
    return roundf(value * 100.0f) / 100.0f;
}

struct UnkNextTakeCutscene {
    u8 pad_0x0[0x118];
    f32 field_0x118;
    u8 pad_0x11c[0x128 - 0x11c];
    UnkNextTakeEntry* takes;
    u32 take_count;
    u8 pad_0x134[0x178 - 0x134];
    UnkNextTakeEntry* current;
    u8 pad_0x180[0x4b0 - 0x180];
    s32 state;
    s32 field_0x4b4;
    s32 field_0x4b8;
    f32 field_0x4bc;

    bool IsPlaying() const { return (u32)(state - 1) < 4 || state == 6; }

    u32 IndexOf(const UnkNextTakeEntry* entry) const {
        UnkNextTakeEntry* it = takes;
        UnkNextTakeEntry* end = takes + take_count;
        for (; it != end; ++it) {
            if (entry->take->id == it->take->id)
                break;
        }
        return it - takes;
    }

    // The take after the current one; the first after the last.
    UnkNextTakeEntry* NextTake() const {
        if (current && take_count != 0 && current == &takes[take_count - 1])
            return takes;
        return &takes[IndexOf(current) + 1];
    }
};
static_assert(__builtin_offsetof(UnkNextTakeCutscene, current) == 0x178, "current");
static_assert(__builtin_offsetof(UnkNextTakeCutscene, state) == 0x4b0, "state");

// Seeks to a take's start, snapped to whole frames, and starts the cutscene when its time has come.
static void SeekTo(UnkNextTakeCutscene* self, const UnkNextTakeEntry* entry) {
    if (!self->IsPlaying())
        return;

    f32 frame = RoundToHundredths((f32)entry->frame * (1.0f / 30.0f) * 30.0f);
    f32 whole = ceilf(frame);
    if (frame - 0.01f <= whole && frame + 0.01f >= whole)
        frame = whole;
    f32 time = RoundToHundredths((frame * (1.0f / 30.0f) + 0.01f) * 30.0f) / 30.0f;
    fn_7101069a6c(self, time, true, false);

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

void fn_7101068d70(UnkNextTakeCutscene* self) {
    if (!self->IsPlaying())
        return;

    if (UnkNextTakeEntry* next = self->NextTake())
        SeekTo(self, next);
}
