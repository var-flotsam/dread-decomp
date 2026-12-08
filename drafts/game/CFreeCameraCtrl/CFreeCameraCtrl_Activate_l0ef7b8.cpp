// CFreeCameraCtrl unit (tools/tu_map.py): activation. Tells the render manager, the sub-area manager
// (event 8, when the flag at +0x200 is set), then places the player at the camera's x/y; with a movement
// component it is reset and its prop sent an action in mode 1, else the player is turned. Names and
// layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkCameraEvent_b0058.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkManager;
void fn_7100eecf7c(void* manager, bool on, const UnkCameraEvent_b0058* event);
void fn_7100219dc8(UnkRenderManager* manager);

struct UnkRefl_fn_7100d78508;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100d78508>(void*);

struct UnkVec3_l0ef7b8 {
    f32 x;
    f32 y;
    f32 z;

    UnkVec3_l0ef7b8() = default;
    UnkVec3_l0ef7b8(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
};

struct UnkCamPlayer_l0ef7b8 {
    void** vtable;
    u8 pad_0x8[0x5c - 0x8];
    UnkVec3_l0ef7b8 position;

    void SetPosition(const UnkVec3_l0ef7b8* pos, bool flag) {
        reinterpret_cast<void (*)(UnkCamPlayer_l0ef7b8*, const UnkVec3_l0ef7b8*, bool)>(vtable[0xd0 / 8])(this, pos, flag);
    }
    void SetRotation(const UnkVec3_l0ef7b8* rot, bool flag) {
        reinterpret_cast<void (*)(UnkCamPlayer_l0ef7b8*, const UnkVec3_l0ef7b8*, bool)>(vtable[0xd8 / 8])(this, rot, flag);
    }
};

struct UnkFreeCameraCtrl_l0ef7b8 {
    u8 pad_0x0[0x38];
    f32 field_0x38;
    f32 field_0x3c;
    u8 pad_0x40[0x200 - 0x40];
    bool field_0x200;
};

struct UnkCamId_l0ef7b8 {
    u8 pad_0x0[0x30];
    u64 hash;
};

// The sub-area manager, created on first use.
static inline void* SubAreaManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return manager;
}

void fn_71010ef7b8(UnkFreeCameraCtrl_l0ef7b8* self) {
    fn_7100219dc8(g_unk_7101d47300);
    if (self->field_0x200) {
        void* manager = SubAreaManager();
        UnkCameraEvent_b0058 event;
        event.kind = 8;
        fn_7100eecf7c(manager, false, &event);
    }
    UnkCamPlayer_l0ef7b8* player = reinterpret_cast<UnkCamPlayer_l0ef7b8*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    UnkVec3_l0ef7b8 pos;
    pos.x = self->field_0x38;
    pos.z = player->position.z;
    pos.y = self->field_0x3c;
    base::reflection::ReflectedObject* movement = base::reflection::refl_FindTyped<UnkRefl_fn_7100d78508>(player);
    if (movement) {
        player->SetPosition(&pos, true);
        UnkVec3_l0ef7b8 zero(0.0f, 0.0f, 0.0f);
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&zero), true);
        UnkWeakTarget* target = fn_71007e4924(player);
        u64 hash = reinterpret_cast<UnkCamId_l0ef7b8*>(
                       *reinterpret_cast<void**>(reinterpret_cast<char*>(&base::reflection::refl_GetSingleton()) + 0x1d78))
                       ->hash;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 1;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = UnkAll_SpitSend().value;
        CAnimationComponent_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                              &g_anim_time_ref_start, &mask);
    } else {
        UnkEntityState* entity = reinterpret_cast<UnkEntityState*>(player);
        fn_7100232864(entity, false);
        player->SetPosition(&pos, true);
        UnkVec3_l0ef7b8 rot(0.0f, 1.5707964f, 0.0f);
        player->SetRotation(&rot, true);
        fn_7100232864(entity, true);
    }
}
