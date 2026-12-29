// UnkTU811 (CEmmyAIComponent): keeps the E.M.M.I.'s sound in step with its state's settings: stops it when it
// should not play, and otherwise sets up the shared sound description while nothing plays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkEmmyStateAI_b0193.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/UnkAtExit.h"
#include "types.h"

using base::global::CFilePathStrId;

// The handle's view of the reference block.
struct UnkSoundRefView_l559c58 {
    void* sound;
    s64 serial;
};

static inline bool Playing(const base::snd::SoundHandle& handle) {
    const UnkSoundRefView_l559c58* ref = reinterpret_cast<const UnkSoundRefView_l559c58*>(handle.ref);
    return ref && ref->serial == handle.serial && handle.serial != -1 && ref->sound;
}

struct UnkEmmySoundSettings_l559c58 {
    u8 pad_0x0[0xd0];
    f32 volume;    // 0xd0
    f32 min_dist;  // 0xd4
    f32 max_dist;  // 0xd8
    u8 pad_0xdc[0x1b0 - 0xdc];
    bool tracked;  // 0x1b0
};

struct UnkEmmySettingsSource {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual UnkEmmySoundSettings_l559c58* GetSettings();  // 0xd8
};

struct UnkEmmyMotion_l559c58 {
    u8 pad_0x0[0x118];
    f32 value;  // 0x118
};

struct UnkEmmyEntity_l559c58 {
    u8 pad_0x0[0x1f0];
    UnkEmmyMotion_l559c58* motion;  // 0x1f0
};

static inline bool NearZero(f32 value) {
    return value - 0.001f <= 0.0f && value + 0.001f >= 0.0f;
}

static inline void StopSound(UnkEmmyStateAI_b0193* self) {
    fn_7100d7c510(self->field_0x30, &self->sound, 0.0f, 0.0f);
    self->sound = g_unk_7108b6c460;
}

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

void fn_710034e0b8(void* desc);  // UnkSoundDesc's destructor

// The unit's statics from the sound's file (built by the unit's static initialiser) to its description.
struct UnkSoundStatics_l559c58 {
    CFilePathStrId path;
    u8 pad_0x8[0x2b8 - 0x8];
    u64 guard;  // 0x2b8
    u8 pad_0x2c0[0x3c8 - 0x2c0];
    UnkSoundDesc desc;  // 0x3c8
};
static_assert(__builtin_offsetof(UnkSoundStatics_l559c58, desc) == 0x3c8, "layout");
extern UnkSoundStatics_l559c58 g_unk_71726e2038 __attribute__((visibility("hidden")));

void fn_7100559c58(UnkEmmyStateAI_b0193* self) {
    if (!self->settings->GetSettings()->tracked) {
        if (Playing(self->sound))
            StopSound(self);
        return;
    }
    UnkEmmyMotion_l559c58* motion = reinterpret_cast<UnkEmmyEntity_l559c58*>(self->field_0x30)->motion;
    f32 value = motion ? motion->value : 0.0f;
    bool settled = NearZero(value);
    bool playing = Playing(self->sound);
    if (!settled) {
        if (playing)
            return;
        UnkSoundStatics_l559c58& statics = g_unk_71726e2038;
        if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.guard), __ATOMIC_ACQUIRE) & 1), 0)) {
            if (__cxa_guard_acquire(&statics.guard)) {
                new (&statics.desc) UnkSoundDesc;
                __cxa_atexit(fn_710034e0b8, &statics.desc, g_unk_7101a19000);
                __cxa_guard_release(&statics.guard);
            }
        }
        UnkSoundDesc& desc = statics.desc;
        desc.path = statics.path;
        desc.kind.field_0x0 = 6;
        desc.field_0x6d = true;
        desc.field_0x38 = self->settings->GetSettings()->volume;
        desc.field_0x3c = self->settings->GetSettings()->min_dist;
        desc.field_0x40 = self->settings->GetSettings()->max_dist;
        desc.field_0x6c = true;
    } else if (playing) {
        StopSound(self);
    }
}
