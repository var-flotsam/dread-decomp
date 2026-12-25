// UnkTU2553 (the game manager): fills in what the user data does not say yet: which game modes were completed (the
// normal one from "HardModeUnlocked", the hard one from the save slots' rewards), the easy mode pop-up and the rush
// modes' unlocks; calls fn_7101203854 on the data's owner when a flag was missing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_5821e4/UnkStaticInit.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU57.h"
#include "game/UnkTU83.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CType;

// The unit's ids (named by their strings, set in CTunableGameManager_StaticInit_le06590.cpp).
struct UnkUserDataIds_ldf8288 {
    CStrId easy_completed;
    CStrId normal_completed;
    CStrId hard_completed;
    CStrId expert_completed;
    CStrId show_easy_popup;
    CStrId show_boss_rush_popup;
    CStrId show_dread_rush_popup;
    CStrId user_data;
};
__attribute__((visibility("hidden"))) extern UnkUserDataIds_ldf8288 g_unk_71727bee38;

extern base::global::StrIdBase g_unk_71727bd268;  // "ShowBossRushPopUp"
extern base::global::StrIdBase g_unk_71727bd280;  // "ShowDreadRushPopUp"

extern UnkPropertyEx<> g_unk_717275ae78;  // "UnlockedRewards"
extern UnkPropertyEx<> g_unk_717275aeb8;  // "RewardsLocked"

// The rewards read from the archive section are converted to a vector of string ids.
struct UnkRewardsTag;
template <>
struct base::reflection::UnkFieldTraits<UnkRewardsTag> {
    static const CType* type() { return &g_type_CRntVector_CStrId; }
};

// The flags read from the archive section are converted to the flags' type.
struct UnkSlotFlagsTag;
template <>
struct base::reflection::UnkFieldTraits<UnkSlotFlagsTag> {
    static const CType* type() { return reinterpret_cast<const CType*>(&g_type_CRntVector_bool); }
};

// The rewards of a save slot; freed on destruction.
struct UnkRewardList_ldf8288 : CRntVector<CStrId> {
    UnkRewardList_ldf8288() : CRntVector<CStrId>(0xf) {}
    ~UnkRewardList_ldf8288() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].~CStrId();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

