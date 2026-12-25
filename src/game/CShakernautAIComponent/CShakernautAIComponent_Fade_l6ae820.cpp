// CShakernautAIComponent unit: updates both sets of timed hit boxes and, once every one has run out, fades out
// (0.2, fn_7100105a80) the sound its handle still points at.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSound.h"
#include "types.h"

struct UnkShakernautHitBox_l6b0980;
void fn_71006b0980(UnkShakernautHitBox_l6b0980* self, f32 dt);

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

void fn_71006ae820(void* component, f32 dt) {
    UnkShakernaut_l6ae820* self = static_cast<UnkShakernaut_l6ae820*>(component);
    UnkFadeState_l6ae820& fade = self->fade;
    bool firstDone = true;
    for (UnkTimedEntry_l6ae820& entry : fade.first) {
        fn_71006b0980(reinterpret_cast<UnkShakernautHitBox_l6b0980*>(&entry), dt);
        firstDone &= !(entry.time > 0.0f);
    }
    bool secondDone = true;
    for (UnkTimedEntry_l6ae820& entry : fade.second) {
        fn_71006b0980(reinterpret_cast<UnkShakernautHitBox_l6b0980*>(&entry), dt);
        secondDone &= !(entry.time > 0.0f);
    }
    if (firstDone && secondDone) {
        UnkSoundHandle_A3_b70* handle = fade.handle;
        if (handle && handle->id == fade.handle_id && fade.handle_id != ~0ull && handle->sound &&
            handle->sound->field_0x118)
            fn_7100105a80(handle->sound, 0.2f, 0.0f);
    }
}
