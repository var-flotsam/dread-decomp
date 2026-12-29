// Unit 2553 (CGameManager): ducks the music, a sound channel and the rumble while a mode is on, and
// restores them when it goes off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/UnkSoundMgr.h"
#include "game/CBossAIComponent.h"
#include "game/UnkTU23.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/UnkTU99.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

// The tunable fields this function reads.
struct UnkDuckTunable_le03570 {
    u8 pad_0x0[0x24];
    f32 field_0x24;  // the music level while ducked
};

struct UnkSoundTunable_le03570 {
    u8 pad_0x0[0x28];
    f32 field_0x28;
    u8 pad_0x2c[0x10];
    f32 field_0x3c;
};

struct UnkGameManager_le03570 {
    u8 pad_0x0[0x231c];
    bool ducked;           // 0x231c
    bool field_0x231d;     // 0x231d
    u8 pad_0x231e[0x6];
    f32 saved_music_level;  // 0x2324
};
static_assert(__builtin_offsetof(UnkGameManager_le03570, saved_music_level) == 0x2324, "layout");

static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

static inline UnkTunableRumbleManager_b0068* RumbleManager() {
    base::input::UnkRumbleManager* manager = g_unk_7101d47348;
    if (!manager) {
        manager = static_cast<base::input::UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(manager);
        g_unk_7101d47348 = manager;
    }
    return reinterpret_cast<UnkTunableRumbleManager_b0068*>(manager);
}

// Ramps one of the sound system's channels to `value` over `duration` seconds.
inline void RampSoundChannel(s32 channel, f32 value, f32 duration) {
    fn_71000fbe1c(reinterpret_cast<UnkRampTable*>(&g_unk_7101d4d820->field_0x8), channel, value,
                  duration);
}

static inline const UnkSoundTunable_le03570& SoundTunable() {
    return reinterpret_cast<const UnkSoundTunable_le03570&>(g_tunable_sound_system_atk);
}

static inline const UnkDuckTunable_le03570& DuckTunable() {
    return reinterpret_cast<const UnkDuckTunable_le03570&>(g_tunable_music_volume);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100e03570(UnkGameManager_le03570* self, bool duck) {
    if (self->ducked != duck) {
        if (duck) {
            self->field_0x231d = false;
            self->saved_music_level = fn_7100fd7b3c(MusicManager());
            fn_7100fd7af8(MusicManager(), DuckTunable().field_0x24, 0.2f);
            RampSoundChannel(5, DuckTunable().field_0x24 * SoundTunable().field_0x3c, 0.14f);
            RampSoundChannel(0, 0.0f, 0.14f);
            fn_7100108b34(g_unk_7101d4d820, 0, true, 0.2f);
            UnkTunableRumbleManager_b0068* rumble = RumbleManager();
            alignas(8) u32 channels = 9;
            fn_7100075020(rumble, true, &channels);
        } else {
            fn_7100fd7af8(MusicManager(), self->saved_music_level, 0.2f);
            RampSoundChannel(5, self->saved_music_level * SoundTunable().field_0x3c, 0.14f);
            alignas(8) u32 mask = 1;
            fn_7100108464(reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(g_unk_7101d4d820), false, &mask);
            fn_7100108b34(g_unk_7101d4d820, 0, false, 0.2f);
            RampSoundChannel(0, SoundTunable().field_0x28, 0.14f);
            self->field_0x231d = false;
            UnkTunableRumbleManager_b0068* rumble = RumbleManager();
            alignas(8) u32 channels = 9;
            fn_7100075020(rumble, false, &channels);
        }
    }
    self->ducked = duck;
}
