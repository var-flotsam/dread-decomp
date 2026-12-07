// CSunnapAIComponent unit (tools/tu_map.py, the name from reflection): after the behaviour tree step, while
// the player's actor is out and the owner's animation is not playing an attack track, looks at the track
// name the animation holds. For one kind it casts a shape from the owner's position (fn_7100d57ca0) and, on a
// hit within a quarter turn of the owner's axis, feeds the signed angle to the animation's weights
// (fn_71006cc484); for another, whose life component is gone, it widens the shape with the angle, feeds
// the weights again and sends a request (UnkSpitSend). Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/UnkDestructors.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CAnimationComponent.h"
#include "game/CFrozenComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "types.h"
#include <math.h>

struct UnkWeightTarget_b46a3;
struct UnkWeightKey_b46a3;
extern UnkWeightKey_b46a3 g_unk_710164a798;
void fn_71006cc484(UnkWeightTarget_b46a3* target, const UnkWeightKey_b46a3* key, f32 weight);
struct UnkPlayerMovementCache;
struct UnkSelf_7100369c44;

struct UnkAimRef_l6cbb58 {
    base::UnkRefCounted* ptr;
    UnkAimRef_l6cbb58() : ptr(nullptr) {}
    ~UnkAimRef_l6cbb58() {
        if (base::UnkRefCounted* p = ptr) {
            if (--p->ref_count == 0)
                delete p;
        }
    }
};

// A shape query's result holder: the closest hit so far and the origin the shape was cast from.
struct UnkAimQuery_l6cbb58 {
    void** vtable;
    UnkAimRef_l6cbb58 object;
    UnkAimRef_l6cbb58 field_0x8;
    s32 id;
    f32 point[3];
    u8 pad_0x1c[0x3c];
    bool field_0x50;
    u32 field_0x54;
    f32 origin[3];
    u64 field_0x68;

    explicit UnkAimQuery_l6cbb58(const UnkActor* owner) {
        vtable = g_unk_7101a20fa8 + 2;
        id = -1;
        field_0x50 = false;
        origin[0] = owner->field_0x44;
        origin[1] = owner->field_0x54;
        origin[2] = owner->field_0x64;
        field_0x68 = 0;
    }
    ~UnkAimQuery_l6cbb58() { vtable = g_unk_7101a20ed8 + 2; }
};

// Whether the hit point lies within a quarter turn (about the axis in the owner's transform) of the owner,
// and the signed angle to it.
static inline bool AimAngle(UnkActor* owner, const UnkAimQuery_l6cbb58& query, f32* angle_out, f32* sign_out) {
    f32 dx = query.point[0] - owner->field_0x44;
    f32 dy = query.point[1] - owner->field_0x54;
    f32 dz = query.point[2] - owner->field_0x64;
    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    f32 nx = dx * inv;
    f32 ny = dy * inv;
    f32 nz = dz * inv;
    const base::math::Matrix44* xform = reinterpret_cast<const base::math::Matrix44*>(&owner->field_0x38);
    const base::math::Matrix44& m = fn_710002614c(xform);
    f32 ax = m.m[1];
    f32 ay = m.m[5];
    f32 az = m.m[9];
    f32 cosine = (nx * ax + ny * ay + nz * az) / (sqrtf(nx * nx + ny * ny + nz * nz) * sqrtf(ax * ax + ay * ay + az * az));
    f32 angle;
    if (cosine >= 1.0f)
        angle = 0.0f;
    else if (cosine <= -1.0f)
        return false;
    else
        angle = acosf(cosine);
    if (!(angle <= 1.57079637f))
        return false;
    const base::math::Matrix44& m2 = fn_710002614c(xform);
    f32 side = nx * m2.m[2] + ny * m2.m[6] + nz * m2.m[10];
    *angle_out = angle;
    *sign_out = static_cast<f32>((side > 0.0f) - (side < 0.0f));
    return true;
}

struct UnkSunnapAI_l6cbb58 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

void fn_71006cbb58(UnkSunnapAI_l6cbb58* self, f32 dt) {
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    UnkActor*& owner = self->owner;
    UnkActor* target = fn_7100d7c990(owner);
    if (!target)
        return;
    if (owner->field_0x2c8 && fn_71007f9f20(owner->field_0x2c8))
        return;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    void* body = fn_71010d7a6c(target->field_0x200);
    if (!animation)
        return;
    bool attacking = fn_710117b348(animation, fn_7100ceda9c());
    if (!body || attacking)
        return;
    if (fn_7100df5740(g_unk_7101d47310))
        return;

    const u64 track = 0xf4061ff25a2163d6;
    const u64 kind = 0x3d464a66bf139712;
    base::global::CStrId name = *fn_7101177ae8(animation, track);
    UnkWeightTarget_b46a3* weights = reinterpret_cast<UnkWeightTarget_b46a3*>(reinterpret_cast<char*>(animation) + 0x80);
    if (target->field_0x1c0 && name.data->Key() != kind && !fn_7101161088(target->field_0x1c0)) {
        UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(*reinterpret_cast<const base::math::CVector3D*>(&owner->field_0x44));
        UnkLavaDropsShape_A2_b71 shape(&g_unk_710164779c, 300.0f);
        UnkAimQuery_l6cbb58 query(owner);
        if (fn_7100d57ca0(&shape, &xf, body, &query, 0)) {
            f32 angle, sign;
            if (AimAngle(owner, query, &angle, &sign)) {
                f32 t = fabsf(angle * sign) / 1.57079637f;
                f32 size = t < 1.0f ? t * 100.0f + (1.0f - t) * 170.0f : 100.0f;
                UnkLavaDropsShape_A2_b71 wide(&g_unk_710164779c, size);
                UnkAimQuery_l6cbb58 again(owner);
                if (fn_7100d57ca0(&wide, &xf, body, &again, 0)) {
                    fn_71006cc484(weights, &g_unk_710164a798, -(angle * sign));
                    UnkSpitSend(animation, kind, track);
                }
            }
        }
    } else if (name.data->Key() == kind) {
        UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(*reinterpret_cast<const base::math::CVector3D*>(&owner->field_0x44));
        UnkLavaDropsShape_A2_b71 shape(&g_unk_710164779c, 300.0f);
        UnkAimQuery_l6cbb58 query(owner);
        if (fn_7100d57ca0(&shape, &xf, body, &query, 0)) {
            f32 angle, sign;
            if (AimAngle(owner, query, &angle, &sign))
                fn_71006cc484(weights, &g_unk_710164a798, -(angle * sign));
        }    }
}
