// CGrappleBeamComponent unit: for every water pool the beam's segment crosses the surface of, finds where
// it enters the water and, when that is near the pool's top, raises a splash there.
// Names and layouts are placeholders.

#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActorComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkShapeHit_A5_b68.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

struct UnkLiquidPool_A5_b70;
void fn_7100901900(UnkLiquidPool_A5_b70* self, const f32* height, u32 a, bool b);
void fn_7100d6c334(void* shape, const base::math::Vector3* offset);

// The contact a shape test reports (vtable g_unk_7101a22c60): the point at +0xc.
struct UnkContact_l81a6fc {
    void** vtable;
    s32 field_0x8;
    f32 point[3];  // 0xc
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;

    UnkContact_l81a6fc()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), point{}, field_0x18(0), field_0x1c(0), field_0x20(0),
          field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0), field_0x34(0) {}
};

struct UnkPoolCollider_l81a6fc {
    u8 pad_0x0[0x158];
    UnkShape* shape;  // 0x158
};

struct UnkWaterPool_l81a6fc {
    void** vtable;
    u8 pad_0x8[0x10];
    void* field_0x18;
    u8 pad_0x20[0x68];
    UnkPoolCollider_l81a6fc* collider;  // 0x88

    base::math::Vector3 vf_0x178() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkWaterPool_l81a6fc*)>(vtable[0x178 / 8])(this);
    }
    base::math::Vector3 vf_0x180() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkWaterPool_l81a6fc*)>(vtable[0x180 / 8])(this);
    }
};

struct UnkPoolHandle_l81a6fc {
    u8 pad_0x0[0x10];
    UnkWaterPool_l81a6fc* pool;  // 0x10
};

struct UnkPoolList_l81a6fc {
    UnkPoolHandle_l81a6fc** data;
    u32 count;
};

struct UnkBeamOwner_l81a6fc {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkGrappleBeam_l81a6fc {
    u8 pad_0x0[0x30];
    UnkBeamOwner_l81a6fc* owner;  // 0x30
    u8 pad_0x38[0x8];
    f32 dir[3];  // 0x40
    u8 pad_0x4c[0x4ec];
    f32 far_dist;   // 0x538
    f32 near_dist;  // 0x53c
};

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

void fn_710081a6fc(UnkGrappleBeam_l81a6fc* self) {
    UnkPoolList_l81a6fc* list =
        reinterpret_cast<UnkPoolList_l81a6fc*>(fn_71009088a0(reinterpret_cast<UnkFreezeRoom_ovb0106*>(self)));
    UnkPoolHandle_l81a6fc** end = list->data + list->count;
    for (UnkPoolHandle_l81a6fc** it = list->data; it != end; ++it) {
        UnkPoolHandle_l81a6fc* handle = *it;
        if (!handle)
            continue;
        UnkWaterPool_l81a6fc* pool = handle->pool;
        if (!pool || !fn_710024fbc8(pool) || !pool->field_0x18)
            continue;

        UnkContact_l81a6fc contact;
        f32 near_dist = self->near_dist;
        base::math::Vector3 start(self->owner->x + near_dist * self->dir[0],
                                  self->owner->y + near_dist * self->dir[1],
                                  self->owner->z + near_dist * self->dir[2]);
        f32 far_dist = self->far_dist;
        base::math::Vector3 finish(self->owner->x + self->dir[0] * far_dist,
                                   self->owner->y + self->dir[1] * far_dist,
                                   self->owner->z + self->dir[2] * far_dist);
        base::math::CVector2D offset;

        u32 start_flags;
        {
            UnkShapeTester_A5_b68* tester = Tester();
            UnkShape* shape = pool->collider->shape;
            base::math::CVector3D origin;
            origin.x = self->owner->x;
            origin.y = self->owner->y;
            origin.z = self->owner->z;
            base::math::CVector2D at;
            fn_710007b430(&at, &origin);
            start_flags = fn_7100d572f8(tester, shape, &at, &g_unk_710164779c, reinterpret_cast<u64>(&contact)).flags;
        }
        u32 end_flags;
        {
            UnkShapeTester_A5_b68* tester = Tester();
            UnkShape* shape = pool->collider->shape;
            base::math::CVector2D at;
            fn_710007b430(&at, reinterpret_cast<const base::math::CVector3D*>(&finish));
            end_flags = fn_7100d572f8(tester, shape, &at, &g_unk_710164779c, reinterpret_cast<u64>(&contact)).flags;
        }
        base::math::CVector3D move = {finish.x - start.x, finish.y - start.y, finish.z - start.z};
        fn_710007b430(&offset, &move);

        UnkLavaDropsShape_A2_b71 circle(&start, 10.0f);
        if (start_flags & 1) {
            UnkVec3 back = {start.x - finish.x, start.y - finish.y, start.z - finish.z};
            fn_710007b444(&offset, &back);
            fn_7100d6c334(&circle, &finish);
            if (!(end_flags & 1)) {
                UnkShapeTester_A5_b68* tester = Tester();
                UnkShape* shape = pool->collider->shape;
                base::math::Matrix44 transform = fn_7100d36a2c(reinterpret_cast<UnkShape*>(pool->collider));
                base::math::CVector2D move = offset;
                end_flags = fn_7100d541c0(tester, shape, &transform, reinterpret_cast<UnkShape*>(&circle),
                                          circle.body, &move, &contact, false)
                                .bits;
            }
        } else if (end_flags & 1) {
            UnkShapeTester_A5_b68* tester = Tester();
            UnkShape* shape = pool->collider->shape;
            base::math::Matrix44 transform = fn_7100d36a2c(reinterpret_cast<UnkShape*>(pool->collider));
            base::math::CVector2D move = offset;
            end_flags = fn_7100d541c0(tester, shape, &transform, reinterpret_cast<UnkShape*>(&circle), circle.body,
                                      &move, &contact, false)
                            .bits;
        }

        if (end_flags & 1) {
            f32 contact_y = contact.point[1];
            f32 top = pool->vf_0x180().y + pool->vf_0x178().y * 0.5f;
            if (fabsf(contact_y - top) < 50.0f) {
                UnkLiquidPool_A5_b70* liquid = reinterpret_cast<UnkLiquidPool_A5_b70*>(pool);
                if (start_flags & 1)
                    fn_7100901900(liquid, contact.point, 6, true);
                else
                    fn_7100901900(liquid, contact.point, 1, true);
            }
        }
    }
}
