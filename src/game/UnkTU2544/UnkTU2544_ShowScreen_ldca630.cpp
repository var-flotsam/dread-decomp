// UnkTU2544 (boss rush survival configuration): fills the settings of the rush's screen (times, level, the
// supplies the player starts the level with, the time to beat) from the run's state and hands them over.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU500.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkOwner_ldd3394;
struct UnkSettings_ldd3394;
void fn_7100dd3394(UnkOwner_ldd3394* self, const UnkSettings_ldd3394* settings);

// The unit's tunable (g_unk_71727bd078), as read here.
struct UnkRushTunables_ldca630 {
    u8 pad_0x0[0x24];
    f32 penalty;  // 0x24
    u8 pad_0x28[0x1d8 - 0x28];
    s32 field_0x1d8;
    u8 pad_0x1dc[4];
    s32 field_0x1e0;
};

static inline const UnkRushTunables_ldca630& Tunables() {
    return reinterpret_cast<const UnkRushTunables_ldca630&>(g_unk_71727bd078);
}

// An item and its amount.
struct UnkRushItem_ldca630 {
    GameBBPropDef* item;
    f32 amount;
};
typedef CRntVector<UnkRushItem_ldca630> UnkRushItems_ldca630;

struct UnkRushLevel_ldca630 {
    u8 pad_0x0[0x58];
    UnkRushItems_ldca630 rewards;   // 0x58
    UnkRushItems_ldca630 supplies;  // 0x80
};
static_assert(sizeof(UnkRushLevel_ldca630) == 0xa8, "layout");

struct UnkRushScore_ldca630 {
    f32 field_0x0;
    f32 field_0x4;
    f32 life;  // 0x8
};

// A dictionary of times by level.
struct UnkRushTimes_ldca630 {
    f32* values;
    u32* keys;
    u32 count;
    u8 pad_0x14[0x14];

    // The time of `level` (the entry past the last when it has none).
    f32 Find(u32 level) const {
        u64 i = 0;
        for (u64 n = count; i != n; ++i)
            if (keys[i] == level)
                break;
        return values[i];
    }
};

struct UnkRushRecord_ldca630 {
    UnkRushTimes_ldca630 times[4];
    u64 field_0xa0;
};

struct UnkRush_ldca630 {
    u8 pad_0x0[0xb8];
    bool started;     // 0xb8
    bool dread_rush;  // 0xb9
    bool single;      // 0xba: one level only
    bool survival;    // 0xbb
    f32 time_left;    // 0xbc
    s32 field_0xc0;
    f32 field_0xc4;
    f32 field_0xc8;
    f32 field_0xcc;
    s32 wins;  // 0xd0
    u8 pad_0xd4[4];
    UnkRushItems_ldca630 items;  // 0xd8
    u32 level;                   // 0x100
    u8 pad_0x104[0x110 - 0x104];
    UnkRushLevel_ldca630 levels[13];  // 0x110
    UnkRushScore_ldca630 scores[13];  // 0x998
    u8 pad_0xa34[4];
    f64 time;  // 0xa38
    u8 pad_0xa40[0xa68 - 0xa40];
    UnkRushRecord_ldca630 boss_rush_record;   // 0xa68
    UnkRushRecord_ldca630 dread_rush_record;  // 0xb10
    u8 pad_0xbb8[0xc74 - 0xbb8];
    s32 runs;  // 0xc74
    u8 pad_0xc78[0xdf4 - 0xc78];
    bool failed;  // 0xdf4
    u8 pad_0xdf5[3];
    u8 screen[0x13e8 - 0xdf8];  // 0xdf8
    f32 shown_time;             // 0x13e8

    bool IsSurvival() const { return started && survival; }
    bool IsSingle() const { return started && single; }
    bool IsFullRush() const { return !started || (!survival && !single); }

    // The record of the kind of rush that runs.
    const UnkRushRecord_ldca630& CurrentRecord() const {
        return started && dread_rush ? dread_rush_record : boss_rush_record;
    }
};
static_assert(__builtin_offsetof(UnkRush_ldca630, scores) == 0x998, "layout");
static_assert(__builtin_offsetof(UnkRush_ldca630, time) == 0xa38, "layout");
static_assert(__builtin_offsetof(UnkRush_ldca630, shown_time) == 0x13e8, "layout");

