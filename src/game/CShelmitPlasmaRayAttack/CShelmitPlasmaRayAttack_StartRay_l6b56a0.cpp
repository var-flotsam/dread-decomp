// CShelmitPlasmaRayAttack's unit: starts the ray. Places the ray's collider, sets the ray's timeline on the owner
// and spawns the ray's three effects at the middle of the collider's bottom, turned as the owner is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CAutclastChargeAttack.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

extern const u64 g_unk_710164a6f8;  // the ray's timeline, reached through the GOT

// The paths of the ray's three effects.
__attribute__((visibility("hidden"))) extern base::UnkStrIdMemberOf<g_file_path_pool> g_unk_7172706948;
__attribute__((visibility("hidden"))) extern base::UnkStrIdMemberOf<g_file_path_pool> g_unk_7172706950;
__attribute__((visibility("hidden"))) extern base::UnkStrIdMemberOf<g_file_path_pool> g_unk_7172706958;

// As src/game/UnkUnit1049/UnkUnit1049_b50.cpp and CShelmitPlasmaRayAttack_Aim_l6b6100.cpp define them.
struct UnkOwner_b50_1049;
struct UnkRayCollider_ovb0126;
struct UnkRayAttack_ovb0126;
void* fn_71006b5fec(UnkOwner_b50_1049* self);
UnkRayCollider_ovb0126* fn_71006b6100(UnkRayAttack_ovb0126* attack);

struct UnkRayBox_l6b56a0 {
    CVector3D min;
    CVector3D max;
};

struct UnkRayShape_l6b56a0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkRayBox_l6b56a0 GetBox(void* data);
    u8 field_0x8[8];
};

struct UnkRayColliderObj_l6b56a0 {
    u8 pad_0x0[0x6a];
    bool enabled;  // 0x6a
    u8 pad_0x6b[0xed];
    UnkRayShape_l6b56a0* shape;  // 0x158
};

struct UnkRayOwner_l6b56a0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x280 - 0x94];
    void* effects;  // 0x280
    u8 pad_0x288[0x60];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkRayStart_l6b56a0 {
    u8 pad_0x0[0x8];
    UnkRayOwner_l6b56a0* owner;  // 0x8
    u8 pad_0x10[0x48];
    UnkFxObject_ovb0041* fx_a;  // 0x58
    UnkFxObject_ovb0041* fx_b;  // 0x60
    UnkFxObject_ovb0041* fx_c;  // 0x68
    u8 pad_0x70[2];
    bool firing;  // 0x72
};

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Spawns the looping, reversed effect of `path`.
static inline UnkFxObject_ovb0041* SpawnFx(UnkModelManager* manager, const void* path, Vector3 position,
                                           Vector3 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true);
    if (fx) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, true);
        fx->vtable->set_speed(fx, -1.0f);
        fn_71011a9bb4(manager, fx);
    }
    return fx;
}

void fn_71006b56a0(UnkRayStart_l6b56a0* self) {
    self->firing = true;
    fn_71006b5fec(reinterpret_cast<UnkOwner_b50_1049*>(self));
    auto* collider = reinterpret_cast<UnkRayColliderObj_l6b56a0*>(
        fn_71006b6100(reinterpret_cast<UnkRayAttack_ovb0126*>(self)));
    if (!self->owner)
        return;
    UnkTimelineComponent* timeline = self->owner->timeline;
    if (collider && timeline && !fn_7100a2cfe8(timeline, &g_unk_710164a6f8)) {
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_710164a6f8, &mask.id, false, -1.0f);
    }
    if (!self->owner)
        return;
    void* effects = self->owner->effects;
    if (!collider || !effects || !collider->shape || !collider->enabled)
        return;

    UnkRayBox_l6b56a0 box = collider->shape->GetBox(collider->shape->field_0x8);
    Vector3 position((box.min.x + box.max.x) * 0.5f, box.min.y, 0.0f);
    self->fx_a = SpawnFx(ModelManager(), &g_unk_7172706948, position, self->owner->xform.GetAngle(),
                         Vector3(1.0f, 1.0f, 1.0f));
    if (self->fx_a)
        self->fx_a->vtable->set_position(self->fx_a, &position);
    self->fx_b = SpawnFx(ModelManager(), &g_unk_7172706950, position, self->owner->xform.GetAngle(),
                         Vector3(1.0f, 1.0f, 1.0f));
    if (self->fx_b)
        self->fx_b->vtable->set_position(self->fx_b, &position);
    self->fx_c = SpawnFx(ModelManager(), &g_unk_7172706958, position, self->owner->xform.GetAngle(),
                         Vector3(1.0f, 1.0f, 1.0f));
    if (self->fx_c)
        self->fx_c->vtable->set_position(self->fx_c, &position);
}
