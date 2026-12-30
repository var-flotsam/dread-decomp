// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu's death-by-escape reaction. It fades the music,
// plays a sound, sets the rumble, starts a screen effect and plays the escape stream.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/snd/CSoundSystem.h"
#include "game/CBossAIComponent.h"
#include "game/UnkBlock_7100108620.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU23.h"
#include "game/UnkTU315.h"
#include "game/UnkTU39.h"
#include "game/UnkVec_710048a194.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkIngameMenu_l18d308 {
    u8 pad_0x0[0x50];
    bool field_0x50;
    u8 pad_0x51[0x20f];
    u32 field_0x260;
    f32 field_0x264;
};

struct UnkZero_l18cdfc {
    u32 value;
    UnkZero_l18cdfc() : value(0) {}
};

// Every rumble channel: the complement of a zero, limited to five bits.
inline const UnkZero_l18cdfc& RumbleChannelsNone_l18cdfc() {
    static UnkZero_l18cdfc s_value;
    return s_value;
}
inline u32 RumbleChannelsAll_l18cdfc() {
    static u32 s_mask = ~RumbleChannelsNone_l18cdfc().value & 0x1f;
    return s_mask;
}

struct UnkGameManagerSets_l18d308 {
    u8 pad_0x0[0x24f8];
    base::DeferredSet<base::DeferredCallback<bool>> callbacks;
};

struct UnkSoundSystemPlayView_ovb0074;
struct UnkSoundDesc_ovb0074;

// Tells everyone registered on the game manager about the change.
static inline void NotifyCallbacks_l18d308(UnkGameManagerSets_l18d308* manager, bool value) {
    fn_71000303c0(&manager->callbacks, &value);
}

void fn_710118d308(void* object) {
    UnkIngameMenu_l18d308* self = static_cast<UnkIngameMenu_l18d308*>(object);
    self->field_0x50 = false;
    self->field_0x260 = 9;
    self->field_0x264 = 0.75f;

    void* music = g_unk_71726bc560;
    if (!music) {
        music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(2), UnkMaskOf<UnkMusicMaskTag>::All(), 0.75f);

    fn_7100108b1c(g_unk_7101d4d820);
    alignas(8) u32 sound = 0xef;
    fn_710010825c(g_unk_7101d4d820, &sound, 0.2f);

    base::input::UnkRumbleManager* rumble = g_unk_7101d47348;
    if (!rumble) {
        rumble = static_cast<base::input::UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(rumble);
        g_unk_7101d47348 = rumble;
    }
    alignas(8) u32 channels = RumbleChannelsAll_l18cdfc();
    fn_7100074f94(rumble, &channels);

    void* effects = g_unk_7101d47310->field_0x1040;
    if (!fn_7101053a0c(effects)) {
        UnkVec_710048a194 position;
        position.xy = 0x3f8000003f800000ull;
        position.z = 0x3f800000;
        fn_7101053850(effects, &position, 1, 0.75f, 1.0f);
    }

    fn_7100219e7c(g_unk_7101d47300, 1, 0);
    fn_7100219e88(g_unk_7101d47300, 0, 0.0f, 7000.0f);
    {
        f32 rect[4];
        rect[0] = 1.0f;
        rect[1] = 1.0f;
        rect[2] = 1.0f;
        rect[3] = 1.0f;
        fn_7100219ef4(g_unk_7101d47300, rect, 0);
    }

    UnkBlock_7100108620 desc;
    desc.field_0x0 = 5;
    reinterpret_cast<CFilePathStrId&>(desc.path) = CFilePathStrId("streams/maps/Samus_DeathByEscape.wav", true);
    desc.field_0x30 = 0.2f;
    CSoundSystem_PlayOrRestartSound(reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820),
                                    reinterpret_cast<UnkSoundDesc_ovb0074*>(&desc));

    NotifyCallbacks_l18d308(reinterpret_cast<UnkGameManagerSets_l18d308*>(g_unk_7101d47310), true);
}
