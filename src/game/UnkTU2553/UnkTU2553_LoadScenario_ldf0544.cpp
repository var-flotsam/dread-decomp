// CGameManager's unit: loads the scenario of the pending request: builds the scenario object, reads the files the
// request's mask asks for (script, collision, environment, navigation, field), places the player's sub-area,
// tells the scripts, fades in and quiets the sound. It gives up between steps once the load is cancelled.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/CVector.h"
#include "base/reflection.h"
#include "base/reflection/CEnumType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "base/UnkTimedCurve.h"
#include "game/CBlackboard.h"
#include "game/CBombGun.h"
#include "game/CBossAIComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CScenario.h"
#include "game/UnkAudioGroupMasks.h"
#include "game/UnkBreakablePart.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkCooldownManager_ldf2b68.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkModelManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSubAreaGuiCache.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2572.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2669.h"
#include "game/UnkTU315.h"
#include "game/UnkTU365.h"
#include "game/UnkTU39.h"
#include "game/UnkTU57.h"
#include "game/UnkTU99.h"
#include "game/UnkXformNode.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntDictionary;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkFxCache;
struct UnkScenarioScript_ovb0032;
struct UnkPlayerInfo_ovb0071;
struct UnkPlayerInfo_lf0bf10;
struct UnkComponentOwner;
struct UnkMgrReset_b189;
struct UnkRecord_ld8d154;
struct UnkEnvironmentVisuals_ovb56;
struct CSubAreaManager;
struct UnkSubArea;
struct UnkLoader_ecab20;
struct UnkStartPoint_l16c870;
struct UnkSpawned_l16c870;
struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkObjB_b189;
struct UnkMaskMgr_leece10;
struct UnkCamComp6_ovb5;
struct UnkSmDelayedOwner_b61;
struct UnkGameManagerFade;

void fn_71011a9e50(UnkFxCache* cache);
void fn_710119fe50(UnkScenarioScript_ovb0032* self, const char* a, const char* b);
void fn_7100219dbc(UnkRenderManager* manager, const CStrId* key, bool on);
extern CStrId g_unk_71727bee28 __attribute__((visibility("hidden")));
void fn_7100f0bc50(UnkPlayerInfo_ovb0071* self);
void fn_7100d7b300(UnkComponentOwner* self);
void fn_7100eecd08(UnkMgrReset_b189* self);
void fn_71011a224c(UnkGameManagerSub_0x608* self, const char* path);
void fn_7100d8d154(UnkRecord_ld8d154* self, const CRntString* path);
void fn_7100d8f0b4(UnkEnvironmentVisuals_ovb56* self);
char* fn_71011a21ec(char* p0, char* p1);
void fn_71011a2190(void* arg, const char* path);
void CSubAreaManager_LoadScenarioCollision(CSubAreaManager* self, const CRntString& scenario, const CStrId& name);
void fn_7100ee4400(char* p0, char* p1);
void fn_710119deb8(UnkSubAreaGuiCache* self);
void fn_7100eed904(char* p0);
void fn_7100ecab20(UnkLoader_ecab20* self, const CFilePathStrId* path);
void* fn_7100e0189c(void* start_point);
void fn_710116c870(UnkStartPoint_l16c870* self, UnkSpawned_l16c870* spawned);
void CSubAreaManager_SetCurrentSubArea(CSubAreaManager* self, UnkSubArea* area, bool force, bool flag);
char* fn_7100eebbb0(char* p0);
void fn_7100eecca0(void*, bool enable);
void fn_7100df6e04(UnkGameManager* self, void* level, void* scenario, void* start);
void fn_7100f0bf10(UnkPlayerInfo_lf0bf10* self);
void fn_7100e01978(UnkGameManager* self);
CStrId CEnumType_GetNameOfValue(const base::reflection::CEnumType* self, s32 value);
extern base::reflection::CType g_unk_71727be938;  // SLoadScenarioRequest::EMode's
void fn_7100eece10(UnkMaskMgr_leece10* self);
void fn_7100c9bfc4(char* p0, f32 f0);
char* fn_7100108064(char* p0);
bool fn_7100108054(char* p0);
char* fn_7100108048(char* p0, u32 p1);
void fn_7100df6688(UnkGameManagerFade* self);
base::reflection::ReflectedObject* fn_71009108f8(void* key);
void fn_71010e5da4(UnkCamComp6_ovb5* self, UnkCamCtrl_ovb5* ctrl, bool flag, bool a, bool b);
void fn_7100fdb8b8(UnkSmDelayedOwner_b61& self, void* a, void* b);

