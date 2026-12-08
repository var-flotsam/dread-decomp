// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu settles back: it fades the music out, plays a
// sound, stops the rumble, fades the effect player in when it is not running and resets the render views.
// Names and layouts are placeholders.
#include "base/snd/CSoundSystem.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2656.h"
#include "game/UnkVec_710048a194.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

void fn_710010825c(UnkSoundMgr* manager, const u32* id, f32 time);
void fn_7100219e7c(UnkRenderManager* self, u32 index, u32 value);
void fn_7100219e88(UnkRenderManager* self, u32 view, f32 x, f32 y);
void fn_7100219ef4(UnkRenderManager* self, const f32* rect, u32 view);

struct UnkIngameMenu_l18ba9c {
    u8 pad_0x0[0x260];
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

void fn_710118ba9c(UnkIngameMenu_l18ba9c* self) {
    self->field_0x260 = 8;
    self->field_0x264 = 0.4f;

    void* music = g_unk_71726bc560;
    if (!music) {
        music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(2), UnkMaskOf<UnkMusicMaskTag>::All(), 0.4f);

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
        UnkVec_710048a194 origin;
        origin.xy = 0;
        origin.z = 0;
        fn_7101053850(effects, &origin, 1, 0.4f, 1.0f);
    }

    fn_7100219e7c(g_unk_7101d47300, 1, 0);
    fn_7100219e88(g_unk_7101d47300, 0, 10.0f, 7000.0f);
    f32 rect[4];
    rect[0] = 0.0f;
    rect[1] = 0.0f;
    rect[2] = 0.0f;
    rect[3] = 1.0f;
    fn_7100219ef4(g_unk_7101d47300, rect, 0);
}
