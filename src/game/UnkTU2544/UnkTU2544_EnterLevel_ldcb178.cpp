// Unit 2544 (CBossRushSurvivalConfiguration's): starts level `level` of a boss rush: releases what the last level
// left, fills the blackboard with the level's items and flags (a survival run keeps its missiles), stores the life
// amounts, enters the "INGAME" mode and loads the level's scenario.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU500.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include "../../../src/game_s7/UnkIter.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkSurvivalConfiguration_ldcbf64;
void fn_7100dcbf64(UnkSurvivalConfiguration_ldcbf64* self, u32 stage, f32* damage, f32* life);

// An item and its amount.
struct UnkLevelItem_ldcb178 {
    UnkPropertyEx<>* item;
    f32 amount;
};

struct UnkLevelItems_ldcb178 {
    UnkLevelItem_ldcb178* items;  // 0x0
    u32 count;                    // 0x8

    UnkIter<UnkLevelItem_ldcb178> begin() const { return UnkIter<UnkLevelItem_ldcb178>{items}; }
    UnkIter<UnkLevelItem_ldcb178> end() const { return UnkIter<UnkLevelItem_ldcb178>{items + count}; }
};

struct UnkLevel_ldcb178 {
    CStrId level;        // 0x0
    CStrId scenario;     // 0x8
    CStrId start_point;  // 0x10
    CStrId id_0x18;
    u32 field_0x20;
    u8 pad_0x24[0x34];
    UnkLevelItems_ldcb178 items;  // 0x58
    u8 pad_0x68[0x18];
    UnkLevelItems_ldcb178 rush_items;  // 0x80
    u8 pad_0x90[0x18];
};
static_assert(sizeof(UnkLevel_ldcb178) == 0xa8, "layout");

struct UnkLevelLife_ldcb178 {
    f32 life;
    f32 damage;
    f32 field_0x8;
};

struct UnkRushRun_ldcb178 {
    u8 pad_0x0[0xbb];
    bool survival;  // 0xbb
    u8 pad_0xbc[0x14];
    s32 stage;  // 0xd0
    u8 pad_0xd4[0x4];
    UnkLevelItems_ldcb178 survival_items;  // 0xd8
    u8 pad_0xe8[0x20];
    UnkRefObject* field_0x108;
    UnkLevel_ldcb178 levels[13];  // 0x110
    u8 pad_0x998[0x4];
    UnkLevelLife_ldcb178 lives[13];  // 0x99c
    u8 pad_0xa38[0x8];
    s32 field_0xa40;
    u8 pad_0xa44[0x2];
    bool field_0xa46;
    u8 pad_0xa47[0xc78 - 0xa47];
    bool field_0xc78;
    u8 pad_0xc79[0x7];
    u8 link[0x18];       // 0xc80
    WeakHandle* target;  // 0xc98
};
static_assert(__builtin_offsetof(UnkRushRun_ldcb178, lives) == 0x99c, "layout");
static_assert(__builtin_offsetof(UnkRushRun_ldcb178, target) == 0xc98, "layout");

// The game manager, as far as a load reads it (UnkTU2553_LoadScenario_ldf28d0.cpp).
struct UnkManagerLoad_ldcb178 {
    u8 pad_0x0[0x578];
    bool field_0x578;
};

struct UnkRushTunables_ldcb178 {
    u8 pad_0x0[0x1d8];
    s32 first_level;  // 0x1d8
    u8 pad_0x1dc[0x4];
    s32 first_loop;  // 0x1e0

    // Whether a survival run starts at `stage`.
    bool StartsAt(s32 stage) const {
        if (first_level > 1 || first_loop >= 1)
            return first_loop * 12 + first_level - 1 == stage;
        return stage == 0;
    }
};

// The property's qualified id, built on first use.
static inline CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

// Stores `value` under `name` in the section, unless the data is locked.
template <class T>
static inline void Store(CBlackboard* data, const CStrId& key, const CStrId& name, const T& value) {
    if (CBlackboard::CSection* section = fn_71010472e0(data, key)) {
        if (!data->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = const_cast<T*>(&value);
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name)), &v);
        }
    }
}

static inline void Load(CBlackboard* data, const CStrId& key, const CStrId& name, f32* out) {
    if (CBlackboard::CSection* section = fn_7101047270(data, key))
        fn_7100395b34(section, &name, out);
}

static inline UnkMgr_0xf18* MusicManager() {
    if (!g_unk_71726bc560) {
        void* music = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(music);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(music);
    }
    return g_unk_71726bc560;
}

