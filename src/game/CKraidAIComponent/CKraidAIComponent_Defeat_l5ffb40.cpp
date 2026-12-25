// CKraidAIComponent unit: what the component does when Kraid is defeated. It posts the "defeated"
// message, runs the base handler (fn_71003aea40), picks the cutscene player for the way Kraid died and hands the AI
// manager that cutscene player, unregistering when the manager does not take it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkMlogMessage_b42a1.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::global::CStrId;

struct UnkKraidCounted_l5ffb40 : base::RefCounted {
    UnkWeakTarget* target;  // 0x10
};

// A link to a target, resolved from the source on first use (state 1 -> 2).
struct UnkKraidLazyLink_l5ffb40 {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38

    UnkWeakTarget* Target() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        UnkKraidCounted_l5ffb40* counted = static_cast<UnkKraidCounted_l5ffb40*>(handle.ptr);
        return counted ? counted->target : nullptr;
    }
};

struct UnkKraidListenerList_l5ffb40 {
    u8 raw[0x10];
};

// The manager as seen here: the list its death listener joins.
struct UnkKraidManager_l5ffb40 {
    u8 pad_0x0[0x24a8];
    UnkKraidListenerList_l5ffb40 listeners_0x24a8;
};

struct UnkKraidPart_l5ffb40 {
    u8 pad_0x0[0x503];
    bool field_0x503;
};

struct UnkKraidTargetActor_l5ffb40 {
    u8 pad_0x0[0x200];
    UnkKraidPart_l5ffb40* part;  // 0x200
};

struct UnkKraidAI_l5ffb40 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14d80 - 0x38];
    UnkKraidLazyLink_l5ffb40 wpDeadCutScenePlayer;                 // 0x14d80
    UnkKraidLazyLink_l5ffb40 wpDeadFromZiplineOrMBCutscenePlayer;  // 0x14dc0
    u8 field_0x14e00;
    u8 pad_0x14e01[0x4f];
    UnkLinkList* death_listener;  // 0x14e50
};
static_assert(__builtin_offsetof(UnkKraidAI_l5ffb40, field_0x14e00) == 0x14e00, "");
static_assert(__builtin_offsetof(UnkKraidAI_l5ffb40, death_listener) == 0x14e50, "");

struct UnkSideFound_b49;

static inline UnkMlogMessage_b42a1 MlogMessage(CStrId text) { return UnkMlogMessage_b42a1(text); }

static inline UnkKraidManager_l5ffb40* Manager() {
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return reinterpret_cast<UnkKraidManager_l5ffb40*>(m);
}

static inline void Unlink(UnkLinkList** slot) {
    if (*slot) {
        fn_71002aeb9c(*slot, slot);
        *slot = nullptr;
    }
}

static inline void Listen(UnkLinkList** slot, UnkKraidListenerList_l5ffb40 UnkKraidManager_l5ffb40::*listeners) {
    UnkKraidManager_l5ffb40* manager = Manager();
    Unlink(slot);
    UnkLinkList* list = reinterpret_cast<UnkLinkList*>(&(manager->*listeners));
    *slot = list;
    fn_71002af070(list, slot);
}

// Hands the AI manager the death's cutscene player; drops the listener again when the manager does not take it.
static inline void WatchDeath(UnkKraidAI_l5ffb40* self, UnkWeakTarget* target, f32 time) {
    if (!target)
        return;
    Listen(&self->death_listener, &UnkKraidManager_l5ffb40::listeners_0x24a8);
    if (!fn_7100da9018(reinterpret_cast<UnkTimedRef*>(Manager()), target, time))
        Unlink(&self->death_listener);
}

void fn_71005ffb40(UnkKraidAI_l5ffb40* self, void* arg) {
    UnkMlogMessage_b42a1 message = MlogMessage(CStrId("#MLOG_DEFEAT_BOSS_KRAID", true));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128, &message);
    fn_71003aea40(reinterpret_cast<UnkBossAIComponent*>(self), arg);

    UnkAnimationComponent* animation =
        static_cast<UnkAnimationComponent*>(fn_7100d7c990(self->owner)->field_0x220);
    bool launcher = animation && fn_710117b348(animation, fn_7100c4041c());
    UnkAnimationComponent* owner_animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    bool zipline = owner_animation &&
                   fn_710117ae38(owner_animation, StringCrc64("sgrabsamuskraid_zipline_death", 0x1d), false);

    bool grab = launcher;
    if (!zipline)
        grab |= self->field_0x14e00 != 0;
    UnkWeakTarget* target = nullptr;
    if (grab || g_unk_71726bc570->field_0xb8) {
        target = self->wpDeadFromZiplineOrMBCutscenePlayer.Target();
        if (self->wpDeadCutScenePlayer.Target()) {
            if (void* cutscene = fn_71004067a4(self->wpDeadFromZiplineOrMBCutscenePlayer.Target()))
                fn_71007a9268(static_cast<UnkSideFound_b49*>(cutscene), self->wpDeadCutScenePlayer.Target());
            UnkModeFlags* mode = g_unk_71726bc570;
            // The flag at +0xba lies in the header's unknown bytes.
            if (mode->field_0xb8 && mode->unk_0xb9[1] && self->wpDeadCutScenePlayer.Target()) {
                auto* actor =
                    static_cast<UnkKraidTargetActor_l5ffb40*>(fn_71004067a4(self->wpDeadCutScenePlayer.Target()));
                if (actor && actor->part)
                    actor->part->field_0x503 = false;
            }
        }
    } else if (self->wpDeadCutScenePlayer.Target()) {
        target = self->wpDeadCutScenePlayer.Target();
    }

    WatchDeath(self, target, (launcher || zipline) ? 0.0f : 0.26f);
}
