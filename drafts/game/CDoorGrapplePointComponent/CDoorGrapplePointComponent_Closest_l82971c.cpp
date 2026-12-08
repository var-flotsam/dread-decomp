// CDoorGrapplePointComponent (tools/tu_map.py): of the owner's colliders named in the component's list,
// picks the one whose 2D centre is nearest to `pos` and returns that centre moved 18 units toward `pos`
// along x. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkCollisionRecord.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// Returned through x8, so the original's result type is not trivially copyable (as in
// src/game_lo/fn_71007455dc.cpp).
struct UnkVec3Result_b44a2 {
    f32 x;
    f32 y;
    f32 z;
    UnkVec3Result_b44a2(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkVec3Result_b44a2(const UnkVec3Result_b44a2& o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkDoorGrapplePoint_b44a2;

// A collider as this function reads it: its 2D bounds, refreshed through vf_0x98 when stale.
struct UnkGrappleCollider_l82971c {
    void** vtable;
    u8 pad_0x8[0x38];
    CVector2D min;  // 0x40
    CVector2D max;  // 0x48
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60

    void Refresh() { reinterpret_cast<void (*)(UnkGrappleCollider_l82971c*)>(vtable[0x98 / 8])(this); }
    CVector2D Center() {
        if (dirty)
            Refresh();
        CVector2D center;
        center.y = (min.y + max.y) * 0.5f;
        center.x = (min.x + max.x) * 0.5f;
        return center;
    }
};

struct UnkGrappleOwner_l82971c {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* colliders;  // 0x2a0
};

struct UnkGrappleData_l82971c {
    u8 pad_0x0[0x78];
    base::global::CRntVector<base::global::CStrId> collider_names;  // 0x78
};

struct UnkDoorGrapplePoint_l82971c {
    u8 pad_0x0[0x30];
    UnkGrappleOwner_l82971c* owner;  // 0x30
    u8 pad_0x38[0x58];
    UnkGrappleData_l82971c* data;  // 0x90
};

UnkVec3Result_b44a2 fn_710082971c(UnkDoorGrapplePoint_b44a2* point, const UnkVec3Result_b44a2* pos) {
    auto* self = reinterpret_cast<UnkDoorGrapplePoint_l82971c*>(point);
    UnkGrappleCollider_l82971c* best = nullptr;
    if (self->data->collider_names.count != 0) {
        UnkCollisionContainer* colliders = self->owner->colliders;
        f32 best_dist = 3.4028235e+38f;
        const base::global::CStrId* name = self->data->collider_names.data;
        do {
            auto* collider = reinterpret_cast<UnkGrappleCollider_l82971c*>(fn_71008640a4(colliders, name));
            CVector2D center = collider->Center();
            CVector2D p;
            fn_710007b430(&p, reinterpret_cast<const CVector3D*>(pos));
            f32 dx = center.x - p.x;
            f32 dy = center.y - p.y;
            f32 dist = dx * dx + dy * dy;
            if ((best == nullptr) | (best_dist > dist)) {
                best = collider;
                best_dist = dist;
            }
            ++name;
        } while (name != self->data->collider_names.data + self->data->collider_names.count);
    }
    CVector2D center = best->Center();
    f32 dx = pos->x - center.x;
    f32 side = (f32)((dx > 0.0f) - (dx < 0.0f));
    f32 off_x = side * 18.0f;
    f32 off_y = side * 0.0f;
    f32 off_z = side * 0.0f;
    return UnkVec3Result_b44a2(center.x + off_x, center.y + off_y, 0.0f + off_z);
}