// The id's text, counting the read.
static inline const CRntString& UseName(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

void fn_7100dcb178(UnkRush_b0195* rush, u32 level, bool flag) {
    UnkRushRun_ldcb178* self = reinterpret_cast<UnkRushRun_ldcb178*>(rush);
    self->field_0xa46 = false;
    self->field_0xc78 = false;
    self->field_0xa40 = 0;
    ResetRef(&self->field_0x108);
    const UnkLevel_ldcb178& current = self->levels[level];
    if (self->target) {
        if (self->target->target)
            fn_710117b3f0(self->target->target, self->link);
        ResetRef(&self->target);
    }

    CBlackboard* data = &g_unk_7101d47310->field_0x968;
    f32 missiles = 0.0f;
    f32 max_missiles = 0.0f;
    const bool keep_missiles =
        self->survival && self->stage != 0 &&
        !reinterpret_cast<const UnkRushTunables_ldcb178*>(&g_unk_71727bd078)->StartsAt(self->stage);
    if (keep_missiles) {
        Load(data, g_unk_71727bdb90, Qid(g_unk_717275a1d8).id, &missiles);
        Load(data, g_unk_71727bdb90, Qid(g_unk_717275a218).id, &max_missiles);
    }
    const s64 index = static_cast<s32>(level);
    data->vf_0x18();
    for (const UnkLevelItem_ldcb178& item : current.items)
        Store(data, g_unk_71727bdb90, Qid(*item.item).id, item.amount);
    const UnkLevelItems_ldcb178& rush_items = self->survival ? self->survival_items : self->levels[index].rush_items;
    for (const UnkLevelItem_ldcb178& item : rush_items)
        Store(data, g_unk_71727bdb90, Qid(*item.item).id, item.amount);
    if (keep_missiles) {
        Store(data, g_unk_71727bdb90, Qid(g_unk_717275a1d8).id, missiles);
        Store(data, g_unk_71727bdb90, Qid(g_unk_717275a218).id, max_missiles);
    }

    switch (level) {
    case 6:
    case 10:
    case 11:
        Store(data, GameManagerIdTable().field_0x1150, Qid(g_unk_7172759178).id, true);
        break;
    case 3: {
        UnkStrIdHandle name(CStrId("PRP_CV_CentralUnitCaves:CENTRAL_UNIT:State", true));
        Store(data, self->levels[level].scenario, name.id, 2);
        break;
    }
    case 7: {
        Store(data, GameManagerIdTable().field_0x1150, Qid(g_unk_7172759178).id, true);
        Store(data, GameManagerIdTable().field_0x1148, Qid(g_unk_7172759238).id, true);
        UnkStrIdHandle name(CStrId("SubareaSetupID[collision_camera_009]", true));
        Store(data, self->levels[level].scenario, name.id, CStrId("Default>PostXRelease>Cooldown", true));
        break;
    }
    case 9: {
        Store(data, GameManagerIdTable().field_0x1150, Qid(g_unk_7172759178).id, true);
        UnkStrIdHandle name(CStrId("SubareaSetupID[collision_camera_026]", true));
        Store(data, self->levels[level].scenario, name.id, CStrId("Default>SuperGoliath_CoreX_Env", true));
        break;
    }
    }

    f32 damage;
    f32 life;
    fn_7100dcbf64(reinterpret_cast<UnkSurvivalConfiguration_ldcbf64*>(self), level, &damage, &life);
    self->lives[index].life = life;
    if (!flag)
        self->lives[index].damage = damage;

    UnkGameManager* manager = g_unk_7101d47310;
    auto* mode = static_cast<UnkNamedMode*>(manager->field_0x498);
    if (!mode || StringBuffer_Differs(reinterpret_cast<char*>(&mode->name), "INGAME"))
        fn_7100deac9c(g_unk_7101d47310, CRntString("INGAME"));
    if (flag)
        reinterpret_cast<UnkManagerLoad_ldcb178*>(g_unk_7101d47310)->field_0x578 = true;
    fn_7100fdb9e0(MusicManager(), 1, true, -1.0f, 0.0f);

    const UnkLevel_ldcb178& next = self->levels[level];
    UnkGameManager* loader = g_unk_7101d47310;
    const CRntString& a = UseName(next.level);
    const CRntString& b = UseName(next.scenario);
    const CRntString& c = UseName(next.start_point);
    fn_7100df28d0(loader, a, b, c, next.id_0x18, next.field_0x20, CRntString(g_empty_text), CStrId::Empty(), 0, nullptr,
                  0.0f);
}
