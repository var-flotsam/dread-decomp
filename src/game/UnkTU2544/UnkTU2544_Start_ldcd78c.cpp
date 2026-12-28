// UnkTU2544 (boss rush survival configuration): starts the current stage. Resets the sound, the screen effects
// and the player's value for the stage, then sets up what stages 3 and 12 need, and wakes the HUD.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/snd/CSoundSystem.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkActionSend.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkPlayer.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU315.h"
#include "game/UnkTU341.h"
#include "game/UnkVec_710048a194.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

f32 fn_7100108074(UnkSoundMgr* self);

__attribute__((visibility("hidden"))) extern CStrId g_unk_71727bdb98;

// The game's mode holder (the game manager's +0x498).
struct UnkModeHolder_ldcd78c;
struct UnkModeHolderVtable_ldcd78c {
    void* pad_0x0[13];
    bool (*is_ready)(UnkModeHolder_ldcd78c* self);  // 0x68
    void (*prepare)(UnkModeHolder_ldcd78c* self);   // 0x70
};
struct UnkModeHolder_ldcd78c {
    UnkModeHolderVtable_ldcd78c* vtable;
};

// The player's object at +0x1b8.
struct UnkPlayerValue_ldcd78c {
    void** vtable;
    void SetValue(f32 value, bool flag) {
        reinterpret_cast<void (*)(UnkPlayerValue_ldcd78c*, f32, bool)>(vtable[0x168 / 8])(this, value, flag);
    }
};

// The boss the team manager targets.
struct UnkBossTarget_ldcd78c {
    void** vtable;
    u8 pad_0x8[0x238];
    ReflectedObject* ai;  // 0x240

    void SetPosition(const base::math::CVector3D* position, bool flag) {
        reinterpret_cast<void (*)(UnkBossTarget_ldcd78c*, const base::math::CVector3D*, bool)>(vtable[0xd0 / 8])(
            this, position, flag);
    }
};

struct UnkTeamTargets_ldcd78c {
    u8 pad_0x0[0x10];
    UnkBossTarget_ldcd78c* target;
};

struct UnkTeamManagerView_ldcd78c {
    u8 pad_0x0[0x100];
    UnkTeamTargets_ldcd78c* targets;
};

struct UnkHud_ldcd78c {
    void** vtable;
    void Show(bool flag) { reinterpret_cast<void (*)(UnkHud_ldcd78c*, bool)>(vtable[0x1e0 / 8])(this, flag); }
};

struct UnkStage_ldcd78c {
    u8 pad_0x0[0x18];
    CStrId name;  // 0x18
    u8 pad_0x20[0x88];
};
static_assert(sizeof(UnkStage_ldcd78c) == 0xa8, "UnkStage_ldcd78c");

struct UnkStageValue_ldcd78c {
    f32 start;
    f32 current;
    f32 field_0x8;
};

struct UnkModeFlags;

struct UnkSurvivalConfig_ldcd78c {
    u8 pad_0x0[0xb8];
    bool active;
    u8 pad_0xb9[0x47];
    s32 stage;  // 0x100
    u8 pad_0x104[0x1c];
    UnkStage_ldcd78c stages[13];  // 0x120, by stage
    UnkStageValue_ldcd78c values[12];  // 0x9a8, by stage - 1
    u8 pad_0xa38[0x9b4];
    f32 volume;  // 0x13ec
};
static_assert(__builtin_offsetof(UnkSurvivalConfig_ldcd78c, stages) == 0x120, "stages");
static_assert(__builtin_offsetof(UnkSurvivalConfig_ldcd78c, values) == 0x9a8, "values");
static_assert(__builtin_offsetof(UnkSurvivalConfig_ldcd78c, volume) == 0x13ec, "volume");

static inline UnkTeamManagerView_ldcd78c* TeamManager() {
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    return reinterpret_cast<UnkTeamManagerView_ldcd78c*>(manager);
}

static inline bool IsBossAI(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71003ab524());
}

