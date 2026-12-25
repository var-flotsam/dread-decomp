// CPlayerLifeComponent's unit (tools/tu_map.py unit 2716): the player's death. It ends what the player was doing, plays
// the death action, runs the death scripts, opens the game over screen and reports to the board what the player died
// against (an Emmy, a Central Unit, a boss or neither).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CActorComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CGrabComponent.h"
#include "game/CGunComponent.h"
#include "game/CLifeComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/GUI/CLoadCheckPointButton.h"
#include "game/UnkActionSend.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkResolvedLink.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2559.h"
#include "game/UnkTU2569.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU57.h"
#include "game/UnkTU695.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

// The report's keys: how the player died, whether the Emmy was busy, the enemy, the scenario; and the report's ids.
extern CStrId g_unk_7172a0a1b0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a0a1b8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a0a1c0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a0a1c8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a0a1d0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a0a1d8 __attribute__((visibility("hidden")));

struct UnkCentralUnitAI_b67a2;
struct UnkCounters2571;
struct UnkIdHolder_ovb0245;
struct UnkIngameMenu_l18b488;
f32 fn_7100dfd164(char* p0);
char* fn_710083eea0(char* p0);
s64 fn_71003af37c(UnkBossAIComponent* component, CStrId id, bool any);
s64 fn_71004057d8(UnkCentralUnitAI_b67a2* self, const CStrId* id);
s64 fn_7100ec4ef8(void* self, UnkIdHolder_ovb0245* key);
void fn_7100ec6a24(UnkCounters2571* self, u32 index, u32 amount);
void fn_710118b488(UnkIngameMenu_l18b488* self, bool revive);

// Calls the virtual function at `Offset` of an object's table.
template <class R, u32 Offset, class... Args>
static inline R CallVirtual(void* object, Args... args) {
    using Fn = R (*)(void*, Args...);
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[Offset / 8])(object, args...);
}

struct UnkMovement_l167e58 {
    u8 pad_0x0[0x18b0];
    bool field_0x18b0;
};

// An actor: the player, or the one a unit or a boss belongs to.
struct UnkActor_l167e58 {
    u8 pad_0x0[0x30];
    CStrId name;                 // 0x30
    base::math::Matrix44 matrix;  // 0x38
    u8 pad_0x78[0x200 - 0x78];
    UnkMovement_l167e58* movement;  // 0x200
    u8 pad_0x208[0x18];
    void* animation;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x18];
    UnkGrabComponent_ovb0057* grab;  // 0x260
    u8 pad_0x268[0x40];
    char* gun;  // 0x2a8
};
static_assert(__builtin_offsetof(UnkActor_l167e58, movement) == 0x200, "layout");
static_assert(__builtin_offsetof(UnkActor_l167e58, gun) == 0x2a8, "layout");

// A weak handle to an object.
template <typename T>
struct UnkHandle_l167e58 {
    u8 pad_0x0[0x10];
    T* target;
};
template <typename T>
static inline T* Target(UnkHandle_l167e58<T>* handle) {
    return handle ? handle->target : nullptr;
}

// What killed the player.
struct UnkDeathInfo_l167e58 {
    u8 pad_0x0[0x8];
    UnkHandle_l167e58<void>* source;  // 0x8
    u8 pad_0x10[0x38];
    bool silent;  // 0x48
    u8 pad_0x49[0xa8 - 0x49];
    CStrId action;  // 0xa8
};
static_assert(__builtin_offsetof(UnkDeathInfo_l167e58, action) == 0xa8, "layout");

struct UnkPlayerLife_l167e58 {
    u8 pad_0x0[0x30];
    UnkActor_l167e58* actor;  // 0x30
    u8 pad_0x38[0x2c];
    bool field_0x64;
    u8 pad_0x65[0x334 - 0x65];
    f32 field_0x334;
    f32 field_0x338;
    u8 pad_0x33c[0x4];
    u64 field_0x340;
    bool field_0x348;
    u8 pad_0x349[0x458 - 0x349];
    void* char_class;  // 0x458
    u8 pad_0x460[0x519 - 0x460];
    bool field_0x519;

