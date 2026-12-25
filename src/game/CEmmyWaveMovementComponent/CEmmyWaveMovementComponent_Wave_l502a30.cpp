// CEmmyWaveMovementComponent's unit: starts the wave's end once (kind 1 or 2): sets the kind's timeline id on the
// owner, spawns the kind's effect at the owner's position scaled by +0x5dc / +0x5e0, takes the owner's colliders out
// and clears the pending kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CFilePathStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCollisionComponent.h"
#include "game/UnkActor.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

using base::global::CFilePathStrId;

extern const u64 g_unk_7101649d30;  // reached through the GOT
extern const u64 g_unk_7101649d38;  // reached through the GOT
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71726ddc50;  // kind 1's effect
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71726ddc58;  // kind 2's effect

struct UnkFxObjectVtable_l502a30 {
    void* unk_0x0[2];
    void (*set_position)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x10
    void (*set_rotation)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x18
    void (*set_scale)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);     // 0x20
    void* unk_0x28[13];
    void (*set_loop)(UnkFxObject_ovb0041* self, bool loop);  // 0x90
    void (*set_speed)(UnkFxObject_ovb0041* self, f32 speed);  // 0x98
};
static inline UnkFxObjectVtable_l502a30* FxVtable(UnkFxObject_ovb0041* fx) {
    return *reinterpret_cast<UnkFxObjectVtable_l502a30**>(fx);
}

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline void SpawnFx(UnkModelManager* manager, const CFilePathStrId& path, base::math::Vector3 position,
                           base::math::Vector3 rotation, base::math::Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, &path, false, true);
    if (fx) {
        FxVtable(fx)->set_position(fx, &position);
        FxVtable(fx)->set_rotation(fx, &rotation);
        FxVtable(fx)->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        FxVtable(fx)->set_loop(fx, true);
        FxVtable(fx)->set_speed(fx, -1.0f);
        fn_71011a9bb4(manager, fx);
    }
}

struct UnkEmmyWaveMovement_l502a30 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x5d8 - 0x38];
    u32 pending_kind;  // 0x5d8
    f32 field_0x5dc;
    f32 field_0x5e0;
    bool end_started;  // 0x5e4
};

void fn_7100502a30(UnkEmmyWaveMovement_l502a30* self) {
    if (self->pending_kind == 0 || self->end_started)
        return;
    self->end_started = true;
    UnkTimelineComponent* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8);
    UnkStruct_7100861148* collision;
    if (timeline &&
        (collision = reinterpret_cast<UnkStruct_7100861148*>(self->owner->field_0x2a0)) != nullptr) {
        f32 size = self->field_0x5dc / self->field_0x5e0;
        switch (self->pending_kind) {
        case 1: {
            base::reflection::UnkReflTypeIdArg all;
            all.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_7101649d30, &all.id, false, -1.0f);
            if (self->owner->field_0x280) {
                UnkModelManager* manager = ModelManager();
                UnkActor* owner = self->owner;
                SpawnFx(manager, g_unk_71726ddc50,
                        base::math::Vector3(owner->field_0x44, owner->field_0x54, owner->field_0x64),
                        base::math::Vector3(0.0f, 0.0f, 0.0f), base::math::Vector3(size, size, size));
            }
            break;
        }
        case 2: {
            base::reflection::UnkReflTypeIdArg all;
            all.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_7101649d38, &all.id, false, -1.0f);
            if (self->owner->field_0x280) {
                UnkModelManager* manager = ModelManager();
                UnkActor* owner = self->owner;
                SpawnFx(manager, g_unk_71726ddc58,
                        base::math::Vector3(owner->field_0x44, owner->field_0x54, owner->field_0x64),
                        base::math::Vector3(0.0f, 0.0f, 0.0f), base::math::Vector3(size, size, size));
            }
            break;
        }
        }
        fn_7100861148(collision);
    }
    self->pending_kind = 0;
}
