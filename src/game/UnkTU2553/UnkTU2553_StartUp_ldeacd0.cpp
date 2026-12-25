// CGameManager's unit: the game manager's start-up. It creates the managers it needs that don't exist yet and
// runs their set-up, registers its seven modes, loads the system scripts, and builds the minimap manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkLinkedList.h"
#include "base/UnkTimedCurve.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/tunable/CTunableManager.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/CInputComponent.h"
#include "game/CLiquidSimulationComponent.h"
#include "game/CPlaythrough.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/GUI/CLoadCheckPointButton.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2530.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2559.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2572.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2669.h"
#include "game/UnkTU2732.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU2768.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CStrId;

// The managers' and modes' constructors and set-up steps.
struct UnkTunableObjects_b0235;
struct UnkPropertyIndex_lae0f8c;
struct UnkObserverSetUp_ovb0055;
struct UnkAIRecord_A6_b68;
struct UnkCutsceneManagerCtor;
struct UnkRushSurvival_ldb7b6c;
struct UnkBossRush;
struct UnkIngameMenu_l1868fc;
struct UnkMainMenu_l1902d4;
struct UnkCreditsCtor_ovb0070;
struct UnkRewardsMode_b0242;
struct UnkBossRushRewards;
struct UnkMusicTrigger;
struct UnkMinimapManager;
struct UnkMinimapManager_le8d8c4;
struct UnkDropManager_e222a0;
struct UnkMinimapSettings_ldeacd0;

void fn_7100d92158();
void fn_7100d93e58();
char* fn_7100ec660c(char* p0);
void fn_710119ca8c(UnkLanguage* self);
void fn_710013ac6c(UnkTunableObjects_b0235* self, bool read_file, bool reset, bool read_second_file);
void fn_7100ae0f8c(UnkPropertyIndex_lae0f8c* self);
char* fn_710119307c();
void fn_71002f6620();
void fn_7100ca6ba0(UnkObserverSetUp_ovb0055* self);
char* fn_710120386c(char* p0);
u32 fn_71011a6b0c(char* p0);
u32 fn_7100ddb6e4(char* p0);
bool fn_7100da8a10(UnkManager_71726af468* self);
void fn_7100dac280(UnkAIRecord_A6_b68* self);
void fn_7100e222a0(UnkDropManager_e222a0* self);
char* fn_7100da20f0(char* p0);
void fn_7100de917c(UnkGameManager* self);
void fn_7101196284(UnkCutsceneManagerCtor* self);
void fn_7100db7b6c(UnkRushSurvival_ldb7b6c* self);
void fn_7100db8dec(UnkBossRush* self);
char* fn_7101061fa0(char* p0);
void fn_71011868fc(UnkIngameMenu_l1868fc* self);
void fn_71011902d4(UnkMainMenu_l1902d4* self);
void CCreditsMode_Construct(UnkCreditsCtor_ovb0070* self);
void fn_7100f1641c(UnkRewardsMode_b0242* object);
void fn_7100b91030(UnkBossRushRewards* self);
void fn_7100da603c(char* p0);
void fn_7100f13318(UnkMusicTrigger* object);
void fn_7100e8c114(UnkMinimapManager* self);
char* fn_7100e8c0ac(char* p0);
void fn_7100e8d8c4(UnkMinimapManager_le8d8c4* self, const UnkMinimapSettings_ldeacd0* settings);
char* fn_7100e17d10(char* p0);
char* fn_71002199b8(char* p0, char* p1);
char* fn_71002199d0(char* p0, char* p1);
__attribute__((visibility("hidden"))) char* fn_7100deb770();
__attribute__((visibility("hidden"))) u32 fn_7100deb7a0();

// The indexes fn_7100ae0f8c fills, created here.
struct UnkPropertyIndex_ldeacd0 {
    char* vtable = g_unk_7101aa9aa0 + 0x10;
    CRntSmallDictionary<CStrId, void*> groups{2};  // 0x8
    u32 checksum;                                  // 0x30
    CRntSmallDictionary<CStrId, void*> second{2};  // 0x38
};
static_assert(sizeof(UnkPropertyIndex_ldeacd0) == 0x60, "UnkPropertyIndex_ldeacd0 layout");

struct UnkModeObject_ldeacd0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
};

struct UnkModeNode_ldeacd0 {
    UnkModeObject_ldeacd0* mode;
    UnkModeNode_ldeacd0* next;
};

struct UnkOrigin_ldeacd0 {
    f32 x, y, z;
    UnkOrigin_ldeacd0() : x(0.0f), y(0.0f), z(0.0f) {}
};

