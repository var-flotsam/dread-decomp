// Unit 2726 (gui/scripts/msemenu_ingame.lua): the game was completed. It marks the save and stores it, notes in
// the user data which mode was finished, unlocks what that opens with its pop-up, counts the completions, saves
// the user data and starts the credits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CWaterTriggerChangeComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkProfileSaveArg.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2557.h"
#include "game/UnkTU2768.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// What fn_7100dffc58 returns; 3 is the easy mode.
enum : s32 {
    kNormalMode_l18ea28 = 0,
    kHardMode_l18ea28 = 1,
    kExpertMode_l18ea28 = 2,
    kEasyMode_l18ea28 = 3,
};

static inline UnkUserDataOwner* GetOwner() {
    UnkUserDataOwner* owner = g_unk_7101d47308;
    if (!owner) {
        owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return owner;
}

static inline UnkLoadingScreen* GetLoadingScreen() {
    UnkLoadingScreen* screen = g_unk_7101d47380;
    if (!screen) {
        screen = static_cast<UnkLoadingScreen*>(AllocateObject(0x220, 0x3f));
        fn_7100e0f89c(screen);
        g_unk_7101d47380 = screen;
    }
    return screen;
}

// The property's qualified id, built on first use.
static inline const CStrId& QualifiedId(UnkPropertyEx<>& property) {
    CGameBBPropID& qid = ItemQualifiedId(property);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(property), CStrId::Empty());
    return qid.id;
}

static inline const CStrId& AsId(const base::global::StrIdBase& id) {
    return static_cast<const CStrId&>(id);
}

static inline const CStrId& AsId(const UnkPropertyName& name) {
    return reinterpret_cast<const CStrId&>(name);
}

// Stores `value` under `name` in the section, unless the blackboard is locked.
template <class T>
static inline void Store(CBlackboard* data, const CStrId& section_id, const CStrId& name, const T& value) {
    if (CBlackboard::CSection* section = fn_71010472e0(data, section_id)) {
        if (!data->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = const_cast<T*>(&value);
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name)), &v);
        }
    }
}

// Reads the flag under `name`; `out` stays as it was when there is none.
static inline void Load(CBlackboard* data, const CStrId& section_id, const CStrId& name, bool* out) {
    if (CBlackboard::CSection* section = fn_7101047270(data, section_id))
        fn_710006d11c(section, &name, out);
}

static inline void Load(CBlackboard* data, const CStrId& section_id, const CStrId& name, u32* out) {
    if (CBlackboard::CSection* section = fn_7101047270(data, section_id))
        fn_7100a68fb0(section, &name, out);
}

void fn_710118ea28() {
    Store(&g_unk_7101d47310->field_0x820, GameManagerIdTable().field_0x2050, QualifiedId(g_unk_7172759ad0), true);
    {
        UnkProfileSaveArg arg = {nullptr, nullptr};
        fn_7100df99f8(g_unk_7101d47310, 1, &arg, false);
    }

    CBlackboard* data = fn_710120384c(GetOwner());
    switch (fn_7100dffc58(g_unk_7101d47310)) {
    case kNormalMode_l18ea28: {
        Store(data, CStrId("USER_DATA", true), CStrId("NormalModeCompleted", true), true);
        bool unlocked = false;
        Load(data, CStrId("USER_DATA", true), CStrId("HardModeUnlocked", true), &unlocked);
        if (!unlocked) {
            Store(data, CStrId("USER_DATA", true), CStrId("HardModeUnlocked", true), true);
            Store(data, CStrId("USER_DATA", true), CStrId("ShowHardModePopUp", true), true);
        }
        break;
    }
    case kHardMode_l18ea28: {
        Store(data, CStrId("USER_DATA", true), CStrId("HardModeCompleted", true), true);
        bool unlocked = false;
        Load(data, CStrId("USER_DATA", true), CStrId("ExpertModeUnlocked", true), &unlocked);
        if (!unlocked) {
            Store(data, CStrId("USER_DATA", true), CStrId("HardModeUnlocked", true), true);
            Store(data, CStrId("USER_DATA", true), CStrId("ExpertModeUnlocked", true), true);
            Store(data, CStrId("USER_DATA", true), CStrId("ShowExpertModePopUp", true), true);
        }
        break;
    }
    case kExpertMode_l18ea28: {
        Store(data, CStrId("USER_DATA", true), CStrId("ExpertModeCompleted", true), true);
        bool unlocked = false;
        Load(data, CStrId("USER_DATA", true), AsId(g_unk_71727bd288), &unlocked);
        if (!unlocked) {
            Store(data, CStrId("USER_DATA", true), AsId(g_unk_71727bd288), true);
            Store(data, CStrId("USER_DATA", true), AsId(g_unk_71727bd280), true);
        }
        break;
    }
    case kEasyMode_l18ea28:
        Store(data, CStrId("USER_DATA", true), CStrId("EasyModeCompleted", true), true);
        break;
    }

    bool rush_unlocked = false;
    Load(data, CStrId("USER_DATA", true), AsId(g_unk_71727bd270), &rush_unlocked);
    if (!rush_unlocked) {
        Store(data, CStrId("USER_DATA", true), AsId(g_unk_71727bd270), true);
        Store(data, CStrId("USER_DATA", true), AsId(g_unk_71727bd268), true);
    }

    u32 completed = 0;
    Load(data, CStrId("USER_DATA", true), CStrId("GameCompletedAmount", true), &completed);
    if (completed >= 0xfffffffe)
        completed = 1;
    Store(data, CStrId("USER_DATA", true), CStrId("GameCompletedAmount", true), ++completed);
    fn_7101203854(GetOwner());

    if (fn_7100deab70(g_unk_7101d47310, CRntString("CREDITS"))) {
        fn_7100e10d78(GetLoadingScreen(), 0);
        fn_7100deac9c(g_unk_7101d47310, CRntString("CREDITS"));
    }
}
