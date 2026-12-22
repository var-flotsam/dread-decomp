// CShakernautAIComponent unit: updates both sets of timed entries and, once every one has run out, fades out
// (0.2, fn_7100105a80) the sound its handle still points at. Names and layouts are placeholders.
#include "base/snd/UnkSound.h"
#include "types.h"

struct UnkTimedEntry_l6ae820 {
    f32 time;
    u8 pad_0x4[0x1c];
};

struct UnkTimedList_l6ae820 {
    UnkTimedEntry_l6ae820* data;
    u32 count;

    UnkTimedEntry_l6ae820* begin() { return data; }
    UnkTimedEntry_l6ae820* end() { return data + count; }
};

struct UnkSoundHandle_A3_b70 {
    UnkSound* sound;
    u64 id;
};

struct UnkFadeState_l6ae820 {
    UnkTimedList_l6ae820 first;
    u8 pad_0x10[0x18];
    UnkTimedList_l6ae820 second;
    u8 pad_0x38[0x40];
    UnkSoundHandle_A3_b70* handle;
    u64 handle_id;
};
static_assert(__builtin_offsetof(UnkFadeState_l6ae820, second) == 0x28, "layout");
static_assert(__builtin_offsetof(UnkFadeState_l6ae820, handle) == 0x78, "layout");

struct UnkShakernaut_l6ae820 {
    u8 pad_0x0[0x14818];
    UnkFadeState_l6ae820 fade;
};

void fn_71006b0980(UnkTimedEntry_l6ae820* entry, f32 dt);

static inline bool UpdateAll(UnkTimedList_l6ae820& list, f32 dt) {
    bool done = true;
    for (UnkTimedEntry_l6ae820& entry : list) {
        fn_71006b0980(&entry, dt);
        done &= !(entry.time > 0.0f);
    }
    return done;
}

void fn_71006ae820(UnkShakernaut_l6ae820* self, f32 dt) {
    UnkFadeState_l6ae820& fade = self->fade;
    const bool firstDone = UpdateAll(fade.first, dt);
    const bool secondDone = UpdateAll(fade.second, dt);
    const bool done = firstDone & secondDone;
    if (!done)
        return;
    UnkSoundHandle_A3_b70* handle = fade.handle;
    if (handle && handle->id == fade.handle_id && fade.handle_id != ~0ull && handle->sound &&
        handle->sound->field_0x118)
        fn_7100105a80(handle->sound, 0.2f, 0.0f);
}
