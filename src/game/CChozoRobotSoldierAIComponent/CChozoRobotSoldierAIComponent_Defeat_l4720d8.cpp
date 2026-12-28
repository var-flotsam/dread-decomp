// CChozoRobotSoldierAIComponent's unit (694): what the component does when the soldier is defeated. Ends its timed
// state, turns the owner to the side it faces and stops the music when it was the last soldier; then the scenario's
// defeat message goes to the mission log (the second one of a pair) or to the game manager's listeners (the first),
// and the boss base handler runs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../CChozoRobotSoldierDashSlashAttack/UnkRobotSoldierAttack_b49.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkMask.h"
#include "game/UnkMissionLog.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkRobotSoldierDefeat_l4720d8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x147e8 - 0x38];
    bool field_0x147e8;
    u8 pad_0x147e9[0x14b1c - 0x147e9];
    f32 timer;  // 0x14b1c

    f32 TimeLimit() const { return g_tunable_char_class_chozo_robot_soldier_ai_component.fTimeToChargeBeam; }
    bool IsTimerRunning() const {
        f32 t = timer;
        return (t >= 0.0f) & (t < TimeLimit());
    }
};
static_assert(__builtin_offsetof(UnkRobotSoldierDefeat_l4720d8, timer) == 0x14b1c, "layout");

// The object behind the game manager's +0x608, as the scenario name is read from it.
struct UnkScenario_l48e708 {
    u8 pad_0x0[0x18];
    CStrId name;  // 0x18
};

// The game manager as this file reads it: the listeners its log messages go to.
struct UnkGameManagerLog_l48e708 {
    u8 pad_0x0[0x2128];
    u8 listeners[8];  // 0x2128
};

// The message's arguments, freed with it.
struct UnkMlogArgs_l4720d8 : base::global::CRntVector<base::UnkStrIdMember> {
    using Base = base::global::CRntVector<base::UnkStrIdMember>;

    UnkMlogArgs_l4720d8() : Base(0xc) {}
    UnkMlogArgs_l4720d8(UnkMlogArgs_l4720d8&& other) = default;
    ~UnkMlogArgs_l4720d8() { Free(); }
};

struct UnkMlogMessage_l4720d8 {
    u32 kind;
    CStrId text;
    UnkMlogArgs_l4720d8 args;

    UnkMlogMessage_l4720d8(CStrId t) : kind(0), text(t) {}
};

// The manager as seen here: the set of the living soldiers.
struct UnkRobotSoldierManager_l4720d8 {
    u8 pad_0x0[0x228];
    u8 soldiers[0x78];  // 0x228
};

struct UnkRobotSoldierAI_b61a2;
struct UnkMissionLog_b2de48;
struct UnkMissionLogEntries;
struct UnkMissionLogSelf;
struct UnkMissionLogRequest;
struct UnkNodeSet695_b43a1;
struct UnkStateOwner;

void fn_7100471554(UnkRobotSoldierAI_b61a2* self, bool also);
bool fn_7100475aac(UnkNodeSet695_b43a1* self, u64 v);
UnkMissionLog_b2de48* CIngameMenu_GetOrCreateMissionMenu(UnkStateOwner* self);
bool fn_7100b59b18(const UnkMissionLogEntries* self, const u64* key);
void fn_7100b59574(UnkMissionLogSelf* self, UnkMissionLogRequest* request, bool flag);
void CMissionLog_AddRecordAndStoreLists(UnkMissionLog* self, const u32* entry);

