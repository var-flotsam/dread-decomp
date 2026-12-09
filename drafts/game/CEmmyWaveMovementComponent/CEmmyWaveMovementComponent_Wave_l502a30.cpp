// CEmmyWaveMovementComponent's unit: once per pending wave (kind 1 or 2 at +0x5d8), sets the owner's timeline
// value for the kind's id, spawns the kind's effect at the owner's position scaled by +0x5dc / +0x5e0, then
// calls the owner's +0x2a0 component and clears the pending kind. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCollisionComponent.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

extern const u64 g_unk_7101649d30;  // reached through the GOT
extern const u64 g_unk_7101649d38;  // reached through the GOT
extern const u8 g_unk_71726ddc50[] __attribute__((visibility("hidden")));  // kind 1's effect path id
extern const u8 g_unk_71726ddc58[] __attribute__((visibility("hidden")));  // kind 2's effect path id

struct UnkFxObject_ovb0041;
struct UnkFxObjectVtable_l502a30 {
    void* unk_0x0[2];
    void (*set_position)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x10
    void (*set_rotation)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x18
    void (*set_scale)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);     // 0x20
    void* unk_0x28[13];
    void (*set_loop)(UnkFxObject_ovb0041* self, bool loop);  // 0x90
    void (*set_speed)(UnkFxObject_ovb0041* self, f32 speed);  // 0x98
};
static inline UnkFxObjectVtable_l502a30* FxVtable_l502a30(UnkFxObject_ovb0041* fx) {
    return *reinterpret_cast<UnkFxObjectVtable_l502a30**>(fx);
}

struct UnkEmmyOwner_l502a30 {
    u8 pad_0x0[0x38];
    f32 transform[12];  // 0x38, a 3x4 matrix; the translation is in the last column
    u8 pad_0x68[0x280 - 0x68];
    void* field_0x280;
    u8 pad_0x288[0x2a0 - 0x288];
    UnkStruct_7100861148* field_0x2a0;
    u8 pad_0x2a8[0x2e8 - 0x2a8];
    UnkTimelineComponent* field_0x2e8;
};

struct UnkEmmyWaveMovement_l502a30 {
    u8 pad_0x0[0x30];
    UnkEmmyOwner_l502a30* owner;
    u8 pad_0x38[0x5d8 - 0x38];
    u32 pending_kind;  // 0x5d8
    f32 field_0x5dc;
    f32 field_0x5e0;
    bool started;  // 0x5e4
};

static inline UnkModelManager* ModelManager_l502a30() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline void PlayFx(UnkModelManager* manager, const u8* path, const base::math::Vector3& position,
                          const base::math::Vector3& rotation, const base::math::Vector3& scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true);
    if (!fx)
        return;
    FxVtable_l502a30(fx)->set_position(fx, &position);
    FxVtable_l502a30(fx)->set_rotation(fx, &rotation);
    FxVtable_l502a30(fx)->set_scale(fx, &scale);
    fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
    FxVtable_l502a30(fx)->set_loop(fx, true);
    FxVtable_l502a30(fx)->set_speed(fx, -1.0f);
    fn_71011a9bb4(manager, fx);
}

void fn_7100502a30(UnkEmmyWaveMovement_l502a30* self) {
    u32 kind = self->pending_kind;
    if (kind == 0 || self->started)
        return;
    self->started = true;
    UnkTimelineComponent* timeline = self->owner->field_0x2e8;
    UnkStruct_7100861148* collision;
    if (timeline && (collision = self->owner->field_0x2a0) != nullptr) {
        f32 s = self->field_0x5dc / self->field_0x5e0;
        base::math::Vector3 position1, rotation1, scale1;
        base::math::Vector3 position2, rotation2, scale2;
        if (kind == 1) {
            base::reflection::UnkReflTypeIdArg all;
            all.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_7101649d30, &all.id, false, -1.0f);
            if (self->owner->field_0x280) {
                UnkModelManager* manager = ModelManager_l502a30();
                const f32* m = self->owner->transform;
                position1 = base::math::Vector3(m[3], m[7], m[11]);
                rotation1 = base::math::Vector3(0.0f, 0.0f, 0.0f);
                scale1 = base::math::Vector3(s, s, s);
                PlayFx(manager, g_unk_71726ddc50, position1, rotation1, scale1);
            }
        } else if (kind == 2) {
            base::reflection::UnkReflTypeIdArg all;
            all.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_7101649d38, &all.id, false, -1.0f);
            if (self->owner->field_0x280) {
                UnkModelManager* manager = ModelManager_l502a30();
                const f32* m = self->owner->transform;
                position2 = base::math::Vector3(m[3], m[7], m[11]);
                rotation2 = base::math::Vector3(0.0f, 0.0f, 0.0f);
                scale2 = base::math::Vector3(s, s, s);
                PlayFx(manager, g_unk_71726ddc58, position2, rotation2, scale2);
            }
        }
        fn_7100861148(collision);
    }
    self->pending_kind = 0;
}
