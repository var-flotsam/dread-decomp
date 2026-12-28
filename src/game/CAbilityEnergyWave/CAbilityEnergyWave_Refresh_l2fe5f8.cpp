// CAbilityEnergyWave unit: counts the time its abilities stay blocked down and refreshes whether its
// abilities may act, telling each ability when that changes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbility.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/CInputComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTimelineComponent.h"
#include "reflected/CCharClassIgnoreAbilityActivationTrack.h"
#include "base/global/CStrId.h"

using base::global::CStrId;

void fn_71002fddd4(char* p0, u32 p1);
char* fn_7100a0a2d0();
bool fn_710097a56c(char* p0);
void* AllocateObject(u64 size, u32 flags);
extern const u64 g_unk_7101648d38;

struct UnkManager {
    u8 unk_0x0[0x110];
    u32 ready;
};

// What the player's +0x1f8 points to, as far as this function reads it.
struct UnkTrackedSub {
    u8 pad_0x0[0x10];
    void* field_0x10;
};
struct UnkTracked {
    u8 pad_0x0[0x230];
    UnkTrackedSub* field_0x230;
};

// Sets the pending flag and tells every ability of the component about it when it changes.
static inline void SetAbilitiesFlag(CAbilityComponent* self, bool value, bool notify) {
    if (value == self->field_0xd2)
        return;
    self->field_0xd2 = value;
    for (CAbility **it = self->begin(), **end = self->end(); it != end; ++it) {
        CAbility* ability = *it;
        fn_71002f8848(ability);
        if (notify)
            ability->Virtual(0xa0, true);
    }
}

// The manager's state read as a signed word.
struct UnkManagerState_l2fe5f8 {
    u8 pad_0x0[0x110];
    s32 ready;
};
static inline bool IsReady(const UnkManager* manager) {
    return reinterpret_cast<const UnkManagerState_l2fe5f8*>(manager)->ready != 0;
}

// Whether the player may use its abilities now.
static inline bool PlayerAbilitiesAllowed() {
    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    UnkAnimationComponent* charClass = static_cast<UnkAnimationComponent*>(player->field_0x220);
    if (charClass && fn_710117b348(charClass, CCharClassIgnoreAbilityActivationTrack::refl_GetClass()))
        return false;
    UnkInputComponent* input = static_cast<UnkInputComponent*>(player->field_0x1d8);
    if (input && fn_710087238c(input) &&
        !fn_71008723f4(input, reinterpret_cast<const CStrId*>(fn_7100a0a2d0()))) {
        UnkManager* manager = g_unk_7101d47360;
        if (!manager) {
            manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
            fn_7100ee1f34(manager);
            g_unk_7101d47360 = manager;
        }
        u32 ready = IsReady(manager);
        if (!manager->ready) {
            UnkTracked* tracked = static_cast<UnkTracked*>(player->field_0x1f8);
            if (!tracked)
                return false;
            const bool tracking = (tracked->field_0x230 && tracked->field_0x230->field_0x10) ||
                       fn_710097a56c(reinterpret_cast<char*>(tracked));
            if (!(tracking | ready))
                return false;
        }
    }
    if (fn_7100ded930(g_unk_7101d47310))
        return false;
    return g_unk_7101d47310->pad_0x4a0[0] == 0;
}

void fn_71002fe5f8(CAbilityComponent* self, f32 dt) {
    bool value;
    bool notify;
    if (self->blocked_time > 0) {
        self->blocked_time -= dt;
        if (self->blocked_time <= 0) {
            fn_71002fddd4(reinterpret_cast<char*>(self), 1);
            if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310))
                fn_7100d7c828(reinterpret_cast<UnkActor*>(player), &g_unk_7101648d38, false);
        }
        fn_7100dec788(g_unk_7101d47310);
        value = false;
        notify = true;
    } else {
        value = PlayerAbilitiesAllowed();
        notify = false;
    }
    SetAbilitiesFlag(self, value, notify);
}
