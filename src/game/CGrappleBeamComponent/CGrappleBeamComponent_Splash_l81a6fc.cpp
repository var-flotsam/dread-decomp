// build-flags: debug-info
// CGrappleBeamComponent unit: for every water pool the beam's segment crosses the surface of, finds where
// it enters the water and, when that is near the pool's top, raises a splash there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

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
#include "game/UnkOffset_d5925c.h"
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

    base::math::Vector3 Position() const { return base::math::Vector3(x, y, z); }
};

struct UnkGrappleBeam_l81a6fc {
    u8 pad_0x0[0x30];
    UnkBeamOwner_l81a6fc* owner;  // 0x30
    u8 pad_0x38[0x8];
    base::math::Vector3 dir;  // 0x40
    u8 pad_0x4c[0x4ec];
    f32 far_dist;   // 0x538
    f32 near_dist;  // 0x53c
};

static inline base::math::Vector3 operator+(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline base::math::Vector3 operator*(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

// The projection of a 3D vector onto the plane, into a new 2D vector and into an existing one.
static inline void SetProjected(base::math::CVector2D* out, const base::math::Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const base::math::CVector3D*>(&v));
}

static inline void AssignProjected(base::math::CVector2D* out, const base::math::Vector3& v) {
    fn_710007b444(out, reinterpret_cast<const UnkVec3*>(&v));
}

// The point test of `shape` at `point` projected onto the plane; the contact goes to `contact`.
static inline UnkShapeHit_A5_b68 TestPoint(UnkShapeTester_A5_b68* tester, UnkShape* shape, const base::math::Vector3& point,
                                           UnkContact_l81a6fc* contact) {
    base::math::CVector2D at;
    SetProjected(&at, point);
    return fn_7100d572f8(tester, shape, &at, &g_unk_710164779c, reinterpret_cast<u64>(contact));
}

// The pair test of the two shapes at their transforms, the second one moved by `offset`.
static inline UnkColliderResult Sweep(UnkShapeTester_A5_b68* tester, UnkShape* a, const base::math::Matrix44& ta,
                                      UnkLavaDropsShape_A2_b71* b, UnkOffset_d5925c offset,
                                      UnkContact_l81a6fc* contact) {
    return fn_7100d541c0(tester, a, const_cast<base::math::Matrix44*>(&ta), reinterpret_cast<UnkShape*>(b), b->body,
                         &offset, contact, false);
}

void fn_710081a6fc(UnkGrappleBeam_l81a6fc* self) {
    UnkPoolList_l81a6fc* list = reinterpret_cast<UnkPoolList_l81a6fc*>(fn_71009088a0());
    UnkPoolHandle_l81a6fc** end = list->data + list->count;
    for (UnkPoolHandle_l81a6fc** it = list->data; it != end; ++it) {
        UnkPoolHandle_l81a6fc* handle = *it;
        if (!handle)
            continue;
        UnkWaterPool_l81a6fc* pool = handle->pool;
        if (!pool || !fn_710024fbc8(pool) || !pool->field_0x18)
            continue;

        UnkContact_l81a6fc contact;
        base::math::Vector3 origin = self->owner->Position();
        base::math::Vector3 start = origin + self->near_dist * self->dir;
        base::math::Vector3 finish = origin + self->far_dist * self->dir;

        u32 start_flags = TestPoint(Tester(), pool->collider->shape, self->owner->Position(), &contact).flags;
        u32 end_flags = TestPoint(Tester(), pool->collider->shape, finish, &contact).flags;

        base::math::CVector2D offset;
        SetProjected(&offset,
                     base::math::Vector3(finish.x - start.x, finish.y - start.y, finish.z - start.z));

        UnkLavaDropsShape_A2_b71 circle(&start, 10.0f);
        if (start_flags & 1) {
            AssignProjected(&offset,
                            base::math::Vector3(start.x - finish.x, start.y - finish.y, start.z - finish.z));
            fn_7100d6c334(&circle, &finish);
            if (!(end_flags & 1)) {
                end_flags = Sweep(Tester(), pool->collider->shape,
                                  fn_7100d36a2c(reinterpret_cast<UnkShape*>(pool->collider)), &circle, UnkOffset_d5925c(offset),
                                  &contact)
                                .bits;
            }
        } else if (end_flags & 1) {
            end_flags = Sweep(Tester(), pool->collider->shape,
                              fn_7100d36a2c(reinterpret_cast<UnkShape*>(pool->collider)), &circle, UnkOffset_d5925c(offset),
                                  &contact)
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