// One flag per reward, set while it is locked; freed on destruction.
struct UnkFlagList_ldf8288 : CRntVector<bool> {
    UnkFlagList_ldf8288() : CRntVector<bool>(0xf) {}
    ~UnkFlagList_ldf8288() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

// The modes the game manager lists by name (UnkGameManager.h).
struct UnkMode_ldf8288 {
    u8 pad_0x0[0x8];
    CRntString name;
    u8 pad_0x38[0xc8];
    bool field_0x100;
    u8 pad_0x101[0x13f];
    bool field_0x240;
    u8 pad_0x241[0x13f];
    bool field_0x380;
};

struct UnkModeNode_ldf8288 {
    UnkMode_ldf8288* value;
    UnkModeNode_ldf8288* next;
};

struct UnkGameManagerModes_ldf8288 {
    u8 pad_0x0[0x478];
    UnkModeNode_ldf8288* modes;
};

static inline UnkUserDataOwner* GetOwner() {
    if (!g_unk_7101d47308) {
        UnkUserDataOwner* owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return g_unk_7101d47308;
}

// Stores `*value` under `name` in the user data's section, unless the data is locked.
static inline void StoreBool(CBlackboard* data, UnkPropertyName* name, bool* value) {
    if (CBlackboard::CSection* section = fn_71010472e0(data, g_unk_71727bee38.user_data)) {
        if (!data->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(section, name, &v);
        }
    }
}

static inline bool ReadBool(CBlackboard* data, const CStrId* name, bool* out) {
    if (CBlackboard::CSection* section = fn_7101047270(data, g_unk_71727bee38.user_data))
        return fn_710006d11c(section, name, out);
    return false;
}

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

// The id of the archive section that holds the slot's rewards (a slot of the game's id table).
static inline const CStrId& ArchiveSectionId() {
    return GameManagerIdTable().field_0x1bf0;
}

template <class Tag>
static inline void ReadArchive(CBlackboard* archive, UnkPropertyEx<>& item, void* out) {
    const CStrId& section_id = ArchiveSectionId();
    const CGameBBPropID& name = Qid(item);
    if (CBlackboard::CSection* section = fn_7101047270(archive, section_id))
        base::refl_GetKeyedValue<Tag>(reinterpret_cast<char*>(section),
                                      reinterpret_cast<const base::UnkStrIdMember*>(&name.id), out);
}

static inline bool Equal(const CRntString* a, const CRntString* b) {
    return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(a), reinterpret_cast<const UnkCompared_0x30*>(b));
}

static inline UnkMode_ldf8288* FindMode(UnkGameManager* manager, const CRntString& name) {
    UnkGameManagerModes_ldf8288* modes = reinterpret_cast<UnkGameManagerModes_ldf8288*>(manager);
    for (UnkModeNode_ldf8288* node = modes->modes; node; node = node->next) {
        if (Equal(&node->value->name, &name))
            return node->value;
    }
    return nullptr;
}

static inline UnkPropertyName* Name(CStrId& id) {
    return reinterpret_cast<UnkPropertyName*>(&id);
}

void fn_7100df8288(UnkGameManager* self) {
    CBlackboard* data = fn_710120384c(GetOwner());
    bool has_easy = fn_71010474f4(data, g_unk_71727bee38.user_data, g_unk_71727bee38.easy_completed);
    bool has_normal = fn_71010474f4(data, g_unk_71727bee38.user_data, g_unk_71727bee38.normal_completed);
    bool has_hard = fn_71010474f4(data, g_unk_71727bee38.user_data, g_unk_71727bee38.hard_completed);
    bool has_expert = fn_71010474f4(data, g_unk_71727bee38.user_data, g_unk_71727bee38.expert_completed);
    bool has_easy_popup = fn_71010474f4(data, g_unk_71727bee38.user_data, g_unk_71727bee38.show_easy_popup);

    if (!has_easy) {
        bool value = false;
        StoreBool(data, Name(g_unk_71727bee38.easy_completed), &value);
    }

    if (!has_normal) {
        bool value = false;
        {
            CStrId key("HardModeUnlocked", true);
            ReadBool(data, &key, &value);
        }
        StoreBool(data, Name(g_unk_71727bee38.normal_completed), &value);
    }

    if (!has_hard) {
        // Completed when a save slot has one of the "1_" rewards or one of theirs is not locked (3 to 5, the
        // indexes fn_7100f15054 gives them).
        bool completed = false;
        // The slot is a byte: fn_7100df703c reads no more of it.
        for (u32 slot = 0; static_cast<u8>(slot) < 3 && !completed; ++slot) {
            if (fn_7100df78cc(self, fn_7100df703c(slot), false, false))
                continue;
            CBlackboard* archive = &g_unk_7101d47310->field_0x820;
            bool rewarded = false;
            {
                UnkRewardList_ldf8288 rewards;
                ReadArchive<UnkRewardsTag>(archive, g_unk_717275ae78, &rewards);
                for (const CStrId* it = rewards.data, *end = it + rewards.count; it != end; ++it) {
                    const bool good = *it == CStrId("1_OK", true) || *it == CStrId("1_GOOD", true) ||
                                      *it == CStrId("1_EXCELLENT", true);
                    rewarded |= good;
                    if (good)
                        break;
                }
            }
            if (!rewarded) {
                UnkFlagList_ldf8288 locked;
                ReadArchive<UnkSlotFlagsTag>(archive, g_unk_717275aeb8, &locked);
                for (u32 i = 3; i < 6 && i < locked.count; ++i) {
                    const bool open = !locked.data[i];
                    rewarded = rewarded || open;
                    if (open)
                        break;
                }
            }
            completed = rewarded;
        }
        StoreBool(data, Name(g_unk_71727bee38.hard_completed), &completed);

        if (completed) {
            bool unlocked = false;
            {
                CStrId key("ExpertModeUnlocked", true);
                ReadBool(data, &key, &unlocked);
            }
            if (!unlocked) {
                {
                    CStrId key("ExpertModeUnlocked", true);
                    bool value = true;
                    StoreBool(data, Name(key), &value);
                }
                {
                    CStrId key("ShowExpertModePopUp", true);
                    bool value = true;
                    StoreBool(data, Name(key), &value);
                }
            }
        }
    }

    if (!has_expert) {
        bool value = false;
        StoreBool(data, Name(g_unk_71727bee38.expert_completed), &value);
    }

    if (!has_easy_popup) {
        bool value = false;
        if (UnkMode_ldf8288* mode = FindMode(g_unk_7101d47310, CRntString("MAINMENU")))
            value = mode->field_0x100 || mode->field_0x240 || mode->field_0x380;
        StoreBool(data, Name(g_unk_71727bee38.show_easy_popup), &value);
    }

    bool boss_rush_shown = false;
    if (!ReadBool(data, reinterpret_cast<const CStrId*>(&g_unk_71727bd268), &boss_rush_shown)) {
        bool easy = false;
        bool normal = false;
        {
            CStrId key("EasyModeCompleted", true);
            ReadBool(data, &key, &easy);
        }
        {
            CStrId key("NormalModeCompleted", true);
            ReadBool(data, &key, &normal);
        }
        if (easy || normal) {
            {
                bool value = true;
                StoreBool(data, &g_unk_71727bd270, &value);
            }
            {
                bool value = true;
                StoreBool(data, reinterpret_cast<UnkPropertyName*>(&g_unk_71727bd268), &value);
            }
        }
    }

    bool dread_rush_shown = false;
    if (!ReadBool(data, reinterpret_cast<const CStrId*>(&g_unk_71727bd280), &dread_rush_shown)) {
        bool expert_done = false;
        {
            CStrId key("ExpertModeCompleted", true);
            ReadBool(data, &key, &expert_done);
        }
        if (expert_done) {
            {
                bool value = true;
                StoreBool(data, &g_unk_71727bd288, &value);
            }
            {
                bool value = true;
                StoreBool(data, reinterpret_cast<UnkPropertyName*>(&g_unk_71727bd280), &value);
            }
        }
    }

    if (!(has_easy && has_normal && has_hard && has_expert && has_easy_popup))
        fn_7101203854(GetOwner());
}