struct UnkSurvivalConfiguration_ldcbf64;
void fn_7100dcbf64(UnkSurvivalConfiguration_ldcbf64* self, u32 stage, f32* damage, f32* life);

// How far a run got.
struct UnkRushResult_ldca630 {
    f32 time;
    s32 wins;
};

// What the player carries.
struct UnkSupplies_ldca630 {
    f32 life;
    f32 max_life;
    f32 missiles;
    f32 max_missiles;
    f32 bombs;
    f32 max_bombs;

    void Clear() {
        life = 0.0f;
        max_life = 0.0f;
        missiles = 0.0f;
        max_missiles = 0.0f;
        bombs = 0.0f;
        max_bombs = 0.0f;
    }
};


struct UnkScreenSettings_ldca630 {
    s32 runs;
    f32 total_time;
    bool single;
    bool failed;
    f32 penalty;
    s32 level_count;
    UnkRushResult_ldca630 result;
    s32 level;
    f32 previous_time;
    bool first;
    f32 best_time;
    bool survival;
    UnkSupplies_ldca630 previous;
    UnkSupplies_ldca630 current;
    f32 bonus[3];

    UnkScreenSettings_ldca630() {
        runs = 0;
        total_time = 0.0f;
        single = false;
        failed = false;
        level_count = 12;
        penalty = 0.0f;
        result.time = 0.0f;
        result.wins = 0;
        level = 0;
        previous_time = 0.0f;
        first = false;
        best_time = -1.0f;
        survival = false;
        previous.Clear();
        current.Clear();
        bonus[1] = -1.0f;
        bonus[0] = -1.0f;
        bonus[2] = -1.0f;
    }
};
static_assert(sizeof(UnkScreenSettings_ldca630) == 0x6c, "layout");

// Truncates toward zero.
static inline f32 Trunc(f32 value) {
    return value > 0.0f ? __builtin_floorf(value) : __builtin_ceilf(value);
}

static inline void ReadLife(UnkRush_ldca630* self, u32 level, f32* life, f32* max_life) {
    fn_7100dcbf64(reinterpret_cast<UnkSurvivalConfiguration_ldcbf64*>(self), level, life, max_life);
}

static inline f32 Positive(f32 value) {
    return !(value < 0.0f) ? value : 0.0f;
}

static inline const CStrId& NameOf(const UnkPropertyEx<>& item) {
    return reinterpret_cast<const CStrId&>(item.name);
}

// The amount of `item` in the list, or zero.
static inline f32 AmountOf(const UnkRushItems_ldca630& items, const UnkPropertyEx<>& item) {
    for (UnkRushItem_ldca630 *it = items.data, *end = items.data + items.count; it != end; ++it)
        if (it->item->GetName().data == NameOf(item).data)
            return it->amount;
    return 0.0f;
}

static inline void SetBombs(UnkSupplies_ldca630& supplies, const UnkRushLevel_ldca630& level) {
    supplies.bombs = supplies.max_bombs = AmountOf(level.rewards, g_unk_717275a298);
}

// The missiles a level is started with: the run's own in a survival run.
static inline void SetMissiles(UnkSupplies_ldca630& supplies, UnkRush_ldca630* self, u32 level) {
    supplies.missiles = -1.0f;
    supplies.max_missiles = -1.0f;
    const UnkRushItems_ldca630& items = self->survival ? self->items : self->levels[level].supplies;
    for (UnkRushItem_ldca630 *it = items.data, *end = items.data + items.count; it != end; ++it) {
        if (it->item->GetName().data == NameOf(g_unk_717275a1d8).data)
            supplies.missiles = it->amount;
        else if (it->item->GetName().data == NameOf(g_unk_717275a218).data)
            supplies.max_missiles = it->amount;
    }
}

// What the player carries, as the items of a run say.
static inline void ReadSupplies(const UnkRushItems_ldca630& items, f32* missiles, f32* max_missiles, f32* life,
                                f32* max_life) {
    for (UnkRushItem_ldca630 *it = items.data, *end = items.data + items.count; it != end; ++it) {
        if (it->item->GetName().data == NameOf(g_unk_717275a1d8).data)
            *missiles = it->amount;
        else if (it->item->GetName().data == NameOf(g_unk_717275a218).data)
            *max_missiles = it->amount;
        else if (it->item->GetName().data == NameOf(g_unk_717275a118).data)
            *life = it->amount;
        else if (it->item->GetName().data == NameOf(g_unk_717275a058).data)
            *max_life = it->amount;
    }
}

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