// A named object of the game manager's list: a mode, or a screen.
struct UnkNamed_ldf0544 {
    void* vtable;
    CRntString name;  // 0x8
    u8 pad_0x38[0x3];
    bool field_0x3b;
};
struct UnkNamedNode_ldf0544 {
    UnkNamed_ldf0544* value;
    UnkNamedNode_ldf0544* next;
};

// The class an entity was made from.
struct UnkCharClass_ldf0544 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x90];
    CStrId name;  // 0x98
};
static_assert(__builtin_offsetof(UnkCharClass_ldf0544, name) == 0x98, "layout");

struct UnkPlayer_ldf0544 {
    u8 pad_0x0[0x28];
    base::reflection::ReflectedObject* definition;
    u8 pad_0x30[0x8];
    Transform xform;  // 0x38
    u8 pad_0x94[0x2a0 - 0x38 - sizeof(Transform)];
    UnkCollisionContainer_b42* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkPlayer_ldf0544, collision) == 0x2a0, "layout");

// A counted reference to an entity.
struct UnkRef_ldf0544 {
    u8 pad_0x0[0x10];
    UnkPlayer_ldf0544* object;
};

// What a load reads (the request's mask).
enum UnkLoadPart_ldf0544 : u32 {
    kLoadModels = 1 << 0,
    kLoadScript = 1 << 1,
    kLoadCollision = 1 << 4,
    kLoadEnvironment = 1 << 6,
    kLoadSubAreas = 1 << 7,
    kLoadField = 1 << 9,
    kLoadNavigation = 1 << 12,
};

// The game manager's members the load uses.
struct UnkGameManagerLoad_ldf0544 {
    u8 pad_0x0[0x38];
    u8 player_info[0x478 - 0x38];
    UnkNamedNode_ldf0544* named;  // 0x478
    u8 pad_0x480[0x18];
    UnkNamed_ldf0544* mode;  // 0x498
    bool pending;            // 0x4a0: the request
    u8 pad_0x4a1[0x17];
    CRntString level;        // 0x4b8
    CRntString scenario;     // 0x4e8
    CRntString start_point;  // 0x518
    CStrId camera;           // 0x548
    u8 pad_0x550[0x24];
    u32 fade_kind;           // 0x574
    bool keep_resources;     // 0x578
    u8 pad_0x579[0x37];
    s32 load_mode;           // 0x5b0: SLoadScenarioRequest::EMode
    u32 parts;               // 0x5b4
    u8 pad_0x5b8[0x50];
    UnkGameManagerSub_0x608* scenario_object;  // 0x608
    u8 pad_0x610[0x10];
    CRntString root;      // 0x620
    UnkTimedCurve curve;  // 0x650
    u8 pad_0x69c[0x6a4 - 0x650 - sizeof(UnkTimedCurve)];
    f32 time_scale;  // 0x6a4
    u8 pad_0x6a8[0x968 - 0x6a8];
    CBlackboard blackboard;  // 0x968: its flag at +0xe8 is load_requested
    u8 pad_0xa58[0x1028 - 0xa58];
    char tint[0x18];  // 0x1028
    u8 fade[0x28];    // 0x1040
    u32 fade_state;   // 0x1068
    u8 pad_0x106c[0x4];
    f32 fade_delay;       // 0x1070
    f32 next_fade_delay;  // 0x1074
    u8 pad_0x1078[0x38];
    bool field_0x10b0;
    u8 pad_0x10b1[0x1aa8 - 0x10b1];
    bool cancelled;  // 0x1aa8
    u8 pad_0x1aa9[0x1e28 - 0x1aa9];
    UnkFlagWatchers_ldf2b68 cooldown_watchers;  // 0x1e28
    u8 pad_0x1ea8[0x2230 - 0x1e28 - sizeof(UnkFlagWatchers_ldf2b68)];
    CStrId area;           // 0x2230
    CStrId field_0x2238;
    u8 pad_0x2240[0x50];
    CRntDictionary<CStrId, UnkCamCtrl_ovb5*> cameras;  // 0x2290
    u8 pad_0x22d8[0x231c - 0x22d8];
    bool restore_volume;   // 0x231c
    bool volume_restored;  // 0x231d
    u8 pad_0x231e[0x2];
    f32 field_0x2320;
    f32 field_0x2324;
    u8 pad_0x2328[0x2441 - 0x2328];
    bool cooldown;  // 0x2441
    u8 pad_0x2442[0x2478 - 0x2442];
    UnkFlagWatchers_ldf2b68 field_0x2478;
    u8 pad_0x24f8[0x2998 - 0x2478 - sizeof(UnkFlagWatchers_ldf2b68)];
    UnkRef_ldf0544* first_player;   // 0x2998
    UnkRef_ldf0544* second_player;  // 0x29a0
    u8 pad_0x29a8[0x10];
    UnkRef_ldf0544* player;  // 0x29b8

