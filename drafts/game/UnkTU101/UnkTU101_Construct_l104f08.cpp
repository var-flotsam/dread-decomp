// Unit 101: default construction of a sound voice's state: unit volumes and pitches, empty ids, zero
// vectors, unset handles.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkTU101.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

namespace {

// A value that moves towards a target over a duration.
template <typename T>
struct UnkRamp_l104f08 {
    T current;
    T from;
    T to;
    f32 duration;
    f32 elapsed;

    UnkRamp_l104f08() : current(), from(), to(), duration(), elapsed() {}

    // Jumps to a value.
    void Set(T value) {
        to = value;
        from = value;
        current = value;
    }
};

struct UnkVec3_l104f08 {
    f32 x, y, z;

    explicit UnkVec3_l104f08(const base::math::CVector3D& v) : x(v.x), y(v.y), z(v.z) {}
};

struct UnkRef_l104f08 {
    s32 index = 0x7fffffff;
    s32 serial = 0;
};

struct UnkState_l104f08 {
    u64 field_0x0 = 0;
    u64 field_0x8 = 0;
};

struct UnkVoice_l104f08 {
    UnkRamp_l104f08<f32> volume;      // 0x0
    UnkRamp_l104f08<f32> field_0x14;  // 0x14
    UnkRamp_l104f08<f32> field_0x28;  // 0x28
    UnkRamp_l104f08<f32> field_0x3c;  // 0x3c
    UnkRamp_l104f08<f32> field_0x50;  // 0x50
    UnkRamp_l104f08<s32> field_0x64;  // 0x64
    void* owner = nullptr;            // 0x78
    u64 field_0x80 = 0;
    CStrId name;          // 0x88
    CFilePathStrId path;  // 0x90
    UnkVec3_l104f08 position;  // 0x98
    UnkVec3_l104f08 field_0xa4;
    UnkRef_l104f08 field_0xb0;
    UnkRef_l104f08 field_0xb8;
    s32 mode = 1;        // 0xc0
    s32 voice_id = -1;   // 0xc4
    s32 field_0xc8 = -1;
    s32 field_0xcc = 0;
    s32 field_0xd0 = -1;
    s32 field_0xd4 = 0;
    s32 field_0xd8 = 0;
    s32 field_0xdc = 0;
    s32 field_0xe0 = 16000;
    f32 field_0xe4 = 0.0f;
    f32 field_0xe8 = 0.0f;
    f32 field_0xec = 1.0f;
    f32 field_0xf0;
    f32 field_0xf4 = 1.0f;
    f32 field_0xf8 = 0.0f;
    f32 field_0xfc = 0.0f;
    f32 field_0x100 = 0.0f;
    f32 field_0x104 = -1.0f;
    f32 field_0x108 = 0.0f;
    f32 field_0x10c = -1.0f;
    UnkState_l104f08 state;  // 0x110
    u32 field_0x120 = 0;
    bool field_0x124 = true;

    UnkVoice_l104f08()
        : name(g_empty_str_id), path(g_empty_file_path_id), position(g_unk_710164779c),
          field_0xa4(g_unk_710164779c) {
        field_0x14.Set(1.0f);
        field_0xf0 = 1.0f;
        volume.Set(1.0f);
        field_0x3c.Set(1.0f);
        field_0x64.current = 16000;
        field_0x64.from = 16000;
        field_0x64.to = 16000;
        state = UnkState_l104f08();
    }
};

static_assert(__builtin_offsetof(UnkVoice_l104f08, name) == 0x88, "layout");
static_assert(__builtin_offsetof(UnkVoice_l104f08, position) == 0x98, "layout");
static_assert(__builtin_offsetof(UnkVoice_l104f08, field_0xe0) == 0xe0, "layout");
static_assert(__builtin_offsetof(UnkVoice_l104f08, field_0x124) == 0x124, "layout");

}  // namespace

void fn_7100104f08(void* voice) {
    new (voice) UnkVoice_l104f08();
}