// What the minimap is set up with; its constructor function fills in the defaults.
struct UnkMinimapSettings_ldeacd0 {
    f32 values[13];
    bool flag;

    UnkMinimapSettings_ldeacd0() { fn_7100e8c0ac(reinterpret_cast<char*>(this)); }
};
static_assert(sizeof(UnkMinimapSettings_ldeacd0) == 0x38, "UnkMinimapSettings_ldeacd0 layout");

// The game manager's members this function sets up.
struct UnkGameManagerStartUp_ldeacd0 {
    u8 pad_0x0[0x470];
    base::UnkLinkedList<UnkModeNode_ldeacd0> modes;  // 0x470
    u8 pad_0x498[0x650 - 0x498];
    UnkTimedCurve curve;  // 0x650
    u8 pad_0x69c[0x6a4 - 0x650 - sizeof(UnkTimedCurve)];
    f32 value;  // 0x6a4
    u8 pad_0x6a8[0x1040 - 0x6a8];
    u8 fade[0x68];        // 0x1040
    void* field_0x10a8;
    u8 pad_0x10b0[0x8];
    u8 items[0xa40];      // 0x10b8
    UnkObserverSetUp_ovb0055* field_0x1af8;
    u8 pad_0x1b00[0x2228 - 0x1b00];
    UnkModeObject_ldeacd0* minimap;  // 0x2228

    // Adds a mode to the list and starts it.
    void AddMode(UnkModeObject_ldeacd0* mode) {
        PushMode(mode);
        mode->vf_0x38();
    }
    void PushMode(UnkModeObject_ldeacd0* mode) {
        auto* node = static_cast<UnkModeNode_ldeacd0*>(
            modes.allocator->Allocate(sizeof(UnkModeNode_ldeacd0), 8, modes.flags));
        if (!node)
            return;
        node->mode = mode;
        node->next = nullptr;
        modes.PushBackTailFirst(node);
    }
    // Takes the minimap manager over, dropping the old one.
    void SetMinimap(UnkModeObject_ldeacd0* object) {
        UnkModeObject_ldeacd0* old = minimap;
        minimap = object;
        if (old)
            old->vf_0x38();
    }
};
static_assert(__builtin_offsetof(UnkGameManagerStartUp_ldeacd0, value) == 0x6a4, "layout");
static_assert(__builtin_offsetof(UnkGameManagerStartUp_ldeacd0, field_0x10a8) == 0x10a8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerStartUp_ldeacd0, field_0x1af8) == 0x1af8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerStartUp_ldeacd0, minimap) == 0x2228, "layout");

// Storage from the default allocator, built by a constructor function.
template <class R, class C>
static inline void* Create(u64 size, u32 flags, R (*ctor)(C*)) {
    void* object = AllocateObject(size, flags);
    ctor(static_cast<C*>(object));
    return object;
}

static inline void ConstructPropertyIndex(void* object) {
    new (object) UnkPropertyIndex_ldeacd0();
}

// The manager, created on first use.
template <class T, class R, class C>
static inline T* Singleton(T*& instance, u64 size, u32 flags, R (*ctor)(C*)) {
    if (!instance)
        instance = static_cast<T*>(Create(size, flags, ctor));
    return instance;
}

template <class R, class C>
static inline UnkModeObject_ldeacd0* CreateMode(u64 size, R (*ctor)(C*)) {
    return static_cast<UnkModeObject_ldeacd0*>(Create(size, 5, ctor));
}

static inline UnkScriptManager_ovb0085* Scripts() {
    return Singleton(g_unk_71727bed90, 0x88, 0x3f, fn_710109d810);
}

static inline void LoadScript(UnkScriptManager_ovb0085* scripts, const CRntString& path, const CRntString& name) {
    fn_710109dd6c(scripts, const_cast<CRntString*>(&path),
                  reinterpret_cast<UnkUnit2669Str*>(const_cast<CRntString*>(&name)), false, true);
}