    bool IsMode(const char* name) { return mode && CRntString_EqualsCString(&mode->name, name); }
};
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, mode) == 0x498, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, parts) == 0x5b4, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, scenario_object) == 0x608, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, time_scale) == 0x6a4, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, fade_delay) == 0x1070, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, cancelled) == 0x1aa8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, cooldown_watchers) == 0x1e28, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, cameras) == 0x2290, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, restore_volume) == 0x231c, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, cooldown) == 0x2441, "layout");
static_assert(__builtin_offsetof(UnkGameManagerLoad_ldf0544, player) == 0x29b8, "layout");

// The scenario's flag this function reads.
struct UnkScenarioState_ldf0544 {
    u8 pad_0x0[0x928];
    bool field_0x928;
};

// The scenario's parts registered under one sub-area.
struct UnkPartList_ldf0544 {
    UnkBreakablePart* data;
    u32 count;

    UnkBreakablePart* begin() { return data; }
    UnkBreakablePart* end() { return data + count; }
};

struct UnkTargetView_ldf0544 {
    u8 pad_0x0[0x10];
    void* object;
};

struct UnkCameraHolder_ldf0544;

// The sound system's tunable volumes.
struct UnkSoundTunable_ldf0544 {
    u8 pad_0x0[0x28];
    f32 field_0x28;
    f32 field_0x2c;
    u8 pad_0x30[0xc];
    f32 field_0x3c;
};

// The manager, created on first use.
template <u64 Size, class T, class C>
static inline T* Singleton(T*& instance, void (*ctor)(C*)) {
    if (!instance) {
        T* object = static_cast<T*>(AllocateObject(Size, 0x3f));
        ctor(reinterpret_cast<C*>(object));
        instance = object;
    }
    return instance;
}

static inline CSubAreaManager* SubAreaManager() {
    return reinterpret_cast<CSubAreaManager*>(Singleton<0xae8>(g_unk_7101d47360, fn_7100ee1f34));
}

static inline void* EnvironmentManager() {
    return Singleton<0x4c8>(g_unk_7101d47368, fn_7100d8ced8);
}

static inline void* MusicManager() {
    return Singleton<0xf18>(reinterpret_cast<void*&>(g_unk_71726bc560), fn_7100fd3804);
}

static inline UnkPlayer_ldf0544* RefObject(UnkRef_ldf0544* ref) {
    return ref ? ref->object : nullptr;
}

static inline const char* Text(const CRntString& string) {
    return string.data ? string.data : g_empty_text;
}

static inline const CRntString& IdText(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

static inline CRntString Concat(const CRntString& a, const CRntString& b) {
    return CRntString_Concat(&a, &b);
}
static inline CRntString Concat(const CRntString& a, const char* b) {
    return CRntString_ConcatCString(&a, b);
}

// The game manager's object of the given name.
static inline UnkNamed_ldf0544* FindNamed(UnkGameManager* manager, const CRntString& name) {
    for (UnkNamedNode_ldf0544* node = reinterpret_cast<UnkGameManagerLoad_ldf0544*>(manager)->named; node;
         node = node->next) {
        if (fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&node->value->name),
                          reinterpret_cast<const UnkCompared_0x30*>(&name)))
            return node->value;
    }
    return nullptr;
}

