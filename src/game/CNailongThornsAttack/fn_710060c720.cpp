// CNailongThornsAttack's unit: spawns one thorn (the actor definition named at the tunables' +0x100) at the
// Nailong AI's current thorn node, facing along the node's x axis, sets up its movement component and aims it at
// the target, or at the wall between the owner and the thorn when the target is not reached.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoCommanderSentenceSphereAttack.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CNailongThornsAttack.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionHit48.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkNailongThorn.h"
#include "game/UnkNailongThornsAttack_710060c720.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkThornsAttack_l60c720;

// The unit's "damage" string id.

struct alignas(8) UnkThornDefType_l60c720 {
    u32 id;
};

struct UnkThornAI_l60c720 : ReflectedObject {
    u8 pad_0x8[0x14840];
    CStrId* nodes;  // 0x14848
    u8 pad_0x14850[0x78];
    u32 field_0x148c8;
};

static inline bool Differs(f32 a, f32 b) {
    return a - 0.001f > b || a + 0.001f < b;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710060c720(UnkThornsAttack_l60c720* self_) {
    auto* self = reinterpret_cast<UnkNailongThornsAttack_710060c720*>(self_);
    ReflectedObject* ai_object = self->field_0x8->field_0x240;
    UnkThornAI_l60c720* ai = ai_object && fn_710009d50c(ai_object->refl_GetDynamicClass(), fn_710061f464())
                                 ? static_cast<UnkThornAI_l60c720*>(ai_object)
                                 : nullptr;
    u32 node = self->field_0x88;
    u64 key = ai->nodes[node].data->Key();
    base::math::Matrix44 m;
    fn_71011735e8(static_cast<UnkEntity*>(self->field_0x8->field_0x228), &key, &m, 0);
    base::math::Vector3 dir(m.m[0], m.m[4], m.m[8]);
    base::math::Vector3 pos(0.0f, 0.0f, 0.0f);
    fn_710117364c(self->field_0x8->field_0x228, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));

    UnkThornDefType_l60c720 type;
    UnkThorn_l60c720* thorn;
    {
        UnkActorDefFactory* factory = g_unk_71726a0220;
        CStrId name = self->field_0x28->sProjectile;
        ++name.data->reads;
        const char* path = reinterpret_cast<const char*>(&name.data->String());
        CStrId id = self->field_0x28->sProjectile;
        type.id = g_unk_7172a0ba48;
        thorn = reinterpret_cast<UnkThorn_l60c720*>(
            fn_710119438c(factory, path, &id,
                          reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
    }
    if (!thorn)
        return;
    base::math::Vector3 angle = fn_710007a7f0(dir);
    thorn->vf_0xd0(&pos, true);
    thorn->vf_0xd8(&angle, true);

    UnkThornMovement_l60c720* movement = fn_710060d778(thorn);
    if (!movement || !movement->char_class ||
        !fn_710009d50c(movement->char_class->refl_GetDynamicClass(), fn_71006227bc()))
        return;
    movement->field_0x5dc = ai->field_0x148c8;
    movement->field_0x40 = dir;
    movement->vf_0x290(self->field_0x8);
    movement->vf_0x2c0();
    movement->vf_0x368(self->field_0x28->bUseSineWavesInSequenceShoot);

    void* body = fn_71010d7a6c(self->Actor_7100d7c990()->field_0x200);
    auto* collision = static_cast<UnkCollisionContainer*>(fn_710043acb4(thorn));
    if (!collision)
        return;
    auto* collider = reinterpret_cast<UnkThornCollisionObject*>(fn_71008640a4(collision, &g_unk_71726f4d58));
    if (!body || !collider)
        return;

    base::math::Vector3 thorn_pos = thorn->xform.GetTranslation();
    UnkActor_710060c720* target = self->Actor_7100d7c990();
    UnkNearestHitQuery<UnkCollisionHit48> query(
        CVector3D{target->xform.m[0][3], target->xform.m[1][3], target->xform.m[2][3]});
    fn_7100d57ca0(collider->shape, collider->vf_0x70(), body, &query, 0);
    if (query.field_0x50) {
        UnkActor* aim = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->field_0x8));
        UnkActor_710060c720* t = self->Actor_7100d7c990();
        movement->vf_0x330(aim, base::math::Vector3(t->xform.m[0][3], t->xform.m[1][3], t->xform.m[2][3]),
                           base::math::Vector3(0.0f, 0.0f, 0.0f), query.hit, collider);
    } else {
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        UnkNailongActor_l60c720* owner = self->field_0x8;
        f32 ox = owner->xform.m[0][3];
        f32 oy = owner->xform.m[1][3];
        UnkHitSegment2D segment(CVector2D{ox, oy}, CVector2D{thorn_pos.x, thorn_pos.y});
        UnkNearestHitQuery<UnkCollisionHit48> wall(CVector3D{ox, oy, owner->xform.m[2][3]});
        fn_7100d5c518(tree, owner->field_0x378, reinterpret_cast<const UnkBox*>(&segment), &wall, 2);
        if (wall.field_0x50 && (Differs(wall.hit.point.x, thorn_pos.x) || Differs(wall.hit.point.y, thorn_pos.y) ||
                                Differs(wall.hit.point.z, thorn_pos.z)))
            movement->vf_0x328(wall.hit.point, base::math::Vector3(0.0f, 0.0f, 0.0f), wall.hit, collider);
    }
}
