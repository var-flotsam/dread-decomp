// Unit 99 (base::snd::CSoundSystemATK): under the system's mutex, moves the integer fades by `dt` and queues
// eight values when they changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDefaultAllocator.h"
#include "base/math/UnkSimd.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "base/tunable/CTunable.h"
#include "types.h"

using base::snd::UnkSoundSystemATK;

struct UnkSoundSystemUpdate_l0fa3d8;
void fn_71000fa3d8(UnkSoundSystemUpdate_l0fa3d8* self, f32 dt);
struct UnkRamps_l0fa70c;
bool fn_71000fa70c(UnkRamps_l0fa70c* self, f32 dt);
void fn_71000f88b8(UnkSoundSystemATK* self);
bool fn_71000f9450(UnkSoundSystemATK* self);
void fn_7101206010(void* self, const void* matrix);
void fn_710120602c(void* self, f32 value);
void fn_7101206034(void* self, f32 value);
void fn_7101206024(void* self, f32 value);

extern const u8 g_unk_7108b6ab60 __attribute__((visibility("hidden")));
extern u8 g_unk_7108b6aec0[] __attribute__((visibility("hidden")));
extern const s32 g_unk_7101647abc[8];

struct UnkIntFade_l0fa05c {
    s32 value;
    s32 start;
    s32 target;
    f32 duration;
    f32 time;
};

struct UnkSystem_l0fa05c {
    u8 pad_0x0[0xc4];
    f32 field_0xc4[3];  // 0xc4
    u8 pad_0xd0[0x10];
    f32 field_0xe0;
    f32 field_0xe4;
    u8 pad_0xe8[0xc];
    UnkIntFade_l0fa05c fades[8];  // 0xf4
    f32 field_0x194[8];  // 0x194
    u8 pad_0x1b4[0x40];
    f32 field_0x1f4[8];  // 0x1f4
    u8 pad_0x214[0x133];
    bool dirty;  // 0x347
    u8 pad_0x348[0x400220];
    nn::os::MutexType mutex;  // 0x400568
};
static_assert(__builtin_offsetof(UnkSystem_l0fa05c, mutex) == 0x400568, "layout");
static_assert(__builtin_offsetof(UnkSystem_l0fa05c, field_0x194) == 0x194, "layout");
static_assert(__builtin_offsetof(UnkSystem_l0fa05c, dirty) == 0x347, "layout");

struct UnkPayload_l0fa05c {
    u32 id;
    f32 value;
};

static inline f32 Saturate(f32 t) {
    return !(t >= 1.0f) ? t : 1.0f;
}

static inline void Pass_0xc4(const UnkSystem_l0fa05c* self) {
    base::math::simd::Vec4 value = {self->field_0xc4[0], self->field_0xc4[1], self->field_0xc4[2], 0.0f};
    fn_7101206010(g_unk_7108b6aec0, &value);
}

void fn_71000fa05c(UnkSystem_l0fa05c* self, f32 dt) {
    if (g_unk_7108b6ab60 & 1)
        return;
    fn_7100132cd0();
    UnkSoundSystemATK* system = reinterpret_cast<UnkSoundSystemATK*>(self);
    nn::os::MutexType* mutex = &self->mutex;
    fn_710006691c(mutex);
    fn_71000fa3d8(reinterpret_cast<UnkSoundSystemUpdate_l0fa3d8*>(self), dt);
    fn_710120602c(g_unk_7108b6aec0, 5.0f);
    fn_7101206034(g_unk_7108b6aec0, 100.0f);
    fn_7101206024(g_unk_7108b6aec0, 1.0f);
    fn_71000f88b8(system);
    Pass_0xc4(self);
    for (s32 index : g_unk_7101647abc) {
        UnkIntFade_l0fa05c& fade = self->fades[index];
        s32 value = fade.target;
        f32 current = fade.value;
        if (current - 1e-5f <= value && current + 1e-5f >= value)
            continue;
        fade.time += dt;
        if (fade.time < fade.duration) {
            const f32 range = value - fade.start;
            const f32 t = Saturate(fade.time / fade.duration);
            const f32 start = fade.start;
            value = (s32)(t * range + start);
        }
        fade.value = value;
    }
    fn_71000f9450(system);
    fn_71000fa70c(reinterpret_cast<UnkRamps_l0fa70c*>(self), dt);
    if (self->dirty) {
        self->dirty = false;
        for (s32 i = 0; i < 8; ++i) {
            UnkPayload_l0fa05c payload;
            payload.id = 0x4000000 + i;
            payload.value = self->field_0xe4 * 0.7f * self->field_0xe0 * self->field_0x194[i] * self->field_0x1f4[i];
            fn_71000faac4(system, 0x23, &payload);
        }
    }
    fn_7100066920(mutex);
}
