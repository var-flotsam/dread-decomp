// CChozoWarriorXAIComponent's unit: what the component does when its enemy is defeated. Unless the mode flag
// is set, and while the mission log has no "#MLOG_DEFEAT_BOSS_CWXE_SHIP" entry, the defeat message of the
// current scenario goes to the game manager's callbacks; then the music is stopped and the boss base handler
// runs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CChozoWarriorXAIComponent.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkModeFlags.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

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
struct UnkMlogArgs_l48e708 : base::global::CRntVector<base::UnkStrIdMember> {
    UnkMlogArgs_l48e708() : base::global::CRntVector<base::UnkStrIdMember>(0xc) {}
    ~UnkMlogArgs_l48e708() { Free(); }
};

struct UnkMlogMessage_l48e708 {
    u32 kind;
    CStrId text;
    UnkMlogArgs_l48e708 args;

    UnkMlogMessage_l48e708(CStrId t) : kind(0), text(t) {}
};

struct UnkMissionLog_b2de48;
struct UnkMissionLogEntries;
struct UnkStateOwner;

UnkMissionLog_b2de48* CIngameMenu_GetOrCreateMissionMenu(UnkStateOwner* self);
bool fn_7100b59b18(const UnkMissionLogEntries* self, const u64* key);

static inline UnkMgr_0xf18* MusicManager() {
    if (!g_unk_71726bc560) {
        void* manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return g_unk_71726bc560;
}

// Whether the mission log has the entry.
static inline bool HasEntry(UnkMissionLog_b2de48* log, CStrId entry) {
    return fn_7100b59b18(reinterpret_cast<const UnkMissionLogEntries*>(log), reinterpret_cast<const u64*>(&entry));
}

// Whether the id names this string, counting the read.
static inline bool NameIs(const CStrId& id, const CRntString& str) {
    ++id.data->reads;
    return id.data->Key() == static_cast<u64>(str.key);
}

void fn_710048e708(void* self, void* arg) {
    if (!g_unk_71726bc570->field_0xb8) {
        UnkMissionLog_b2de48* log =
            CIngameMenu_GetOrCreateMissionMenu(reinterpret_cast<UnkStateOwner*>(fn_7100deac84(g_unk_7101d47310)));
        bool elite_beaten = true;
        if (log)
            elite_beaten = HasEntry(log, CStrId("#MLOG_DEFEAT_BOSS_CWXE_SHIP", true));
        if (!elite_beaten) {
            if (auto* scenario = reinterpret_cast<UnkScenario_l48e708*>(g_unk_7101d47310->field_0x608)) {
                CStrId text;
                CStrId name = scenario->name;
                if (NameIs(name, CRntString("s060_quarantine")))
                    text = CStrId("#MLOG_DEFEAT_BOSS_CWX_QUARANTINE", true);
                else if (NameIs(name, CRntString("s050_forest")))
                    text = CStrId("#MLOG_DEFEAT_BOSS_CWX_FOREST", true);
                else if (NameIs(name, CRntString("s010_cave")))
                    text = CStrId("#MLOG_DEFEAT_BOSS_CWX_CAVE", true);
                else if (NameIs(name, CRntString("s080_shipyard")))
                    text = CStrId("#MLOG_DEFEAT_BOSS_CWX_SHIP", true);
                UnkMlogMessage_l48e708 message(text);
                fn_7100456b7c(reinterpret_cast<UnkGameManagerLog_l48e708*>(g_unk_7101d47310)->listeners,
                              reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
            }
        }
    }
    fn_7100fdbd84(MusicManager(), 0);
    fn_71003aea40(static_cast<UnkBossAIComponent*>(self), arg);
    fn_7100fdcf2c(MusicManager(), 0, false, 0.2f);
    fn_7100fdcf2c(MusicManager(), 1, false, 0.2f);
    fn_710048ecbc(static_cast<UnkSelf_710048ecbc*>(self));
}
