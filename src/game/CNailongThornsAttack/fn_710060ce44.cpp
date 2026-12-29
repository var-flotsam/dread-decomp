// CNailongThornsAttack's unit: spawns a thorn at every one of the Nailong AI's thorn nodes (the actor
// definition named at the tunables' +0x100), placed at the owner's position plus the node's offset and facing
// along the node's direction, sets up its movement component and aims it at the target, or at the wall between
// the owner and the thorn when the target is not reached.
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
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkPlayerMovementCache;

// The unit's "damage" string id.

// The collision query's callback object: the closest hit so far and the query's origin.
struct UnkThornHitQuery_l60ce44 {
    void** vtable;
    UnkCollisionHit48 hit;
    bool found;  // 0x50
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkThornHitQuery_l60ce44(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        found = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkThornHitQuery_l60ce44() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkThornDefType_l60ce44 {
    u32 id;
};

// A thorn node: its id, its position relative to the owner and its direction on the plane.
struct UnkThornNode_l60ce44 {
    CStrId id;
    CVector2D offset;  // 0x8
    CVector2D dir;     // 0x10
};

// A direction on the plane as a 3D one (z = 0), copied word by word as base::math::Vector3 copies.
static inline void FlatToVec3(base::math::Vector3* out, const CVector2D& v) {
    ((a_u32*)out)[0] = ((const a_u32*)&v)[0];
    ((a_u32*)out)[1] = ((const a_u32*)&v)[1];
    out->z = 0.0f;
}

struct UnkThornAI_l60ce44 : ReflectedObject {
    u8 pad_0x8[0x14868];
    UnkThornNode_l60ce44* nodes;  // 0x14870
    u32 node_count;               // 0x14878
    u8 pad_0x1487c[0x4c];
    u32 mode;  // 0x148c8
};
static_assert(__builtin_offsetof(UnkThornAI_l60ce44, mode) == 0x148c8, "UnkThornAI_l60ce44 layout");

struct UnkThornsTarget_l60ce44 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x16c];
    UnkPlayerMovementCache* movement;  // 0x200
};

struct UnkThornsTunables_l60ce44 {
    u8 pad_0x0[0x100];
    CStrId thorn;  // 0x100
    u8 pad_0x108[0x14];
    bool field_0x11c;
};

struct UnkThornsAttack_l60ce44 {
    u8 pad_0x0[0x8];
    UnkNailongActor_l60c720* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkThornsTunables_l60ce44* tunables;  // 0x28
    u8 pad_0x30[0x58];
    u32 node;  // 0x88

    UnkThornsTarget_l60ce44* Target() {
        return reinterpret_cast<UnkThornsTarget_l60ce44*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(owner)));
    }
};

static inline bool Differs(f32 a, f32 b) {
    return a - 0.001f > b || a + 0.001f < b;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; not proved under rules 13 of tools/equiv_test.py: at the call to 0x710119438c the two builds may differ in v3, which that callee's bound may read and its estimate does not, so the test is inconclusive.
void fn_710060ce44(UnkThornsAttack_l60ce44* self, bool flag) {
    ReflectedObject* ai_object = self->owner->field_0x240;
    UnkThornAI_l60ce44* ai = fn_710009d50c(ai_object->refl_GetDynamicClass(), fn_710061f464())
                                 ? static_cast<UnkThornAI_l60ce44*>(ai_object)
                                 : nullptr;
    UnkThornNode_l60ce44* end = ai->nodes + ai->node_count;
    for (UnkThornNode_l60ce44* node = ai->nodes; node != end; ++node) {
        base::math::Vector3 dir;
        FlatToVec3(&dir, node->dir);
        f32 inv = 1.0f / (__builtin_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
        UnkNailongActor_l60c720* owner = self->owner;
        base::math::Vector3 pos(owner->xform.m[0][3] + node->offset.x, owner->xform.m[1][3] + node->offset.y,
                     owner->xform.m[2][3] + 0.0f);

        UnkThornDefType_l60ce44 type;
        UnkThorn_l60c720* thorn;
        {
            UnkActorDefFactory* factory = g_unk_71726a0220;
            CStrId name = self->tunables->thorn;
            ++name.data->reads;
            const char* path = reinterpret_cast<const char*>(&name.data->String());
            CStrId id = self->tunables->thorn;
            type.id = g_unk_7172a0ba48;
            thorn = reinterpret_cast<UnkThorn_l60c720*>(
                fn_710119438c(factory, path, &id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
        }
        if (!thorn)
            continue;
        base::math::Vector3 angle = fn_710007a7f0(dir);
        thorn->vf_0xd0(&pos, true);
        thorn->vf_0xd8(&angle, true);

        UnkThornMovement_l60c720* movement = fn_710060d778(thorn);
        if (!movement || !movement->char_class ||
            !fn_710009d50c(movement->char_class->refl_GetDynamicClass(), fn_71006227bc()))
            continue;
        movement->field_0x5dc = ai->mode;
        movement->field_0x40 = dir;
        movement->vf_0x290(self->owner);
        movement->vf_0x2c0();
        movement->vf_0x368(flag);

        void* body = fn_71010d7a6c(self->Target()->movement);
        auto* collision = static_cast<UnkCollisionContainer*>(fn_710043acb4(thorn));
        if (!collision)
            continue;
        auto* collider =
            reinterpret_cast<UnkThornCollisionObject*>(fn_71008640a4(collision, &g_unk_71726f4d58));
        if (!body || !collider)
            continue;

        base::math::Vector3 thorn_pos = thorn->xform.GetTranslation();
        UnkThornsTarget_l60ce44* target = self->Target();
        UnkThornHitQuery_l60ce44 query(
            CVector3D{target->xform.m[0][3], target->xform.m[1][3], target->xform.m[2][3]});
        fn_7100d57ca0(collider->shape, collider->vf_0x70(), body, &query, 0);
        if (query.found) {
            UnkActor* aim = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
            UnkThornsTarget_l60ce44* t = self->Target();
            movement->vf_0x330(aim, base::math::Vector3(t->xform.m[0][3], t->xform.m[1][3], t->xform.m[2][3]),
                               base::math::Vector3(0.0f, 0.0f, 0.0f), query.hit, collider);
        } else {
            UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
            UnkNailongActor_l60c720* from = self->owner;
            f32 ox = from->xform.m[0][3];
            f32 oy = from->xform.m[1][3];
            UnkHitSegment2D segment(CVector2D{ox, oy}, CVector2D{thorn_pos.x, thorn_pos.y});
            UnkThornHitQuery_l60ce44 wall(CVector3D{ox, oy, from->xform.m[2][3]});
            fn_7100d5c518(tree, from->field_0x378, reinterpret_cast<const UnkBox*>(&segment), &wall, 2);
            if (wall.found && (Differs(wall.hit.point.x, thorn_pos.x) || Differs(wall.hit.point.y, thorn_pos.y) ||
                               Differs(wall.hit.point.z, thorn_pos.z)))
                movement->vf_0x328(wall.hit.point, base::math::Vector3(0.0f, 0.0f, 0.0f), wall.hit, collider);
        }
    }
}
