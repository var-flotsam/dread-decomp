// CShakernautAIComponent unit: updates both sets of timed entries and, once every one has run out,
// fades out (0.2, fn_7100105a80) the sound its handle still points at if a request is queued there.
// Names and layouts are placeholders.
#include "base/snd/UnkSound.h"
#include "types.h"

struct UnkTimedEntry_6ae820 {
    f32 time;
    u8 pad_0x4[0x1c];
};

struct UnkTimedList_6ae820 {
    UnkTimedEntry_6ae820* data;
    u32 count;
};

struct UnkSoundHandle_6ae820 {
    UnkSound* sound;
    u64 id;
};

struct UnkFadeState_6ae820 {
    UnkTimedList_6ae820 first;
    u8 pad_0x10[0x18];
    UnkTimedList_6ae820 second;
    u8 pad_0x38[0x40];
    UnkSoundHandle_6ae820* handle;
    u64 handle_id;
};
static_assert(__builtin_offsetof(UnkFadeState_6ae820, second) == 0x28, "layout");
static_assert(__builtin_offsetof(UnkFadeState_6ae820, handle) == 0x78, "layout");

struct UnkShakernaut_6ae820 {
    u8 pad_0x0[0x14818];
    UnkFadeState_6ae820 fade;
};

void fn_71006b0980(UnkTimedEntry_6ae820* entry, f32 dt);

static inline bool UpdateAll_6ae820(UnkTimedList_6ae820& list, f32 dt) {
    bool done = true;
    UnkTimedEntry_6ae820* end = list.data + list.count;
    for (UnkTimedEntry_6ae820* entry = list.data; entry != end; entry++) {
        fn_71006b0980(entry, dt);
        done = done && !(entry->time > 0.0f);
    }
    return done;
}

void fn_71006ae820(void* self, f32 dt) {
    UnkFadeState_6ae820& fade = static_cast<UnkShakernaut_6ae820*>(self)->fade;
    bool firstDone = UpdateAll_6ae820(fade.first, dt);
    bool secondDone = UpdateAll_6ae820(fade.second, dt);
    if (!firstDone || !secondDone)
        return;
    UnkSoundHandle_6ae820* handle = fade.handle;
    if (handle && handle->id == fade.handle_id && fade.handle_id != ~0ull && handle->sound &&
        handle->sound->field_0x118)
        fn_7100105a80(handle->sound, 0.2f, 0.0f);
}