// Reads the flag `def` names in the blackboard section `section` into `out`, when the section exists.
static inline void ReadFlag(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def, bool* out) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710006d11c(s, &qid.id, out);
}

// `position` without its depth.
static inline void Flatten(base::math::CVector2D* out, const Vector3& position) {
    fn_710007b430(out, reinterpret_cast<const base::math::CVector3D*>(&position));
}

// Runs the time scale to `target` over `duration`, or sets it at once.
static inline void FadeTimeScale(UnkGameManagerLoad_ldf0544* self, f32 target, f32 duration) {
    fn_7100075f78(self->time_scale, target, duration, &self->curve, &g_empty_rnt_string);
    if (duration == 0.0f)
        self->time_scale = target;
    fn_7100df6688(reinterpret_cast<UnkGameManagerFade*>(self));
}

// The camera controller of the given name: a component's, or one the manager keeps.
static inline UnkCamCtrl_ovb5* FindCamera(UnkGameManagerLoad_ldf0544* self, const CStrId& id) {
    if (void* component = fn_71009108f8(const_cast<CStrId*>(&id)))
        return reinterpret_cast<UnkCamCtrl_ovb5*>(static_cast<u8(*)[0x30]>(component) + 1);
    UnkCamCtrl_ovb5** camera = self->cameras.Find(id);
    return camera ? *camera : nullptr;
}

// Switches to the camera of the given name; a name with a dot in it is a script function to call instead.
static inline void StartCamera(UnkGameManagerLoad_ldf0544* self, void* holder, const CStrId& id) {
    const StringPoolEntry* entry = id.data;
    const StringPoolEntry* none = &g_string_pool->empty;
    if (entry == none)
        return;
    const CRntString& name = IdText(id);
    if (id.data != none && CRntString_Contains(&name, ".")) {
        fn_7100000790(IdText(id).data, g_empty_text, false);
    } else if (UnkCamCtrl_ovb5* camera = FindCamera(self, id)) {
        fn_71010e5da4(static_cast<UnkCamComp6_ovb5*>(holder), camera, true, true, true);
    }
}

// What `part` was made for, or null.
static inline void* PartTarget(UnkBreakablePart* part) {
    auto* target = reinterpret_cast<UnkTargetView_ldf0544*>(*fn_71002a76a4(part));
    return target ? target->object : nullptr;
}

// A set of channels, handed over by value.
struct alignas(8) UnkChannels_ldf0544 {
    u32 bits;

    explicit UnkChannels_ldf0544(u32 bits) : bits(bits) {}
    UnkChannels_ldf0544(const UnkChannels_ldf0544& other) : bits(other.bits) {}
};

static inline void SetGroupsMuted(UnkSoundMgr* sounds, bool muted, UnkMask groups) {
    CSoundSystem_SetGroupsMuted(reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(sounds), muted, &groups.bits);
}

static inline void EnableSounds(UnkSoundMgr* sounds, bool enable, UnkChannels_ldf0544 channels) {
    fn_7100108464(reinterpret_cast<UnkSoundSystemMasks_ovb0074*>(sounds), enable, &channels.bits);
}

static inline void EnableRumble(base::input::UnkRumbleManager* rumble, bool enable, UnkChannels_ldf0544 channels) {
    fn_7100075020(reinterpret_cast<UnkTunableRumbleManager_b0068*>(rumble), enable, &channels.bits);
}

// The sound manager, for its volume ramps (an UnkRampTable, whose layout unit 99 has).
struct UnkSoundRamps_ldf0544 {
    void* vtable;
    u8 ramps[8];  // 0x8
};

static inline void SetVolume(UnkSoundMgr* sounds, s32 channel, f32 volume, f32 duration) {
    auto* ramps = reinterpret_cast<UnkSoundRamps_ldf0544*>(sounds)->ramps;
    fn_71000fbe1c(reinterpret_cast<UnkRampTable*>(ramps), channel, volume, duration);
}

static inline UnkCharClass_ldf0544* AsCharClass(base::reflection::ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71011abbd4())
               ? static_cast<UnkCharClass_ldf0544*>(object)
               : nullptr;
}