void fn_7100deacd0(UnkGameManager* manager) {
    auto* self = reinterpret_cast<UnkGameManagerStartUp_ldeacd0*>(manager);

    fn_7100d92158();
    fn_7100d93e58();
    Singleton(g_unk_71727bed88, 0xd8, 0x3f, fn_7100eca4ec);
    Singleton(g_unk_71726bc558, 0x10, 0x3f, fn_7100ec65fc);
    fn_7100ec660c(reinterpret_cast<char*>(Singleton(g_unk_71726bc558, 0x10, 0x3f, fn_7100ec65fc)));
    fn_710119ca8c(Singleton(g_unk_7101d47358, 0x2068, 0x3f, fn_710119c020));
    fn_710013ac6c(reinterpret_cast<UnkTunableObjects_b0235*>(base::tunable::TunableManager()), true, true, true);
    fn_7100ae0f8c(static_cast<UnkPropertyIndex_lae0f8c*>(
        Singleton(g_unk_71726ad550, sizeof(UnkPropertyIndex_ldeacd0), 0x3f, ConstructPropertyIndex)));
    fn_710119307c();
    fn_71002f6620();
    fn_7100ca6ba0(self->field_0x1af8);
    fn_710120386c(reinterpret_cast<char*>(Singleton(g_unk_7101d47308, 0x2b8, 0x3f, fn_710120320c)));
    fn_71011a6b0c(Singleton(g_unk_71726b2398, 0x108, 0x3f, fn_71011a664c));
    fn_7100ddb6e4(reinterpret_cast<char*>(Singleton(g_unk_71726bee10, 0x4, 0x3f, fn_7100ddb6dc)));
    fn_7100da8a10(Singleton(g_unk_71726af468, 0x2610, 0x3f, fn_7100da7e2c));
    Singleton(g_unk_71726af0a8, 0x140, 5, fn_7100dac280);
    fn_7100e222a0(reinterpret_cast<UnkDropManager_e222a0*>(
        Singleton(g_unk_71726eb3e8, 0xa0f8, 0x3f, fn_7100e211cc)));
    fn_7100da20f0(static_cast<char*>(Singleton(g_unk_71727344a8, 0x830, 0x3f, fn_7100da201c)));
    fn_7100de917c(manager);

    fn_7100075f78(self->value, self->value, 0.0f, &self->curve, &g_empty_rnt_string);

    Singleton(g_unk_7101d47330, 0xb48, 5, fn_7101196284);
    fn_7100db8dec(reinterpret_cast<UnkBossRush*>(Singleton(g_unk_71726bc570, 0x13f0, 5, fn_7100db7b6c)));

    {
        UnkOrigin_ldeacd0 black;
        fn_7101053850(self->fade, reinterpret_cast<const UnkVec_710048a194*>(&black), true, 0.0f, 1.0f);
    }
    self->field_0x10a8 = Create(0x8, 5, fn_7101061fa0);

    self->AddMode(CreateMode(0x2c0, fn_71011868fc));
    self->AddMode(CreateMode(0x450, fn_71011902d4));
    self->AddMode(CreateMode(0xa88, CCreditsMode_Construct));
    self->AddMode(CreateMode(0xa50, fn_7100f1641c));
    self->AddMode(CreateMode(0x558, fn_7100b91030));
    self->AddMode(CreateMode(0xa8, fn_7100da603c));
    self->AddMode(CreateMode(0x260, fn_7100f13318));

    LoadScript(Scripts(), "system/scripts/init.lua", "Init");
    LoadScript(Scripts(), "system/scripts/scenario.lua", "Scenario");
    LoadScript(Scripts(), "system/scripts/camerafxpresets.lua", "CameraFXPresets");
    LoadScript(Scripts(), "system/scripts/cutscenes.lua", "Cutscenes");
    LoadScript(Scripts(), "system/scripts/enemies.lua", "Enemies");
    LoadScript(Scripts(), "system/scripts/sound.lua", "Sound");

    fn_710119ba7c(static_cast<UnkItemList*>(Singleton(g_unk_7172729910, 0x2208, 0x3f, fn_710119aee8)),
                  reinterpret_cast<UnkListedItem_710119ba7c*>(self->items));

    void* minimap = operator new(0xd64760);
    fn_7100e8c114(static_cast<UnkMinimapManager*>(minimap));
    self->SetMinimap(static_cast<UnkModeObject_ldeacd0*>(minimap));
    UnkMinimapSettings_ldeacd0 settings;
    fn_7100e8d8c4(reinterpret_cast<UnkMinimapManager_le8d8c4*>(self->minimap), &settings);

    Singleton(g_unk_7172763578, 0x28, 0x3f, fn_7100e17cc8);
    fn_7100e17d10(reinterpret_cast<char*>(Singleton(g_unk_7172763578, 0x28, 0x3f, fn_7100e17cc8)));

    fn_71002199b8(reinterpret_cast<char*>(g_unk_7101d47300), reinterpret_cast<char*>(fn_7100deb770));
    fn_71002199d0(reinterpret_cast<char*>(g_unk_7101d47300), reinterpret_cast<char*>(fn_7100deb7a0));
}
