// UnkTU2544 (boss rush survival configuration): finds the object the configuration works on, from the team
// manager's target or else by mode, and returns null when its state is 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/GameLinkVector.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU695.h"
#include "types.h"

struct UnkNodeSet695_b43a1;

struct UnkSurvivalState_ca218 {
    u8 pad_0x0[0x70];
    s32 state;
};

struct UnkSurvivalObject_ca218 {
    u8 pad_0x0[0x1b8];
    UnkSurvivalState_ca218* field_0x1b8;
};

struct UnkCentralUnit_ca218 {
    u8 pad_0x0[0x438];
    CGameLink<CEntity> wpCentralUnitAI;
};

struct UnkTeamTargets_ca218 {
    u8 pad_0x0[0x10];
    UnkSurvivalObject_ca218* field_0x10;
};

struct UnkTeamManagerView_ca218 {
    u8 pad_0x0[0x100];
    UnkTeamTargets_ca218* field_0x100;
};

struct UnkSurvivalHolder_ca218 {
    u8 pad_0x0[0x30];
    UnkSurvivalObject_ca218* field_0x30;
};

struct UnkSurvivalConfig_ca218 {
    u8 pad_0x0[0x100];
    u32 mode;
};

static inline char* TeamManager() {
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    return manager;
}

static inline UnkDoorRegistry_b61* DoorRegistry() {
    UnkDoorRegistry_b61* registry = g_unk_71726bee10;
    if (!registry) {
        registry = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
        fn_7100ddb6dc(registry);
        g_unk_71726bee10 = registry;
    }
    return registry;
}

static inline UnkManager_71726af468* Manager() {
    UnkManager_71726af468* m = g_unk_71726af468;
    if (!m) {
        m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return m;
}

UnkSurvivalObject_ca218* fn_7100dca218(UnkSurvivalConfig_ca218* self) {
    UnkTeamTargets_ca218* targets = reinterpret_cast<UnkTeamManagerView_ca218*>(TeamManager())->field_0x100;
    UnkSurvivalObject_ca218* object = nullptr;
    if (targets)
        object = targets->field_0x10;
    if (!object) {
        u32 mode = self->mode;
        if (mode == 8 || mode == 5) {
            auto* node = reinterpret_cast<UnkSurvivalHolder_ca218*>(
                fn_7100475564(reinterpret_cast<UnkNodeSet695_b43a1*>(reinterpret_cast<char*>(Manager()) + 0x228)));
            if (!node)
                return nullptr;
            object = node->field_0x30;
        } else if ((mode | 8) == 0xb) {
            UnkCentralUnit* unit = fn_7100ddb768(reinterpret_cast<UnkUnit2547*>(DoorRegistry()));
            if (!unit)
                return nullptr;
            UnkTeamTargets_ca218** link = reinterpret_cast<UnkTeamTargets_ca218**>(
                fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(
                    &reinterpret_cast<UnkCentralUnit_ca218*>(unit)->wpCentralUnitAI)));
            if (!*link)
                return nullptr;
            object = (*link)->field_0x10;
        } else {
            return nullptr;
        }
        if (!object)
            return nullptr;
    }
    UnkSurvivalState_ca218* state = object->field_0x1b8;
    if (!state)
        return object;
    return state->state == 2 ? nullptr : object;
}