static inline ReflectedObject* AsBossAI(ReflectedObject* object) {
    return object && IsBossAI(object) ? object : nullptr;
}

// The entity registered under `name`.
static inline UnkWeakTarget* FindEntity(UnkGameManager* manager, const CStrId& name, u32 flags) {
    u64 key = name.data->Key();
    alignas(8) u32 flags_copy = flags;
    return fn_7100debbc8(manager, &key, &flags_copy);
}

// The object registered under `name`.
static inline void* FindObject(UnkGameManager* manager, const CStrId& name, u32 flags) {
    u64 key = name.data->Key();
    alignas(8) u32 flags_copy = flags;
    return fn_7100deba8c(manager, &key, &flags_copy);
}

void fn_7100dcd78c(UnkModeFlags* flags) {
    UnkSurvivalConfig_ldcd78c* self = reinterpret_cast<UnkSurvivalConfig_ldcd78c*>(flags);
    if (!self->active)
        return;
    if (self->stage < 1 || self->stage > 12)
        return;

    auto* mode = static_cast<UnkModeHolder_ldcd78c*>(g_unk_7101d47310->field_0x498);
    if (mode->vtable->is_ready(mode)) {
        mode = static_cast<UnkModeHolder_ldcd78c*>(g_unk_7101d47310->field_0x498);
        mode->vtable->prepare(mode);
    }

    self->volume = fn_7100108074(g_unk_7101d4d820);
    fn_710010806c(g_unk_7101d4d820, 0.0f);

    u32 stage = self->stage;
    fn_710105383c(g_unk_7101d47310->field_0x1040);
    {
        UnkVec_710048a194 position;
        position.xy = 0;
        position.z = 0;
        fn_7101053850(g_unk_7101d47310->field_0x1040, &position, 1, 0.0f, 1.0f);
    }
    if (self->stages[stage].name.data == &g_string_pool->empty) {
        base::math::CVector3D color;
        color.x = 0.0f;
        color.y = 0.0f;
        color.z = 0.0f;
        fn_7101053c14(g_unk_7101d47310->field_0x1040, 0.01f, 0.3f, &color, 1.0f);
    }

    if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
        if (auto* value = reinterpret_cast<UnkPlayerValue_ldcd78c*>(player->ammo)) {
            UnkStageValue_ldcd78c& entry = self->values[self->stage - 1];
            value->SetValue(entry.current, true);
            entry.current = entry.start;
        }
    }

    UnkTeamTargets_ldcd78c* targets = TeamManager()->targets;
    UnkBossTarget_ldcd78c* target = targets ? targets->target : nullptr;
    switch (stage) {
    case 12: {
        {
            base::math::CVector3D position;
            position.z = 0.0f;
            position.x = 5430.26f;
            position.y = 2100.0f;
            target->SetPosition(&position, true);
        }

        if (UnkWeakTarget* entity =
                FindEntity(g_unk_7101d47310, g_unk_71727bdb98,g_unk_71727bebb8))
            fn_7100232864(reinterpret_cast<UnkEntityState*>(entity), false);
        fn_7100219c6c(g_unk_7101d47300, false, 0xcd6e940fddea7835, 0, false);

        if (target->ai && IsBossAI(target->ai))
            fn_71003aff64(reinterpret_cast<UnkCoreXAI_A2_b73*>(AsBossAI(target->ai)), 1, 1);
        break;
    }
    case 3: {
        void* found = FindObject(g_unk_7101d47310, CStrId("ev_entercu_cv_001", true),g_unk_71727bebb8);
        if (found) {
            if (UnkWeakTarget* animation = fn_71007e4924(found))
                UnkSendAction(animation, StringCrc64("close", 5), 0xf4061ff25a2163d6, 2, g_action_blend_time_zero,
                              g_anim_time_ref_end, base::global::timeline::AllLayers().bits);
        }
        break;
    }
    }

    if (UnkIngameMenuHud* hud = fn_7100deac84(g_unk_7101d47310)->field_0x2d0)
        reinterpret_cast<UnkHud_ldcd78c*>(hud)->Show(false);
}
