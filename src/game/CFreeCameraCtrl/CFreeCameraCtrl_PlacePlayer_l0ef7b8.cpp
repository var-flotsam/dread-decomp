// CFreeCameraCtrl unit (tools/tu_map.py unit 2694): places the player where the free camera looks. Tells the
// render manager and, when the flag at +0x200 is set, the sub-area manager; then moves the player to the
// camera's x and y, stopped and in its default action when it has a movement component, else turned to the
// side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkCameraEvent_b0058.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::math::Vector3;

struct UnkManager;
void fn_7100eecf7c(void* manager, bool on, const UnkCameraEvent_b0058* event);
void fn_7100219dc8(UnkRenderManager* manager);

struct UnkRefl_fn_7100d78508;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100d78508>(void*);

struct UnkCamPlayer_l0ef7b8 {
    void** vtable;
    u8 pad_0x8[0x5c - 0x8];
    Vector3 position;

    void SetPosition(const Vector3* pos, bool flag) {
        reinterpret_cast<void (*)(UnkCamPlayer_l0ef7b8*, const Vector3*, bool)>(vtable[0xd0 / 8])(this, pos, flag);
    }
    void SetRotation(const Vector3* rot, bool flag) {
        reinterpret_cast<void (*)(UnkCamPlayer_l0ef7b8*, const Vector3*, bool)>(vtable[0xd8 / 8])(this, rot, flag);
    }
};

// The control as this function sees it.
struct UnkFreeCameraPlacement_l0ef7b8 {
    u8 pad_0x0[0x38];
    f32 x;  // 0x38
    f32 y;  // 0x3c
    u8 pad_0x40[0x200 - 0x40];
    bool field_0x200;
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

struct UnkFreeCameraCtrl_l0ef5a4;

void fn_71010ef7b8(UnkFreeCameraCtrl_l0ef5a4* control) {
    auto* self = reinterpret_cast<UnkFreeCameraPlacement_l0ef7b8*>(control);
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
    f32 depth = player->position.z;
    Vector3 pos;
    pos.x = self->x;
    pos.y = self->y;
    pos.z = depth;
    base::reflection::ReflectedObject* movement = base::reflection::refl_FindTyped<UnkRefl_fn_7100d78508>(player);
    if (movement) {
        player->SetPosition(&pos, true);
        Vector3 zero(0.0f, 0.0f, 0.0f);
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&zero), true);
        UnkWeakTarget* target = fn_71007e4924(player);
        u64 hash = GameManagerIdTable().field_0x1d78.data->Key();
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 1;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                              &g_anim_time_ref_start, &mask);
    } else {
        UnkEntityState* entity = reinterpret_cast<UnkEntityState*>(player);
        fn_7100232864(entity, false);
        player->SetPosition(&pos, true);
        Vector3 rot(0.0f, 1.5707964f, 0.0f);
        player->SetRotation(&rot, true);
        fn_7100232864(entity, true);
    }
}