static inline UnkMgr_0xf18* MusicManager() {
    if (!g_unk_71726bc560) {
        void* manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return g_unk_71726bc560;
}

// Turns the actor to the given angles (vtable slot 0xd8).
static inline void SetAngle(UnkActor* actor, const base::math::Vector3& angle) {
    reinterpret_cast<void (*)(UnkActor*, const base::math::Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, &angle,
                                                                                                    true);
}

// The manager's set of the living soldiers; fn_7100475aac answers whether an actor is the only one in it.
static inline UnkNodeSet695_b43a1* LivingSoldiers() {
    auto* manager = reinterpret_cast<UnkRobotSoldierManager_l4720d8*>(GetRobotSoldierManager());
    return reinterpret_cast<UnkNodeSet695_b43a1*>(manager->soldiers);
}

// Whether the mission log has the entry.
static inline bool HasEntry(UnkMissionLog_b2de48* log, CStrId entry) {
    return fn_7100b59b18(reinterpret_cast<const UnkMissionLogEntries*>(log), reinterpret_cast<const u64*>(&entry));
}

// Adds a record to the log.
static inline void AddRecord(UnkMissionLog_b2de48* log, UnkMlogMessage_l4720d8 record) {
    CMissionLog_AddRecordAndStoreLists(reinterpret_cast<UnkMissionLog*>(log), reinterpret_cast<const u32*>(&record));
}

// Shows a record the log has already.
static inline void ShowRecord(UnkMissionLog_b2de48* log, UnkMlogMessage_l4720d8 record) {
    fn_7100b59574(reinterpret_cast<UnkMissionLogSelf*>(log), reinterpret_cast<UnkMissionLogRequest*>(&record), true);
}

// Whether the id names this string, counting the read.
static inline bool NameIs(const CStrId& id, const CRntString& str) {
    ++id.data->reads;
    return id.data->Key() == static_cast<u64>(str.key);
}

void fn_71004720d8(UnkRobotSoldierDefeat_l4720d8* self, void* arg) {
    bool running = self->IsTimerRunning();
    if (self->timer >= self->TimeLimit() || running)
        fn_7100471554(reinterpret_cast<UnkRobotSoldierAI_b61a2*>(self), true);

    UnkActor* owner = self->owner;
    f32 facing = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38)).m[2];
    SetAngle(owner, base::math::Vector3(0.0f, facing >= 0.0f ? 1.5707964f : -1.5707964f, 0.0f));

    if (fn_7100475aac(LivingSoldiers(), reinterpret_cast<u64>(self->owner)))
        fn_7100fd7b44(reinterpret_cast<UnkMusicMgr_b0019*>(MusicManager()), UnkMask(2),
                      UnkMaskOf<UnkMusicMaskTag>::All(), -1.0f);
    else
        self->field_0x147e8 = false;

    if (auto* scenario = reinterpret_cast<UnkScenario_l48e708*>(g_unk_7101d47310->field_0x608)) {
        UnkMissionLog_b2de48* log =
            CIngameMenu_GetOrCreateMissionMenu(reinterpret_cast<UnkStateOwner*>(fn_7100deac84(g_unk_7101d47310)));
        CStrId text;
        CStrId name = scenario->name;
        if (NameIs(name, CRntString("s070_basesanc"))) {
            text = CStrId("#MLOG_DEFEAT_BOSS_CRS_SANC", true);
            if (log && HasEntry(log, text)) {
                text = CStrId("#MLOG_DEFEAT_BOSS_2CRS_SANC", true);
                UnkMlogMessage_l4720d8 message(text);
                if (!HasEntry(log, message.text))
                    AddRecord(log, static_cast<UnkMlogMessage_l4720d8&&>(message));
                else
                    ShowRecord(log, static_cast<UnkMlogMessage_l4720d8&&>(message));
                fn_71003aea40(reinterpret_cast<UnkBossAIComponent*>(self), arg);
                return;
            }
        } else if (NameIs(name, CRntString("s040_aqua"))) {
            text = CStrId("#MLOG_DEFEAT_BOSS_2CRS_AQUA", true);
            UnkMlogMessage_l4720d8 message(text);
            if (log) {
                if (!HasEntry(log, message.text))
                    AddRecord(log, static_cast<UnkMlogMessage_l4720d8&&>(message));
                else
                    ShowRecord(log, static_cast<UnkMlogMessage_l4720d8&&>(message));
            }
            fn_71003aea40(reinterpret_cast<UnkBossAIComponent*>(self), arg);
            return;
        } else if (NameIs(name, CRntString("s050_forest"))) {
            text = CStrId("#MLOG_DEFEAT_BOSS_CRS_FOREST", true);
        }
        UnkMlogMessage_l4720d8 message(text);
        fn_7100456b7c(reinterpret_cast<UnkGameManagerLog_l48e708*>(g_unk_7101d47310)->listeners,
                      reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
    }
    fn_71003aea40(reinterpret_cast<UnkBossAIComponent*>(self), arg);
}
