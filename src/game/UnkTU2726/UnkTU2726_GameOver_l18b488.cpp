// Unit 2726 (gui/scripts/msemenu_ingame.lua): what the in-game menu does once the player's death has played.
// The script's death overrides choose between settling back (fn_710118ba9c) and fading out (fn_710118bd58)
// with the death music.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../../src/game_s7/PropertyBagS7.h"
#include "../../../src/game_s7/UnkIter.h"
#include "base/DeferredSet.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "game/CBossAIComponent.h"
#include "game/CCameraComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkMusicMode.h"
#include "game/UnkPlayerLifeTunable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU315.h"
#include "game/UnkTU39.h"
#include "game/UnkTU56.h"
#include "game/UnkWeakRefAt.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;

struct UnkIngameMenu_l18ba9c;
struct Unk1_710118bd58;
void fn_710118ba9c(UnkIngameMenu_l18ba9c* self);
void fn_710118bd58(Unk1_710118bd58* self);

inline const UnkMask& UnkMaskNone4() {
    static UnkMask s asm("g_unk_71727bdf70");
    return s;
}
inline const UnkMask& UnkMaskAll4() {
    static UnkMask s asm("g_unk_71727bdf60")(~UnkMaskNone4().bits & 0xf);
    return s;
}

struct UnkIngameMenu_l18b488 {
    u8 pad_0x0[0x260];
    u32 field_0x260;
};

// A GUI composition with its shown flag, and the game manager's reference to one.
struct UnkComposition_l18b488 {
    u8 pad_0x0[0xb4];
    bool shown;
};
struct UnkCompositionRef_l18b488 {
    u8 pad_0x0[0x10];
    UnkComposition_l18b488* object;
};
void fn_7100b890b0(UnkComposition_l18b488* self, void* action);

struct UnkScenario_l18b488 {
    u8 pad_0x0[0x928];
    bool field_0x928;
};

struct UnkGame_l18b488 {
    u8 pad_0x0[0x608];
    UnkScenario_l18b488* scenario;  // 0x608
    u8 pad_0x610[0x2258 - 0x610];
    UnkCompositionRef_l18b488* popup;  // 0x2258
    u8 pad_0x2260[0x10];
    UnkCompositionRef_l18b488* message;  // 0x2270
    u8 pad_0x2278[0x24f8 - 0x2278];
    base::DeferredSet<base::DeferredCallback<bool>> callbacks;  // 0x24f8

    void Notify(bool value) { fn_71000303c0(&callbacks, &value); }
};

struct UnkLife_l18b488 {
    u8 pad_0x0[0x6c];
    bool field_0x6c;
};
struct UnkEnemy_l18b488 {
    u8 pad_0x0[0x1b8];
    UnkLife_l18b488* life;
};

// The team manager's reference to the enemy fought: a weak handle, typed.
struct UnkEnemyRef_l18b488 {
    u8 pad_0x0[0x10];
    UnkEnemy_l18b488* object;
};
struct UnkTeamManager_l18b488 {
    u8 pad_0x0[0x100];
    UnkEnemyRef_l18b488* enemy;

    bool HasEnemy() const { return enemy && enemy->object; }
};

struct UnkHandleRef_l18b488 {
    WeakHandle* p;
    UnkHandleRef_l18b488() : p(nullptr) {}
    ~UnkHandleRef_l18b488() {
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
    // Refers to what the weak reference in `other` does.
    template <u32 Offset>
    void Refer(const UnkWeakRefAt<Offset>* other) {
        AssignRef(&p, fn_7100d78378(other->ref ? other->ref->target : nullptr));
    }
    UnkEnemy_l18b488* Get() const { return p ? reinterpret_cast<UnkEnemy_l18b488*>(p->target) : nullptr; }
};

static inline UnkGame_l18b488* Game() {
    return reinterpret_cast<UnkGame_l18b488*>(g_unk_7101d47310);
}

// The team manager, created on first use.
static inline UnkTeamManager_l18b488* TeamManager() {
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    return reinterpret_cast<UnkTeamManager_l18b488*>(manager);
}

// The music manager, created on first use.
static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

// The record whose key is `key`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l18b488(PropertyBag& results, u64 key) {
    PropertyRecord* records = results.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[results.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

void fn_710118b488(UnkIngameMenu_l18b488* self, bool revive) {
    bool game_over = !revive;
    if (!revive) {
        PropertyBag results;
        if (CallScriptFunctionByName(&results, "CurrentScenario.GetOnDeathOverrides", g_empty_text)) {
            PropertyRecord* it = FindRecord_l18b488(results, 0x8ef380f15879e7e5);
            if (it != &results.records.data[results.records.count] && it->kind == 'b') {
                CRntFile_Seek(&results.stream, it->position, 0);
                fn_710007c70c(&results.stream, &game_over, 1);
            }
        }
    }
    Game()->Notify(true);

    if (game_over) {
        if (CCameraComponent* cameras = fn_7100defcec(g_unk_7101d47310))
            fn_71010e4168(cameras, &GameManagerIdTable().field_0xd78, false);
        if (self->field_0x260 == 0) {
            UnkHandleRef_l18b488 enemy;
            if (TeamManager()->HasEnemy())
                enemy.Refer(reinterpret_cast<UnkWeakRefAt<0x100>*>(TeamManager()));
            if (enemy.Get() && enemy.Get()->life)
                enemy.Get()->life->field_0x6c = true;

            fn_710118bd58(reinterpret_cast<Unk1_710118bd58*>(self));
            fn_7100df6c78(g_unk_7101d47310, 1.0f, 0.0f);
            if (!Game()->scenario || Game()->scenario->field_0x928) {
                void* music = MusicManager();
                f32 fade = g_tunable_player_life_component.fOnDeathMusicsFade;
                fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMaskAll4(),
                              UnkMaskOf<UnkMusicMaskTag>::All(), fade);
                fn_7100108afc(g_unk_7101d4d820, 0, g_tunable_player_life_component.fOnDeathMusicsFade, 0.0f);
                fn_7100fdb9e0(static_cast<UnkMgr_0xf18*>(MusicManager()), 1, true, -1.0f, 0.0f);

                music = MusicManager();
                CRntString name("death");
                UnkMusicMode mode;
                mode.kind = 0xc;
                fn_7100fd90d8(0.0f, 0.0f, music, &name, 7, &mode, 0, 0, nullptr);
            }
            if (UnkCompositionRef_l18b488* popup = Game()->popup) {
                if (popup->object && popup->object->shown)
                    fn_7100b60190(reinterpret_cast<UnkPopUpComposition_ovb0085*>(popup->object), nullptr);
            }
            if (UnkCompositionRef_l18b488* message = Game()->message) {
                if (message->object && message->object->shown)
                    fn_7100b890b0(message->object, nullptr);
            }
            fn_7100218a1c(g_unk_7101d47300, true);
            Game()->Notify(true);
        }
    } else {
        fn_710118ba9c(reinterpret_cast<UnkIngameMenu_l18ba9c*>(self));
    }
}
