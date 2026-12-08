// CChozoCommanderSentenceSphereMovementComponent's unit: activates the sphere once (+0x5e8): sets one of two
// timeline ids on the owner, resets its collision and spawns an effect (one of two paths) at the owner's
// position, scaled by +0x5dc / +0x5e0. Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CFilePathStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CChozoCommanderSentenceSphereMovementComponent.h"
#include "game/CCollisionComponent.h"
#include "game/UnkActor.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

using base::global::CFilePathStrId;

__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71726ca100;  // the effect for a hit
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71726ca108;  // the effect otherwise

struct UnkSentenceSphereMovement_b46a1 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x5dc - 0x38];
    f32 field_0x5dc;
    f32 field_0x5e0;
    u8 pad_0x5e4[0x4];
    bool activated;  // 0x5e8
};
static_assert(__builtin_offsetof(UnkSentenceSphereMovement_b46a1, activated) == 0x5e8, "layout");

struct UnkFxObjectVtable_l45c5e8 {
    void* unk_0x0[2];
    void (*set_position)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x10
    void (*set_rotation)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);  // 0x18
    void (*set_scale)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);     // 0x20
    void* unk_0x28[13];
    void (*set_loop)(UnkFxObject_ovb0041* self, bool loop);  // 0x90
    void (*set_speed)(UnkFxObject_ovb0041* self, f32 speed);  // 0x98
};
static inline UnkFxObjectVtable_l45c5e8* FxVtable(UnkFxObject_ovb0041* fx) {
    return *reinterpret_cast<UnkFxObjectVtable_l45c5e8**>(fx);
}

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

void fn_710045c5e8(UnkSentenceSphereMovement_b46a1* self, u32 hit) {
    if (self->activated)
        return;
    self->activated = true;
    UnkTimelineComponent* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8);
    UnkStruct_7100861148* collision = reinterpret_cast<UnkStruct_7100861148*>(self->owner->field_0x2a0);
    if (!timeline || !collision)
        return;

    base::reflection::UnkReflTypeIdArg all;
    u64 id = 0x870f8138122b2729ull;
    CFilePathStrId path(g_unk_71726ca100);
    if (!(hit & 1)) {
        id = 0x7440ac9d27fea02aull;
        path = g_unk_71726ca108;
    }
    all.id = UnkAll_SpitSend().value;
    fn_7100a2cb7c(timeline, &id, &all.id, false, -1.0f);
    fn_7100861148(collision);

    if (self->owner->field_0x280) {
        f32 size = self->field_0x5dc / self->field_0x5e0;
        UnkModelManager* manager = ModelManager();
        UnkActor* owner = self->owner;
        base::math::Vector3 position(owner->field_0x44, owner->field_0x54, owner->field_0x64);
        base::math::Vector3 rotation(0.0f, 0.0f, 0.0f);
        base::math::Vector3 scale(size, size, size);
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
}