void fn_7100df0544(UnkGameManager* manager, const CFilePathStrId& resources) {
    auto* self = reinterpret_cast<UnkGameManagerLoad_ldf0544*>(manager);
    if (self->cancelled)
        return;

    bool in_game = self->IsMode("INGAME");
    bool in_tool = self->IsMode("EDITOR") || self->IsMode("VIEWER");
    bool in_main_menu = self->IsMode("MAINMENU");
    if (in_game)
        fn_71011a9e50(reinterpret_cast<UnkFxCache*>(Singleton<0x1e8>(g_unk_71726b0cd8, fn_71011a870c)));
    if (self->cancelled)
        return;

    self->blackboard.field_0xe8 = false;
    auto* script = static_cast<UnkScenarioScript_ovb0032*>(AllocateObject(0x930, 5));
    fn_710119fe50(script, self->level.data, self->scenario.data);
    self->scenario_object = reinterpret_cast<UnkGameManagerSub_0x608*>(script);
    if (self->cancelled)
        return;

    bool no_player = !self->player || !self->player->object;
    fn_7100219dbc(g_unk_7101d47300, &g_unk_71727bee28, no_player);
    fn_710109d0a0();
    if (self->cancelled)
        return;

    CRntString path = Concat(
        Concat(Concat(Concat(Concat(self->root, "maps/levels/"), self->level), "/"), self->scenario), "/");
    if ((self->parts & kLoadModels) && !self->keep_resources) {
        fn_71002198cc(g_unk_7101d47300, Text(self->root), Text(self->level), Text(self->scenario), 0, false);
        if (self->cancelled)
            return;
        fn_710109d0a0();
    }
    FadeTimeScale(self, 1.0f, 0.0f);
    if (self->cancelled)
        return;

    fn_7100f0bc50(reinterpret_cast<UnkPlayerInfo_ovb0071*>(self->player_info));
    UnkPlayer_ldf0544* player = RefObject(self->player);
    if (!player)
        player = RefObject(self->first_player);
    if (player)
        fn_7100d7b300(reinterpret_cast<UnkComponentOwner*>(player));
    bool had_player = player != nullptr;
    if (self->cancelled)
        return;

    if (UnkNamed_ldf0544* in_game_mode = FindNamed(g_unk_7101d47310, "INGAME"))
        in_game_mode->field_0x3b = false;

    self->cooldown = false;
    bool finished = false;
    CBlackboard* blackboard = &self->blackboard;
    ReadFlag(blackboard, GameManagerIdTable().field_0x1148, g_unk_7172759278, &finished);
    if (!finished) {
        ReadFlag(blackboard, GameManagerIdTable().field_0x1148, g_unk_7172759238, &self->cooldown);
        fn_71000303c0(&self->cooldown_watchers, &self->cooldown);
    }
    fn_7100eecd08(reinterpret_cast<UnkMgrReset_b189*>(SubAreaManager()));

    bool script_loaded = false;
    if (self->parts & kLoadScript) {
        CRntString file = Concat(Concat(path, self->scenario), ".lua");
        script_loaded = fn_710109dd6c(Singleton<0x88>(g_unk_71727bed90, fn_710109d810), &file,
                                      reinterpret_cast<UnkUnit2669Str*>(&self->scenario), false, false) &&
                        fn_7100000790("Scenario.SetCurrentScenario", "s", Text(self->scenario));
        if (self->cancelled)
            return;
        fn_710109d0a0();
    }
    if ((in_game || in_tool || in_main_menu) && (self->parts & kLoadCollision)) {
        CRntString file = Concat(Concat(path, self->scenario), ".bmscd");
        fn_71011a224c(self->scenario_object, file.data);
        if (self->cancelled)
            return;
        fn_710109d0a0();
    }
    if (self->parts & kLoadEnvironment) {
        fn_7100d8d154(static_cast<UnkRecord_ld8d154*>(EnvironmentManager()), &static_cast<const CRntString&>(Concat(path, self->scenario)));
        if (self->cancelled)
            return;
        fn_710109d0a0();
    }
    if (self->load_mode != 2)
        fn_7100d8f0b4(static_cast<UnkEnvironmentVisuals_ovb56*>(EnvironmentManager()));
    if (self->parts & kLoadNavigation) {
        CRntString file = Concat(Concat(path, self->scenario), ".bmsnav");
        fn_71011a21ec(reinterpret_cast<char*>(self->scenario_object), const_cast<char*>(file.data));
        if (self->cancelled)
            return;
        fn_710109d0a0();
    }
    if (self->parts & kLoadField) {
        CRntString file = Concat(Concat(path, self->scenario), ".brfld");
        fn_71011a2190(self->scenario_object, file.data);
        if (self->cancelled)
            return;
        fn_710109d0a0();
    }

    CSubAreaManager* sub_areas = SubAreaManager();
    if (self->parts & kLoadSubAreas) {
        CSubAreaManager_LoadScenarioCollision(sub_areas, self->level, CStrId(self->scenario, true));
        if (self->cancelled)
            return;
        fn_710109d0a0();
    }
    fn_7100ee4400(reinterpret_cast<char*>(sub_areas), reinterpret_cast<char*>(blackboard));
    if (self->cancelled)
        return;
    fn_710109d0a0();
    fn_710119deb8(Singleton<0x48>(g_unk_71727254f8, fn_710119d484));
    fn_710109d0a0();

    if (!had_player)
        player = RefObject(self->player);
    // (the answer is not used)
    if (self->mode)
        StringBuffer_Differs(reinterpret_cast<char*>(&self->mode->name), "CREDITS");
    fn_7100eed904(reinterpret_cast<char*>(sub_areas));
    fn_7100eed904(reinterpret_cast<char*>(SubAreaManager()));
    if (!self->keep_resources)
        fn_7100ecab20(reinterpret_cast<UnkLoader_ecab20*>(Singleton<0xd8>(g_unk_71727bed88, fn_7100eca4ec)),
                      &resources);

    bool skip_start = in_tool || !player;
    if (!skip_start) {
        void* start = fn_7100e01680(reinterpret_cast<UnkObj_7100e01680*>(manager));
        if (void* point = fn_7100e0189c(start)) {
            fn_710116c870(static_cast<UnkStartPoint_l16c870*>(point), reinterpret_cast<UnkSpawned_l16c870*>(player));
            if (player->collision)
                fn_7100861710(player->collision, true);
        }
        auto* areas_manager = reinterpret_cast<UnkObjMgrB_b189*>(SubAreaManager());
        CRntVector<UnkSubArea*> areas(0xf);
        base::math::CVector2D position;
        Flatten(&position, player->xform.GetTranslation());
        if (fn_7100ee2bd8(areas_manager, reinterpret_cast<CRntVector<UnkRecB_b189*>*>(&areas), &position, 4, nullptr)) {
            // The sub-area among those at the player's position that has a part made for `start`.
            for (UnkSubArea* area : areas) {
                UnkSubArea* found = nullptr;
                {
                    CStrId id(*fn_7100fac818(area, 4));
                    auto* parts = static_cast<UnkPartList_ldf0544*>(
                        fn_71011a3234(reinterpret_cast<UnkScenarioLayer_ovb0032*>(self->scenario_object), 0,
                                      reinterpret_cast<UnkScenarioKey_ovb0032* const*>(&id)));
                    bool done = false;
                    for (UnkBreakablePart *part = parts->begin(), *end = parts->end(); part != end; ++part) {
                        if (PartTarget(part) == start) {
                            found = area;
                            done = true;
                        }
                        if (done)
                            break;
                    }
                }
                if (found) {
                    CSubAreaManager_SetCurrentSubArea(SubAreaManager(), found, true, false);
                    break;
                }
            }
        }
        areas.Free();
    }
    fn_7100eebbb0(reinterpret_cast<char*>(SubAreaManager()));
    fn_7100eecca0(SubAreaManager(), true);
    fn_7100df6e04(manager, &self->level, &self->scenario, &self->start_point);

    if (script_loaded) {
        if (self->load_mode == 1) {
            fn_7100000790("ScenarioMenu.InitScenarioMenuGameBlackboard", "s", Text(self->scenario));
            UnkPlayer_ldf0544* current = RefObject(self->player);
            UnkPlayer_ldf0544* other = current == RefObject(self->first_player) ? RefObject(self->second_player)
                                                                                : RefObject(self->first_player);
            if (current)
                fn_7100d7b238(reinterpret_cast<UnkEntityGuarded*>(current), blackboard);
            if (other)
                fn_7100d7b238(reinterpret_cast<UnkEntityGuarded*>(other), blackboard);
            fn_7100f0bf10(reinterpret_cast<UnkPlayerInfo_lf0bf10*>(self->player_info));
            bool ready = true;
            fn_71000303c0(&self->field_0x2478, &ready);
        }
        if (!in_tool) {
            fn_7100e01978(manager);
            fn_7100000790("Scenario.InitScenario", "ssss", Text(self->level), Text(self->scenario),
                          Text(self->start_point),
                          CEnumType_GetNameOfValue(static_cast<const base::reflection::CEnumType*>(&g_unk_71727be938),
                                                   self->load_mode)
                              .Text());
        }
    }
    if (self->cancelled)
        return;
    fn_710109d0a0();
    fn_7100eece10(reinterpret_cast<UnkMaskMgr_leece10*>(SubAreaManager()));

    switch (self->fade_kind) {
    case 1: {
        f32 delay = self->next_fade_delay;
        if (delay > 0.0f)
            self->next_fade_delay = -1.0f;
        else
            delay = self->fade_delay;
        self->field_0x10b0 = true;
        if (!fn_7101053a98(self->fade) || self->fade_state == 1) {
            void* start = fn_7100e01680(reinterpret_cast<UnkObj_7100e01680*>(g_unk_7101d47310));
            if (!start || !fn_71006eb114(start)) {
                Vector3 black(0.0f, 0.0f, 0.0f);
                fn_7101053c14(self->fade, delay, 1.0f, reinterpret_cast<const base::math::CVector3D*>(&black), 1.0f);
            }
        }
        break;
    }
    case 2:
        fn_7100c9bfc4(self->tint, 1.0f);
        break;
    }

    fn_7100fd7af8(MusicManager(), 1.0f, 0.2f);
    self->restore_volume = false;
    self->field_0x2320 = 1.0f;
    self->field_0x2324 = 1.0f;
    self->volume_restored = false;
    SetGroupsMuted(g_unk_7101d4d820, false, UnkMutedAll_ldd6328());
    EnableSounds(g_unk_7101d4d820, false, UnkChannels_ldf0544(1));
    fn_7100108b34(g_unk_7101d4d820, 0, false, 0.2f);
    fn_7100108064(reinterpret_cast<char*>(g_unk_7101d4d820));
    auto* volumes = reinterpret_cast<UnkSoundTunable_ldf0544*>(&g_tunable_sound_system_atk);
    SetVolume(g_unk_7101d4d820, 5, volumes->field_0x3c, 0.3f);
    SetVolume(g_unk_7101d4d820, 1, volumes->field_0x2c, 0.3f);
    SetVolume(g_unk_7101d4d820, 0, volumes->field_0x28, 0.3f);
    EnableRumble(Singleton<0x2210>(g_unk_7101d47348, fn_71000733e4), false, UnkChannels_ldf0544(9));
    if (self->cancelled)
        return;
    fn_710109d0a0();
    self->pending = false;
    fn_7100de6ee8(manager);
    if (self->cancelled)
        return;
    fn_71002191a4(g_unk_7101d47300, 0);
    if (self->cancelled)
        return;
    fn_7100089894(Singleton<0x1348>(g_unk_7101d4d828, fn_71000893a8));

    if (self->camera.data != &g_string_pool->empty) {
        UnkGameManagerTarget* target = fn_7100decab0(manager);
        if (void* holder = target ? target->field_0x248 : nullptr)
            StartCamera(self, holder, self->camera);
    }
    if (self->cancelled)
        return;

    self->area = CStrId::Empty();
    self->field_0x2238 = CStrId::Empty();
    if (player && self->scenario_object &&
        reinterpret_cast<UnkScenarioState_ldf0544*>(self->scenario_object)->field_0x928) {
        auto* music = static_cast<UnkSmDelayedOwner_b61*>(MusicManager());
        CRntString character(AsCharClass(player->definition)->name.Text());
        CRntString scenario(Text(self->scenario));
        fn_7100fdb8b8(*music, &character, &scenario);
    }
    if (!fn_7100108054(reinterpret_cast<char*>(g_unk_7101d4d820)))
        fn_7100108048(reinterpret_cast<char*>(g_unk_7101d4d820), 1);
}