    // The death action of the player's class.
    const CStrId& DeathAction() { return *CallVirtual<const CStrId*, 0x40>(char_class, actor); }
};
static_assert(__builtin_offsetof(UnkPlayerLife_l167e58, field_0x348) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkPlayerLife_l167e58, field_0x519) == 0x519, "layout");

struct UnkGameManager_l167e58 {
    u8 pad_0x0[0x178];
    bool field_0x178;
    u8 pad_0x179[0x73c - 0x179];
    f32 field_0x73c;
    u8 pad_0x740[0x29a0 - 0x740];
    UnkHandle_l167e58<UnkActor_l167e58>* player;  // 0x29a0
};
static_assert(__builtin_offsetof(UnkGameManager_l167e58, player) == 0x29a0, "layout");

struct UnkTeamManager_l167e58 {
    u8 pad_0x0[0x100];
    UnkHandle_l167e58<UnkActor_l167e58>* boss;  // 0x100
};

struct UnkCentralUnitDef_l167e58 {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkCentralUnit_l167e58 {
    u8 pad_0x0[0x40];
    UnkCentralUnitDef_l167e58* def;  // 0x40
    u8 pad_0x48[0x438 - 0x48];
    UnkResolvedLink<UnkActor_l167e58> owner;  // 0x438
};
static_assert(__builtin_offsetof(UnkCentralUnit_l167e58, owner.handle) == 0x470, "layout");

// The live central units, and the live actors' components.
template <typename T>
struct UnkHandleList_l167e58 {
    UnkHandle_l167e58<T>** data;
    u32 count;

    UnkHandle_l167e58<T>** begin() const { return data; }
    UnkHandle_l167e58<T>** end() const { return data + count; }
};

struct UnkEmmyAI_l167e58 : ReflectedObject {
    u8 pad_0x8[0x27720 - 0x8];
    bool field_0x27720;
};

struct UnkReportBoard_l167e58 {
    CRntVector<UnkRecord_7101147868> records{0xf};
    bool flag_0x28 = true;
};

// A string that starts empty.
struct UnkText_l167e58 {
    u64 storage[sizeof(CRntString) / sizeof(u64)];

    UnkText_l167e58() { fn_710007e6c4(this); }
    ~UnkText_l167e58() { CRntString_Destroy(Str()); }
    CRntString* Str() { return reinterpret_cast<CRntString*>(this); }
    // Takes the id's text, counting the read.
    void Assign(const CStrId& id) {
        ++id.data->reads;
        CRntString_Assign(Str(), &id.data->String());
    }
    bool IsEmpty() { return !Str()->data || !Str()->data[0]; }
};

static inline UnkGameManager_l167e58* GameManager() {
    return reinterpret_cast<UnkGameManager_l167e58*>(g_unk_7101d47310);
}

// A sound's id, passed by value through memory.
struct UnkSoundId_l167e58 {
    u32 id;
    UnkSoundId_l167e58(u32 value) : id(value) {}
    UnkSoundId_l167e58(const UnkSoundId_l167e58& other) : id(other.id) {}
};

static inline void FadeSound(UnkSoundMgr* manager, UnkSoundId_l167e58 sound, f32 time) {
    fn_710010825c(manager, &sound.id, time);
}

// An action's id, passed by value through memory as the flag sets are.
struct UnkActionKey_l167e58 {
    u64 value;
    UnkActionKey_l167e58(const CRntString& name) { fn_7100066630(&value, &name); }
    UnkActionKey_l167e58(const UnkActionKey_l167e58& other) : value(other.value) {}
};

// UnkSendAction (game/UnkActionSend.h) with the id still in its own type.
static inline void SendAction(void* target, UnkActionKey_l167e58 id, u64 track, UnkFlags_7101176ea8 flags,
                              UnkFlags_7101176ea8 layers) {
    CAnimationComponent_SendActionToTrack(
        target, id.value, track, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&flags),
        &g_action_blend_time_default, &g_anim_time_ref_start,
        reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

// ---- the singletons, created on first use ----

static inline UnkCounters2571* Counters() {
    u8* counters = g_unk_71726bc558;
    if (!counters) {
        counters = static_cast<u8*>(AllocateObject(0x10, 0x3f));
        fn_7100ec65fc(counters);
        g_unk_71726bc558 = counters;
    }
    return reinterpret_cast<UnkCounters2571*>(counters);
}

static inline void* Board() {
    UnkSettings_b0158* board = g_unk_71726bc568;
    if (!board) {
        board = reinterpret_cast<UnkSettings_b0158*>(new (AllocateObject(0x30, 0x3f)) UnkReportBoard_l167e58());
        g_unk_71726bc568 = board;
    }
    return board;
}

static inline UnkTeamManager_l167e58* TeamManager() {
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    return reinterpret_cast<UnkTeamManager_l167e58*>(manager);
}

// The AI manager's set of boss actors.
static inline char* Bosses() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return reinterpret_cast<char*>(manager->pad_0x138 + (0x228 - 0x138));
}

static inline UnkLoadCheckPointSingleton_ovb0118* CheckPoints() {
    UnkLoadCheckPointSingleton_ovb0118* singleton = g_unk_7172763578;
    if (!singleton) {
        singleton = static_cast<UnkLoadCheckPointSingleton_ovb0118*>(AllocateObject(0x28, 0x3f));
        fn_7100e17cc8(singleton);
        g_unk_7172763578 = singleton;
    }
    return singleton;
}

// ---- the report ----

template <const CClass* (*Getter)()>
static inline ReflectedObject* CastTo(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), Getter()) ? object : nullptr;
}

