// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu's opening. Hides its widgets, sets the scene
// state up, tints the fade screen, mutes sound groups and ducks the music. Names and layouts are placeholders.
// It belongs in src/game/UnkTU2726/UnkTU2726_Ingame_ovb0168.cpp, beside the unit's statics.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "engine/scene/UnkToggle.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMask.h"
#include "game/UnkPlayer.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2578.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "../../../src/game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;

struct UnkIngameMenu_l189e6c {
    u8 pad_0x0[0x2b8];
    f32 field_0x2b8;
};
void fn_710118a284(UnkIngameMenu_l189e6c* self);

struct UnkMenuItem_l189e6c {
    u8 pad_0x0[0x18];
    UnkToggle toggle;
};

struct UnkMenuWidgets_l189e6c {
    UnkGuiDisplayObject* labels[2];
    UnkMenuItem_l189e6c* items[2];
};
extern UnkMenuWidgets_l189e6c g_unk_7172a0b8e0 __attribute__((visibility("hidden")));

struct UnkColor4_l189e6c {
    f32 r, g, b, a;
};
extern UnkColor4_l189e6c g_unk_7172a0b7f8;
extern UnkColor4_l189e6c g_unk_710164d1cc;

struct UnkSceneState_l189e6c {
    u8 pad_0x0[0x11c];
    f32 field_0x11c;
};

struct UnkPlayerFlags_l189e6c {
    u8 pad_0x0[0x114];
    bool field_0x114;
    u8 pad_0x115[7];
    bool field_0x11c;
};
struct UnkPlayerView_l189e6c {
    u8 pad_0x0[0x228];
    UnkPlayerFlags_l189e6c** field_0x228;  // its +0x50 is the flags block
};

struct UnkFlagRef_l189e6c {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* composition;
};

inline const UnkMask& UnkMaskNone4() {
    static UnkMask s asm("g_unk_71727bdf70");
    return s;
}
inline const UnkMask& UnkMaskAll4() {
    static UnkMask s asm("g_unk_71727bdf60")(~UnkMaskNone4().bits & 0xf);
    return s;
}

static inline UnkSceneState_l189e6c* SceneState() {
    if (!g_unk_7101d47320) {
        auto* state = static_cast<UnkStruct_0x128*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(state);
        g_unk_7101d47320 = state;
    }
    return reinterpret_cast<UnkSceneState_l189e6c*>(g_unk_7101d47320);
}

static inline void* Music() {
    if (!g_unk_71726bc560) {
        void* music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    return g_unk_71726bc560;
}

void fn_7101189e6c(UnkIngameMenu_l189e6c* self) {
    UnkMenuWidgets_l189e6c& widgets = g_unk_7172a0b8e0;
    fn_710020ac34(&widgets.items[0]->toggle, false);
    fn_710020ac34(&widgets.items[1]->toggle, false);
    fn_71011cdce8(widgets.labels[0], false);
    fn_71011cdc30(widgets.labels[0], false);
    fn_71011cdce8(widgets.labels[1], false);
    fn_71011cdc30(widgets.labels[1], false);

    fn_7100f011c4(reinterpret_cast<UnkStruct_0x128*>(SceneState()), 0x4c);
    fn_7100f011c4(reinterpret_cast<UnkStruct_0x128*>(SceneState()), 0x4d);
    SceneState()->field_0x11c = 1.0f;
    fn_7100f00714(reinterpret_cast<UnkStruct_0x128*>(SceneState()));

    self->field_0x2b8 = -1.0f;

    UnkPlayerFlags_l189e6c* flags = reinterpret_cast<UnkPlayerView_l189e6c*>(fn_7100dec788(g_unk_7101d47310))
                                        ->field_0x228[0x50 / 8];
    if (flags->field_0x11c)
        flags->field_0x114 = false;

    UnkColor4_l189e6c& color = g_unk_7172a0b7f8;
    const UnkColor4_l189e6c& target = g_unk_710164d1cc;
    if (color.a != target.a) {
        if (auto* ref = static_cast<UnkFlagRef_l189e6c*>(g_unk_7101d47310->field_0x2258)) {
            if (UnkGuiDisplayObject* container = ref->composition) {
                UnkGuiDisplayObject* fade;
                {
                    CStrId name("FadeScreen", true);
                    fade = fn_71011d98ec(static_cast<UnkGuiDisplayObjectContainer*>(container), name.data->Key());
                }
                if (fade && fn_710009d50c(fade->GetClass(), fn_71011f6890())) {
                    unk_gui::fn_71011cfc24(fade, reinterpret_cast<const unk_gui::UnkColor&>(color), true);
                    color = target;
                }
            }
        }
    }

    u32 muted = 1;
    CSoundSystem_SetGroupsMuted(reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(g_unk_7101d4d820), true, &muted);

    fn_7100fdb9e0(static_cast<UnkMgr_0xf18*>(Music()), 1, 1, -1.0f, 0.5f);
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(Music()), UnkMaskAll4(), UnkMaskOf<UnkMusicMaskTag>::All(), 0.5f);
    fn_7100108b0c(g_unk_7101d4d820, 5, 0.0f);
    fn_710118a284(self);
}
