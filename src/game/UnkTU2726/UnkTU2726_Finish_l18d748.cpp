// Unit 2726 (gui/scripts/msemenu_ingame.lua): the game is finished: adds the ending rewards the difficulty and
// the play time earn to the profile's list ("<difficulty>_OK", "_GOOD" under eight hours, "_EXCELLENT" under
// four), saves it, reports the ending, hides the hud and stops the music, the sounds and the rumble before the
// credits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleChannels.h"
#include "base/input/UnkRumbleManager.h"
#include "base/reflection.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "base/snd/CSoundSystem.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkMask.h"
#include "game/UnkProfileSaveArg.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2569.h"
#include "game/UnkTU57.h"
#include "game/UnkTypedValue.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkHud_1e50;
f32 fn_7100dfd15c(UnkGameManager* self);  // The play time in seconds.
bool fn_7100f15054(CStrId* reward);       // Whether the profile lacks the reward.
void fn_71011a2d94(UnkGameManagerSub_0x608* scenario);
void fn_7100d8e2d0(void* environment, bool flag);
void fn_71011e1e50(UnkHud_1e50* self, bool shown, bool keep, bool highlight);
void fn_710118ea28();

extern CStrId g_unk_7172a0b848 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a0b858 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a0b860 __attribute__((visibility("hidden")));

struct UnkIngameMenu_l18d748;

// The rewards read from the profile are converted to a list of string ids.
struct UnkRewardListTag_l18d748;
template <>
struct base::reflection::UnkFieldTraits<UnkRewardListTag_l18d748> {
    static const CType* type() { return &g_type_CRntVector_CStrId; }
};

// A reward's id: copies count a reference, moves leave the empty string behind.
struct UnkRewardId_l18d748 : base::global::StrIdBase {
    explicit UnkRewardId_l18d748(const CRntString& str) : StrIdBase(BuiltOutOfLine()) {
        CStrId_ConstructFromRntString(this, str, true);
    }
    UnkRewardId_l18d748(const UnkRewardId_l18d748& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkRewardId_l18d748(UnkRewardId_l18d748&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkRewardId_l18d748() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }

    // Whether the profile does not have it yet.
    bool IsNew() { return fn_7100f15054(reinterpret_cast<CStrId*>(this)); }
};

// The list of rewards read from the profile; freed on destruction.
struct UnkRewardList_l18d748 : CRntVector<UnkRewardId_l18d748> {
    UnkRewardList_l18d748() : CRntVector<UnkRewardId_l18d748>(0xf) {}
    ~UnkRewardList_l18d748() { Free(); }

    bool Contains(const UnkRewardId_l18d748& id) const {
        for (u32 i = 0; i < count; ++i) {
            if (data[i].data == id.data)
                return true;
        }
        return false;
    }
};

struct UnkRecordList_l18d748 : CRntVector<UnkRecord_7101147868> {
    UnkRecordList_l18d748() : CRntVector<UnkRecord_7101147868>(0xf) {}
    ~UnkRecordList_l18d748() { Free(); }
};

struct UnkReportBoard_l18d748 {
    CRntVector<UnkRecord_7101147868> records{0xf};
    bool flag_0x28 = true;
};

// The name the rewards start with, built empty out of line.
struct UnkRewardName_l18d748 {
    u8 raw[0x30];
    UnkRewardName_l18d748() { fn_710007e6c4(raw); }
    ~UnkRewardName_l18d748() { CRntString_Destroy(reinterpret_cast<CRntString*>(raw)); }

    CRntString Rated(const char* rating) const {
        return CRntString_ConcatCString(reinterpret_cast<const CRntString*>(raw), rating);
    }
};

struct UnkSoundId_l18d748 {
    u32 id;
    UnkSoundId_l18d748(u32 value) : id(value) {}
    UnkSoundId_l18d748(const UnkSoundId_l18d748& other) : id(other.id) {}
};

inline const UnkMask& UnkMutedNone_ldd6328() {
    static UnkMask s asm("g_unk_7108b6ab30");
    return s;
}
inline const UnkMask& UnkMutedAll_ldd6328() {
    static UnkMask s asm("g_unk_7108b6ab50")(~UnkMutedNone_ldd6328().bits & 0xff);
    return s;
}

static inline void FadeSound(UnkSoundMgr* manager, UnkSoundId_l18d748 sound, f32 time) {
    fn_710010825c(manager, &sound.id, time);
}

static inline void StopRumble(base::input::UnkRumbleManager* manager, UnkRumbleChannels channels) {
    fn_7100074f94(manager, &channels.bits);
}

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

static inline UnkPropertyName* PropertyName(const CGameBBPropID& name) {
    return reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name));
}

// ShowNewItemPopUp has the main menu announce a new reward.
// Stores the flag under `name` in the section `section` names (unless the blackboard is locked).
static inline void SetFlag(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name, bool* flag) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = flag;
            fn_7100332c80(s, PropertyName(name), &v);
        }
    }
}

// The same for a value of the given type.
static inline void SetValue(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                            const base::reflection::CType* type, void* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = type;
            v.value = value;
            fn_7100332c80(s, PropertyName(name), &v);
        }
    }
}

static const f32 kGoodTime = 28800.0f;       // eight hours
static const f32 kExcellentTime = 14400.0f;  // four hours