static inline void ReadItem(CBlackboard* blackboard, UnkPropertyEx<>& item, f32* out) {
    const CGameBBPropID& name = Qid(item);
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, g_unk_71727bdb90))
        fn_7100395b34(section, &name, out);
}

void fn_7100dca630(UnkRush_ldca630* self, bool starting) {
    UnkScreenSettings_ldca630 settings;
    settings.result.time = self->IsSurvival() ? self->time_left : Trunc((f32)self->time);
    settings.survival = self->IsSurvival();
    settings.single = self->IsSingle();
    settings.total_time = Trunc((f32)self->time);
    settings.level = self->level;
    settings.runs = self->runs;
    settings.failed = self->failed;
    if (self->IsSingle())
        settings.level = self->level - 1;

    if (starting) {
        settings.result.wins = 0;
        settings.first = true;
        if (self->IsSurvival()) {
            if (Tunables().field_0x1e0 > 0 || Tunables().field_0x1d8 > 1)
                settings.first = false;
            settings.current.bombs = 0.0f;
            settings.current.max_bombs = 0.0f;
            ReadSupplies(self->items, &settings.current.missiles, &settings.current.max_missiles,
                         &settings.current.life, &settings.current.max_life);
        } else {
            u32 level = (s32)self->level > 1 ? self->level : 1;
            SetBombs(settings.current, self->levels[level]);
            ReadLife(self, level, &settings.current.life, &settings.current.max_life);
            SetMissiles(settings.current, self, level);
        }
    } else {
        settings.result.wins = self->wins;
        if (settings.survival) {
            if (settings.level == 12)
                settings.level = 0;
        } else if (settings.failed) {
            --settings.level;
        }
        settings.previous_time = Positive(self->shown_time);
        settings.first = self->single ? false : self->survival ? self->wins == 0 : (s32)self->level < 2;
        settings.best_time = -1.0f;
        if (self->IsSurvival()) {
            u32 level = (s32)self->level > 11 ? 1 : self->level + 1;
            SetBombs(settings.current, self->levels[level]);
            CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
            ReadItem(blackboard, g_unk_717275a1d8, &settings.current.missiles);
            ReadItem(blackboard, g_unk_717275a218, &settings.current.max_missiles);
            ReadItem(blackboard, g_unk_717275a118, &settings.current.life);
            ReadItem(blackboard, g_unk_717275a058, &settings.current.max_life);
        } else if (settings.failed) {
            u32 level = self->level;
            SetBombs(settings.current, self->levels[level]);
            f32 life;
            ReadLife(self, level, &life, &settings.current.max_life);
            settings.current.life = self->scores[level].life;
            SetMissiles(settings.current, self, level);
        } else {
            u32 level = self->level + 1;
            SetBombs(settings.current, self->levels[level]);
            ReadLife(self, level, &settings.current.life, &settings.current.max_life);
            SetMissiles(settings.current, self, level);
        }
        settings.previous.Clear();
        settings.bonus[0] = self->field_0xc4;
        settings.bonus[1] = self->field_0xc8;
        settings.bonus[2] = self->field_0xcc;
        if (self->IsFullRush()) {
            const UnkRush_ldca630* manager = reinterpret_cast<const UnkRush_ldca630*>(g_unk_71726bc570);
            const UnkRushTimes_ldca630& times = manager->CurrentRecord().times[1];
            if (times.count != 0) {
                if (settings.level == 0)
                    settings.best_time = 0.0f;
                else
                    settings.best_time = times.Find(settings.level);
            }
        }
    }

    self->shown_time = settings.result.time;
    if (self->IsFullRush() && self->failed) {
        settings.result.time = self->shown_time - Tunables().penalty;
        settings.penalty = Tunables().penalty;
    }
    fn_7100dd3394(reinterpret_cast<UnkOwner_ldd3394*>(self->screen),
                  reinterpret_cast<const UnkSettings_ldd3394*>(&settings));
}
