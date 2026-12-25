// Unit 2730 (the cutscene manager): a scene starts: the manager takes a counted reference to it, sets up the
// render, HUD, team and rumble state for it, stops the boss timelines, fades the music and tells its listeners.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/CFXComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/CTimelineComponent.h"
#include "game/CWeaponMovement.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMask.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSphereList.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU315.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkComponentOwner;

void fn_7100d7adec(UnkComponentOwner* self);

struct UnkCinematic_l197290;
UnkCinematic_l197290* fn_710084d7f0(void* owner);

struct UnkCinematic_l197290 {
    u8 pad_0x0[0x132f8];
    bool field_0x132f8;
};

struct UnkScene_l197290 : base::RefCounted {
    u8 pad_0xc[0x500 - 0xc];
    bool field_0x500;
    u8 pad_0x501[0x520 - 0x501];
    u8 field_0x520;
};
static_assert(__builtin_offsetof(UnkScene_l197290, field_0x520) == 0x520, "layout");

struct UnkCallback_l197290 {
    void* object;
    void (*fn)(void* object, UnkScene_l197290* scene, u32 mode);
};

struct UnkSceneManager_l197290 {
    u8 pad_0x0[0x30];
    base::global::CRntVector<UnkCallback_l197290> callbacks;  // 0x30
    UnkScene_l197290* scene;                                    // 0x58
    u8 pad_0x60[0xb14 - 0x60];
    bool field_0xb14;
};
static_assert(__builtin_offsetof(UnkSceneManager_l197290, scene) == 0x58, "layout");
static_assert(__builtin_offsetof(UnkSceneManager_l197290, field_0xb14) == 0xb14, "layout");

struct UnkHud_l197290 {
    u8 pad_0x0[0x4a0];
    u32 field_0x4a0;
    bool field_0x4a4;
};

struct UnkSphereEntry_l197290 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;
};

struct UnkComponent_l197290 {
    u8 pad_0x0[0x30];
    void* owner;
};

struct UnkBossAI_l197290 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;
};

struct UnkCharClassBossAI_l197290 {
    u8 pad_0x0[0x50c];
    bool field_0x50c;
};

struct UnkBossEntity_l197290 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;
    u8 pad_0x248[0x280 - 0x248];
    void* field_0x280;
    u8 pad_0x288[0x2e8 - 0x288];
    void* timeline;
};

struct UnkBossRef_l197290 {
    u8 pad_0x0[0x10];
    UnkBossEntity_l197290* entity;
};

struct UnkTeamManager_l197290 {
    u8 pad_0x0[0x100];
    UnkBossRef_l197290* boss;
};

// The player's object at +0x200: called through its vtable slot at +0x3e0.
struct UnkPlayerPart_l197290;
struct UnkPlayerPartVtbl_l197290 {
    void* pad_0x0[0x3e0 / 8];
    void (*vf_0x3e0)(UnkPlayerPart_l197290* self);
};
struct UnkPlayerPart_l197290 {
    UnkPlayerPartVtbl_l197290* vtbl;
};

struct UnkPlayerView_l197290 {
    u8 pad_0x0[0x200];
    UnkPlayerPart_l197290* field_0x200;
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

static inline char* TeamManager() {
    char* team = g_unk_71726b2398;
    if (!team) {
        team = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(team);
        g_unk_71726b2398 = team;
    }
    return team;
}

template <const base::reflection::CClass* (*Class)()>
static inline bool IsKindOf(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), Class());
}

void fn_7101197290(UnkSceneManager_l197290* self, UnkScene_l197290* scene) {
    if (self->scene != scene) {
        if (scene)
            __atomic_fetch_add(&scene->ref_count, 1, __ATOMIC_SEQ_CST);
        if (UnkScene_l197290* old = self->scene) {
            __atomic_fetch_sub(&old->ref_count, 1, __ATOMIC_SEQ_CST);
            if (__atomic_load_n(&old->ref_count, __ATOMIC_SEQ_CST) == 0)
                old->Delete();
        }
        self->scene = scene;
    }

    fn_7100219c44(g_unk_7101d47300, 1);
    UnkHud_l197290* hud = reinterpret_cast<UnkHud_l197290*>(fn_7100deac84(g_unk_7101d47310)->field_0x2d0);
    hud->field_0x4a0 = 4;
    hud->field_0x4a4 = true;
    fn_71011cdc30(reinterpret_cast<UnkGuiDisplayObject*>(fn_7100deac84(g_unk_7101d47310)->field_0x2d0), false);
    fn_710021a09c(g_unk_7101d47300, self->scene->field_0x520);
    fn_7100df6c78(g_unk_7101d47310, 1.0f, 0.0f);

    fn_71011a710c(TeamManager());
    fn_7100e02984(g_unk_7101d47310);

    base::input::UnkRumbleManager* rumble = g_unk_7101d47348;
    if (!rumble) {
        rumble = static_cast<base::input::UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(rumble);
        g_unk_7101d47348 = rumble;
    }
    alignas(8) u32 channels = RumbleChannelsAll_l18cdfc();
    fn_7100074f94(rumble, &channels);
    self->field_0xb14 = false;

    UnkSphereList* list = fn_7100ac73b0();
    UnkSphereEntry_l197290** it = reinterpret_cast<UnkSphereEntry_l197290**>(list->data);
    for (UnkSphereEntry_l197290** end = it + list->count; it != end; ++it) {
        ReflectedObject* component = (*it)->component;
        ReflectedObject* checked = IsKindOf<fn_71010c23d0>(component) ? component : nullptr;
        if (UnkCinematic_l197290* cinematic = fn_710084d7f0(reinterpret_cast<UnkComponent_l197290*>(checked)->owner))
            cinematic->field_0x132f8 = false;
    }

    fn_7100dfef0c(g_unk_7101d47310);

    if (UnkBossRef_l197290* ref = reinterpret_cast<UnkTeamManager_l197290*>(TeamManager())->boss) {
        if (UnkBossEntity_l197290* boss = ref->entity) {
            ReflectedObject* ai = boss->ai;
            if (ai && IsKindOf<fn_71003ab524>(ai)) {
                ReflectedObject* char_class = reinterpret_cast<UnkBossAI_l197290*>(ai)->char_class;
                if (char_class && IsKindOf<fn_71004186ec>(char_class) &&
                    !reinterpret_cast<UnkCharClassBossAI_l197290*>(char_class)->field_0x50c) {
                    if (boss->field_0x280)
                        fn_710115649c(boss->field_0x280);
                    if (boss->timeline)
                        fn_7100a2bc3c(boss->timeline);
                }
            }
        }
    }

    fn_7100e010a0(g_unk_7101d47310, 1);
    if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
        UnkPlayerView_l197290* view = reinterpret_cast<UnkPlayerView_l197290*>(player);
        if (UnkPlayerPart_l197290* part = view->field_0x200)
            part->vtbl->vf_0x3e0(part);
        fn_7100d7adec(reinterpret_cast<UnkComponentOwner*>(player));
    }

    if (scene->field_0x500) {
        void* music = g_unk_71726bc560;
        if (!music) {
            music = AllocateObject(0xf18, 0x3f);
            fn_7100fd3804(music);
            g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
        }
        fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(2), UnkMaskOf<UnkMusicMaskTag>::All(), 0.8f);
    }

    for (UnkCallback_l197290 *cb = self->callbacks.data, *end = cb + self->callbacks.count; cb != end; ++cb)
        cb->fn(cb->object, scene, 0);
}