// The ending the report names: three per difficulty, the faster the higher.
static inline s64 EndingRank(s32 difficulty, f32 time) {
    if (difficulty != 0) {
        if (time <= kExcellentTime)
            return 5;
        return time <= kGoodTime ? 4 : 3;
    }
    if (time <= kExcellentTime)
        return 2;
    return time <= kGoodTime ? 1 : 0;
}

// The report board, created on first use.
static inline UnkReporter_lec4454* Board() {
    UnkSettings_b0158* board = g_unk_71726bc568;
    if (!board) {
        board = reinterpret_cast<UnkSettings_b0158*>(new (AllocateObject(0x30, 0x3f)) UnkReportBoard_l18d748());
        g_unk_71726bc568 = board;
    }
    return reinterpret_cast<UnkReporter_lec4454*>(board);
}

static inline void* EnvironmentManager() {
    void* manager = g_unk_7101d47368;
    if (!manager) {
        manager = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(manager);
        g_unk_7101d47368 = manager;
    }
    return manager;
}

static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

void fn_710118d748(UnkIngameMenu_l18d748* self) {
    UnkRewardName_l18d748 name;
    s32 difficulty = 0;
    CBlackboard* profile = &g_unk_7101d47310->field_0x820;
    {
        const CStrId& section_id = GameManagerIdTable().field_0x2050;
        const CGameBBPropID& property = Qid(g_unk_7172759d90);
        if (CBlackboard::CSection* section = fn_7101047270(profile, section_id))
            fn_7100395a30(section, &property, &difficulty);
    }
    switch (difficulty) {
        case 3:
            difficulty = 0;
            break;
        case 2:
            difficulty = 1;
            break;
    }
    fn_710007f634(name.raw, difficulty);

    UnkRewardList_l18d748 rewards;
    {
        const CStrId& section_id = GameManagerIdTable().field_0x1bf0;
        const CGameBBPropID& property = Qid(g_unk_717275ae78);
        if (CBlackboard::CSection* section = fn_7101047270(profile, section_id))
            base::refl_GetKeyedValue<UnkRewardListTag_l18d748>(
                reinterpret_cast<char*>(section), reinterpret_cast<const base::UnkStrIdMember*>(&property.id),
                &rewards);
    }

    UnkRewardId_l18d748 ok(name.Rated("_OK"));
    if (!rewards.Contains(ok) && ok.IsNew()) {
        {
            const CStrId& section_id = GameManagerIdTable().field_0x1be8;
            const CGameBBPropID& property = Qid(g_unk_717275ad68);
            bool shown = true;
            SetFlag(profile, section_id, property, &shown);
        }
        rewards.PushBackCopy(ok);
    }
    f32 time = fn_7100dfd15c(g_unk_7101d47310);
    if (time <= kGoodTime) {
        UnkRewardId_l18d748 good(name.Rated("_GOOD"));
        if (!rewards.Contains(good) && good.IsNew()) {
            {
                const CStrId& section_id = GameManagerIdTable().field_0x1be8;
                const CGameBBPropID& property = Qid(g_unk_717275ad68);
                bool shown = true;
                SetFlag(profile, section_id, property, &shown);
            }
            rewards.PushBackCopy(good);
        }
    }
    if (time <= kExcellentTime) {
        UnkRewardId_l18d748 excellent(name.Rated("_EXCELLENT"));
        if (!rewards.Contains(excellent) && excellent.IsNew()) {
            {
                const CStrId& section_id = GameManagerIdTable().field_0x1be8;
                const CGameBBPropID& property = Qid(g_unk_717275ad68);
                bool shown = true;
                SetFlag(profile, section_id, property, &shown);
            }
            rewards.PushBackCopy(excellent);
        }
    }
    if (rewards.count != 0) {
        {
            const CStrId& section_id = GameManagerIdTable().field_0x1bf0;
            SetValue(profile, section_id, Qid(g_unk_717275ae78), &g_type_CRntVector_CStrId, &rewards);
        }
        UnkProfileSaveArg arg = {nullptr, nullptr};
        fn_7100df99f8(g_unk_7101d47310, 0, &arg, false);
    }

    UnkRecordList_l18d748 records;
    s64 rank = EndingRank(difficulty, time);
    fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0b858, rank));
    fn_7100ec4454(Board(), 0, g_unk_7172a0b860, g_unk_7172a0b860,
                  reinterpret_cast<CRntVector<UnkReportEntry_lec4454>*>(&records));

    if (g_unk_7101d47310->field_0x608)
        fn_71011a2d94(g_unk_7101d47310->field_0x608);
    fn_7100d8e2d0(EnvironmentManager(), false);
    if (UnkIngameMenuHud* hud = fn_7100deac84(g_unk_7101d47310)->field_0x2d0)
        fn_71011e1e50(reinterpret_cast<UnkHud_1e50*>(hud), false, false, false);
    fn_7100e8f9a0(static_cast<char*>(g_unk_7101d47310->field_0x2228), false, &g_unk_7172a0b848);

    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(MusicManager()), UnkMask(4),
                  UnkMaskOf<UnkMusicMaskTag>::All(), 1.0f);
    fn_7100108b1c(g_unk_7101d4d820);
    FadeSound(g_unk_7101d4d820, UnkMutedAll_ldd6328().bits, 0.0f);

    base::input::UnkRumbleManager* rumble = g_unk_7101d47348;
    if (!rumble) {
        rumble = static_cast<base::input::UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(rumble);
        g_unk_7101d47348 = rumble;
    }
    StopRumble(rumble, UnkRumbleChannelsAll());
    fn_710118ea28();
}
