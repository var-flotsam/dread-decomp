// From unit 2544 of tools/tu_map.py: CBossRushManager's unit. The writing counterpart of the survival
// rush reader in src/game/CBossRushManager.cpp (fn_7100dc82b4): resets the survival record (-1) and
// its time (0), stores both in the user data's section (unless the data is locked), then tells the
// user data's owner (fn_7101203854).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2768.h"
#include "game/UnkTUProperty.h"
#include "types.h"
#include "game/UnkTypedValue.h"

using base::global::CStrId;

struct UnkUserDataOwner;

static inline UnkUserDataOwner* GetOwner() {
    if (!g_unk_7101d47308) {
        UnkUserDataOwner* owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return g_unk_7101d47308;
}

// "SurvivalRushTime" and the section's id (as CBossRushManager.cpp has them; "SurvivalRushRecord",
// g_unk_71727bcac0, is in game/UnkTU2544.h).

// The property's qualified id, built on first use.
static inline CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

template <const base::reflection::CType* (*Type)()>
static inline void Store(CBlackboard* data, UnkPropertyEx<>& item, void* value) {
    CGameBBPropID& name = Qid(item);
    if (CBlackboard::CSection* section = fn_71010472e0(data, g_unk_71727bdb80)) {
        if (!data->field_0xe8) {
            UnkTypedValue v;
            v.type = Type();
            v.value = value;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&name), &v);
        }
    }
}

struct UnkBossRushSurvival {
    u8 pad_0x0[0xc60];
    s32 survival_rush_record;  // "SurvivalRushRecord"
    f32 survival_rush_time;    // "SurvivalRushTime"
};

void fn_7100dcdfa4(UnkBossRushSurvival* self) {
    self->survival_rush_record = -1;
    self->survival_rush_time = 0.0f;
    CBlackboard* data = fn_710120384c(GetOwner());
    Store<base::reflection::ValueType<s32>>(data, g_unk_71727bcac0, &self->survival_rush_record);
    Store<base::reflection::ValueType<f32>>(data, g_unk_71727bcb00, &self->survival_rush_time);
    fn_7101203854(GetOwner());
}
