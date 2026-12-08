// Unit 2726 (gui/scripts/msemenu_ingame.lua): leaves the in-game menu and revives the player.
// Names and layouts are placeholders.
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU315.h"
#include "game/UnkTU341.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::DeferredCallback;
using base::DeferredSet;

struct UnkAudioComponent_ovb0015;
struct UnkRush_b0195;
struct UnkMenu_l18a284;

void CAudioComponent_ClearSoundSlots(UnkAudioComponent_ovb0015* self, bool flag);
void fn_7100218b68(UnkRenderManager* manager, s32 mode);
void* fn_7100d8dff0(void* manager);
namespace callee { char* fn_71011a2d7c(u64); }
void fn_7100dcc110(UnkRush_b0195* self);
void fn_7100dff93c(UnkGameManager* manager);
void fn_7101189cdc(UnkMenu_l18a284* self);

struct UnkMenu_l18a284 {
    u8 pad_0x0[0x250];
    s32 field_0x250;
};

struct UnkLife_l18a284;
struct UnkLifeVtbl_l18a284 {
    const base::reflection::CType* (*GetType)(UnkLife_l18a284* self);
    u8 pad_0x8[0x130];
    void (*Revive)(UnkLife_l18a284* self);
    u8 pad_0x140[0x98];
    void (*Kill)(UnkLife_l18a284* self, f32 delay, bool flag);
};
struct UnkLife_l18a284 {
    UnkLifeVtbl_l18a284* vtbl;
};

struct UnkPlayer_l18a284 {
    u8 pad_0x0[0x1b8];
    UnkLife_l18a284* life;
    u8 pad_0x1c0[0xf8];
    UnkAudioComponent_ovb0015* audio;
};

struct UnkGame_l18a284 {
    u8 pad_0x0[0x178];
    bool field_0x178;
    u8 pad_0x179[0x48f];
    UnkGameManagerSub_0x608* field_0x608;
    u8 pad_0x610[0x24f8 - 0x610];
    DeferredSet<DeferredCallback<bool>> field_0x24f8;
};

struct UnkModes_l18a284 {
    u8 pad_0x0[0xb8];
    bool field_0xb8;
};

struct UnkEnvManager_l18a284 {
    u8 pad_0x0[0x458];
    bool field_0x458;
    bool field_0x459;
};

static inline UnkGame_l18a284* Game() {
    return reinterpret_cast<UnkGame_l18a284*>(g_unk_7101d47310);
}

static inline UnkPlayer_l18a284* Player() {
    return reinterpret_cast<UnkPlayer_l18a284*>(fn_7100dec788(g_unk_7101d47310));
}

// The environment manager, created on first use.
static inline UnkEnvManager_l18a284* EnvironmentManager() {
    void* manager = g_unk_7101d47368;
    if (!manager) {
        manager = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(manager);
        g_unk_7101d47368 = manager;
    }
    return static_cast<UnkEnvManager_l18a284*>(manager);
}

// The player's life component, or null when it is not one.
static inline UnkLife_l18a284* AsLife(UnkLife_l18a284* component) {
    return fn_710009d50c(component->vtbl->GetType(component), fn_7101161bb4()) ? component : nullptr;
}

void fn_710118a284(UnkMenu_l18a284* self) {
    fn_7100218a1c(g_unk_7101d47300, false);
    fn_7101189cdc(self);
    UnkPlayer_l18a284* player = Player();
    CAudioComponent_ClearSoundSlots(player->audio, true);
    fn_7100218b68(g_unk_7101d47300, self->field_0x250);
    if (Game()->field_0x178) {
        if (Game()->field_0x608)
            callee::fn_71011a2d7c(reinterpret_cast<u64>(Game()->field_0x608));
        fn_71002334fc(reinterpret_cast<UnkStruct_71002334fc*>(player), true);
        fn_7100d8dff0(EnvironmentManager());
        fn_7100d8e0a0(EnvironmentManager());
        EnvironmentManager()->field_0x458 = false;
        EnvironmentManager()->field_0x459 = false;
        UnkLife_l18a284* life = AsLife(player->life);
        life->vtbl->Revive(life);
        fn_7100000790("CurrentScenario.OnPlayerRevive", g_empty_text, false);
    } else {
        UnkModes_l18a284* modes = reinterpret_cast<UnkModes_l18a284*>(g_unk_71726bc570);
        if (modes->field_0xb8) {
            fn_7100dcc110(reinterpret_cast<UnkRush_b0195*>(modes));
        } else {
            fn_7100dff93c(g_unk_7101d47310);
            UnkLife_l18a284* life = AsLife(Player()->life);
            life->vtbl->Kill(life, 0.0f, true);
        }
    }
    bool arg = false;
    fn_71000303c0(&Game()->field_0x24f8, &arg);
}
