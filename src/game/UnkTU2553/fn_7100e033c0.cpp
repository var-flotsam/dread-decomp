// Unit 2553 (CGameManager): mutes or restores the music, a sound group and the rumble channels while the
// game is paused.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU23.h"
#include "game/sound/CMusicManager.h"
#include "types.h"
#include "base/snd/CSoundSystem.h"

struct UnkMusicMgr_b0019;
void fn_7100fdba30(UnkMusicMgr_b0019* self);
void fn_7100fdbbd0(UnkMusicMgr_b0019* self, bool force);

struct UnkSoundSystemMasks_ovb0074;

using base::input::UnkRumbleManager;
struct UnkTunableRumbleManager_b0068;

// The game's mode holder at +0x498.
struct UnkModeHolder_le033c0 {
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
    virtual bool vf_0x68();
};

static inline UnkMusicMgr_b0019* MusicManager() {
    if (!g_unk_71726bc560) {
        void* mem = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(mem);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(mem);
    }
    return reinterpret_cast<UnkMusicMgr_b0019*>(g_unk_71726bc560);
}

static inline UnkTunableRumbleManager_b0068* RumbleManager() {
    if (!g_unk_7101d47348) {
        UnkRumbleManager* m = static_cast<UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(m);
        g_unk_7101d47348 = m;
    }
    return reinterpret_cast<UnkTunableRumbleManager_b0068*>(g_unk_7101d47348);
}

// A set of channels, handed over by value.
struct alignas(8) UnkChannels_le033c0 {
    u32 bits;

    explicit UnkChannels_le033c0(u32 bits) : bits(bits) {}
    UnkChannels_le033c0(const UnkChannels_le033c0& other) : bits(other.bits) {}
};

static inline void EnableSounds(UnkSoundMgr* sounds, bool enable, UnkChannels_le033c0 channels) {
    fn_7100108464(reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(sounds), enable, &channels.bits);
}

static inline void EnableRumble(UnkTunableRumbleManager_b0068* rumble, bool enable, UnkChannels_le033c0 channels) {
    fn_7100075020(rumble, enable, &channels.bits);
}

void fn_7100e033c0(UnkGameManager* self, bool pause, bool keep) {
    if (pause) {
        fn_7100fdba30(MusicManager());
        EnableSounds(g_unk_7101d4d820, true, UnkChannels_le033c0(1));
        fn_7100108b34(g_unk_7101d4d820, 5, true, 0.2f);
        EnableRumble(RumbleManager(), true, UnkChannels_le033c0(0x19));
    } else {
        UnkModeHolder_le033c0* mode = static_cast<UnkModeHolder_le033c0*>(self->field_0x498);
        if (mode && mode->vf_0x68() && keep)
            return;
        fn_7100fdbbd0(MusicManager(), true);
        fn_7100108b34(g_unk_7101d4d820, 5, false, 0.2f);
        EnableSounds(g_unk_7101d4d820, false, UnkChannels_le033c0(1));
        EnableRumble(RumbleManager(), false, UnkChannels_le033c0(0x19));
    }
}