static inline const CStrId& Scenario() { return *fn_7100de9bf8(g_unk_7101d47310); }

static inline s64 ScenarioIndex(void* board, CStrId scenario) {
    return fn_7100ec4ef8(board, reinterpret_cast<UnkIdHolder_ovb0245*>(&scenario));
}

static inline s64 CentralUnitKind(ReflectedObject* central, CStrId scenario) {
    return fn_71004057d8(reinterpret_cast<UnkCentralUnitAI_b67a2*>(central), &scenario);
}

void fn_7101167e58(UnkPlayerLife_l167e58* self, u32 kind, UnkDeathInfo_l167e58* info) {
    fn_7100ec6a24(Counters(), 0, 1);
    fn_710116064c(reinterpret_cast<UnkLifeBase_A5_b63*>(self), kind, reinterpret_cast<UnkHitInfo_A5_b63*>(info));

    UnkGameManager_l167e58* manager = GameManager();
    manager->field_0x73c = fn_7100dfd164(reinterpret_cast<char*>(manager));
    self->field_0x334 = 0.0f;
    self->field_0x340 = 0;
    fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->actor), &g_unk_710164d058);
    fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->actor), &g_unk_710164d060);
    if (!self->field_0x348)
        fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->actor), &g_unk_710164d050);

    FadeSound(g_unk_7101d4d820, 0xef, 0.2f);

    if (UnkMovement_l167e58* movement = self->actor->movement) {
        if (movement->field_0x18b0)
            fn_71010d7d0c(reinterpret_cast<UnkPlayerMovementD_b0204*>(movement), 0);
        CallVirtual<void, 0x3e0>(movement);
    }
    if (void* abilities = fn_7100df5440(g_unk_7101d47310))
        fn_71002fda50(static_cast<CAbilityComponent*>(abilities), true, true);
    if (self->actor->grab && fn_710113d83c(self->actor->grab))
        fn_710113b8cc(self->actor->grab);
    if (char* gun = self->actor->gun) {
        fn_7100839b00(gun, false);
        fn_710083eea0(gun);
        UnkActor_l167e58* player = Target(GameManager()->player);
        if (player && player->gun) {
            ReflectedObject* bomb = reinterpret_cast<ReflectedObject*>(
                fn_710083e9d4(reinterpret_cast<UnkStruct_710083e9d4*>(player->gun),
                              reinterpret_cast<const u64*>(&GameManagerIdTable().field_0x4c8), false));
            if (bomb && fn_710009d50c(bomb->refl_GetDynamicClass(), fn_71008556fc()))
                CallVirtual<void, 0x1e8>(bomb);
        }
    }

    if (self->actor->animation && !info->silent) {
        UnkText_l167e58 action;
        if (info->action.data != &g_string_pool->empty)
            action.Assign(info->action);
        else if (self->DeathAction().data != &g_string_pool->empty)
            action.Assign(self->DeathAction());
        if (!action.IsEmpty()) {
            CRntString_AppendCString(action.Str(), fn_710002614c(&self->actor->matrix).m[2] > 0.0f ? "right" : "left");
            SendAction(self->actor->animation, *action.Str(), 0xf4061ff25a2163d6, 1,
                       base::global::timeline::AllLayers().bits);
        }
    }
    if (UnkMovement_l167e58* movement = self->actor->movement)
        CallVirtual<void, 0x3a0>(movement);

    if (GameManager()->field_0x178)
        fn_7100000790("CurrentScenario.OnPlayerDeadControl", g_empty_text, 0);
    fn_7100000790("logiccallbacks.OnPlayerDead", "s", self->actor->name.Text());
    fn_7100000790("CurrentScenario.OnPlayerDead", "s", self->actor->name.Text());

    if (UnkNamedMode* gui = fn_7100deab70(g_unk_7101d47310, CRntString("INGAME"))) {
        fn_710118b488(reinterpret_cast<UnkIngameMenu_l18b488*>(gui), info->silent);
        self->field_0x64 = true;
    }
    if (UnkIngameMenu* menu = fn_7100deac84(g_unk_7101d47310))
        fn_71011cdc30(reinterpret_cast<UnkGuiDisplayObject*>(menu->field_0x2d0), false);

    CRntVector<UnkRecord_7101147868> records(0xf);
    bool found = false;
    ReflectedObject* central = nullptr;
    for (UnkHandle_l167e58<UnkCentralUnit_l167e58>* handle :
         *reinterpret_cast<UnkHandleList_l167e58<UnkCentralUnit_l167e58>*>(fn_7100772c98())) {
        UnkCentralUnit_l167e58* unit = Target(handle);
        if (unit && unit->def && (unit->def->kind == 3 || unit->def->kind == 4)) {
            central = CastTo<fn_71004030f4>(unit->owner.Target()->ai);
            found = true;
        }
    }

    bool reported = false;
    if (!found) {
        for (UnkHandle_l167e58<ReflectedObject>* handle :
             *reinterpret_cast<UnkHandleList_l167e58<ReflectedObject>*>(fn_7100552d7c())) {
            ReflectedObject* component = Target(handle);
            if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710053b934()) &&
                fn_710024fbc8(component) && !Target(info->source)) {
                fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0a1b0, s64(0)));
                if (!static_cast<UnkEmmyAI_l167e58*>(component)->field_0x27720)
                    fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0a1b8, s64(1)));
                else
                    fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0a1b8, s64(0)));
                reported = true;
                break;
            }
        }
    }

    ReflectedObject* boss = nullptr;
    bool other = false;
    bool has_boss = false;
    if (!reported) {
        if (UnkActor_l167e58* actor = Target(TeamManager()->boss))
            boss = CastTo<fn_71003ab524>(actor->ai);
        const bool listed = fn_7100475530(Bosses());
        if (boss || listed) {
            if (listed)
                boss = fn_7100475564(reinterpret_cast<UnkNodeSet695_b43a1*>(Bosses()));
            has_boss = boss != nullptr;
        }
        if (!central && !has_boss) {
            other = self->field_0x519;
            self->field_0x519 = false;
        }

        if (found || has_boss || other) {
            fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0a1b0, s64(1)));
            if (central)
                fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0a1c0, CentralUnitKind(central, Scenario())));
            else if (has_boss)
                fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0a1c0,
                                                             fn_71003af37c(reinterpret_cast<UnkBossAIComponent*>(boss),
                                                                           Scenario(), true)));
            else if (other)
                fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0a1c0, s64(0x10)));
        }
    }
    const bool fought = other || has_boss;
    if (!reported && !fought && !found)
        fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0a1b0, s64(2)));

    fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0a1c8, ScenarioIndex(Board(), Scenario())));
    fn_7100ec4454(reinterpret_cast<UnkReporter_lec4454*>(Board()), 5, g_unk_7172a0a1d0, g_unk_7172a0a1d8,
                  reinterpret_cast<CRntVector<UnkReportEntry_lec4454>*>(&records));
    fn_7100e19954(CheckPoints(), true);
    self->field_0x348 = false;
    fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->actor), &g_unk_710164d050);
    self->field_0x338 = 0.0f;
    records.Free();
}
