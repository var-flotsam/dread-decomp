// Unit 1442 of tools/tu_map.py: whether the owner, standing at an end of an edge of its AI's polygon, should
// turn onto the next edge, and the yaw it then has.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkTU2523.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPolygonVertex_l96e728 {
    CVector2D pos;
    f32 field_0x8;
};

struct UnkPolygon2D_l96e728 {
    UnkPolygonVertex_l96e728* vertices;
    u32 count;
    u8 unk_0xc[0x20];
    u8 closed;  // 0x2c

    u32 EdgeCount() const { return count - (!closed & (count != 0)); }
    // Edge `i`: from its vertex to the next one, wrapping to the first.
    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(vertices[i].pos, (i + 1 == count ? vertices : &vertices[i + 1])->pos);
    }
};

UnkSegment2D fn_710096e728(const UnkPolygon2D_l96e728* polygon, u32 i, bool forward);

struct UnkEdgeAI_l96ac48 {
    u8 pad_0x0[0x68];
    UnkPolygon2D_l96e728 polygon;  // 0x68
};

struct UnkEdgeOwner_l96ac48 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1ac];
    UnkEdgeAI_l96ac48* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkEdgeOwner_l96ac48, ai) == 0x240, "ai");

struct UnkEdgeTarget_l96ac48 {
    void** vtable;

    base::math::Vector3 GetFacing() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkEdgeTarget_l96ac48*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkEdgeSelf_l96ac48 {
    u8 pad_0x0[0x30];
    UnkEdgeOwner_l96ac48* owner;  // 0x30
    UnkEdgeTarget_l96ac48* target;  // 0x38
    u8 pad_0x40[0x49];
    bool field_0x89;
    u8 pad_0x8a[0x9a];
    bool field_0x124;

    // A side of 1 (in front) with a clear margin turns the owner: the yaw of its matrix.
    void TurnIfInFront(f32 d, bool* turned, f32* yaw) {
        s32 side = d > 0.0f ? 1 : 2;
        if (fabsf(d) > 0.001f && side == 1) {
            *turned = true;
            f32 y = owner->xform.GetMatrix().m[5];
            *yaw = atan2f(y, owner->xform.GetMatrix().m[1]);
        }
    }
};
static_assert(__builtin_offsetof(UnkEdgeSelf_l96ac48, field_0x124) == 0x124, "0x124");

void fn_710096ac48(UnkEdgeSelf_l96ac48* self, bool* turned, f32* yaw) {
    *turned = false;
    UnkEdgeOwner_l96ac48* owner = self->owner;
    UnkEdgeAI_l96ac48* ai = owner->ai;
    if (!ai)
        return;
    UnkPolygon2D_l96e728* polygon = &ai->polygon;
    if (polygon->EdgeCount() == 0)
        return;

    s32 edge = -1;
    f32 t = 0.0f;
    CVector2D point;
    {
        base::math::Vector3 pos = fn_7100d7c7a0(reinterpret_cast<const UnkEntityCollided*>(owner));
        fn_710007b430(&point, reinterpret_cast<const base::math::CVector3D*>(&pos));
    }
    fn_7100117ba0(reinterpret_cast<const UnkPolygon2D*>(polygon), &point, &edge, &t, &point, nullptr,
                  !self->field_0x89, UnkPointFilter(), UnkEdgeVisitor());
    if (!(fabsf(t) < 0.001f) && !(fabsf(1.0f - t) < 0.001f))
        return;

    if (self->field_0x124) {
        CVector2D tangent;
        base::math::Vector3 facing;
        {
            UnkSegment2D seg = fn_710096e728(polygon, edge, self->field_0x89);
            UnkVec2Result normal = fn_7100125e78(&seg);
            facing = self->target->GetFacing();
            fn_710007b430(&tangent, reinterpret_cast<const base::math::CVector3D*>(&facing));
            tangent.x = normal.y;
            tangent.y = -normal.x;
        }
        {
            CVector2D dir;
            fn_710007b430(&dir, reinterpret_cast<const base::math::CVector3D*>(&facing));
            f32 dot = tangent.x * dir.x + tangent.y * dir.y;
            if (dot < -0.001f || (dot < 0.001f && dot > -0.001f && !self->field_0x89)) {
                tangent.x = -tangent.x;
                tangent.y = -tangent.y;
            }
        }
        UnkSegment2D seg = polygon->Edge(edge);
        UnkVec2Result normal = fn_7100125e78(&seg);
        self->TurnIfInFront(-tangent.x * normal.x + -tangent.y * normal.y, turned, yaw);
    } else {
        CVector2D tangent;
        base::math::Vector3 facing;
        {
            UnkSegment2D seg = polygon->Edge(edge);
            UnkVec2Result normal = fn_7100125e78(&seg);
            facing = self->target->GetFacing();
            fn_710007b430(&tangent, reinterpret_cast<const base::math::CVector3D*>(&facing));
            tangent.x = normal.y;
            tangent.y = -normal.x;
        }
        {
            CVector2D dir;
            fn_710007b430(&dir, reinterpret_cast<const base::math::CVector3D*>(&facing));
            f32 dot = tangent.x * dir.x + tangent.y * dir.y;
            if (dot < -0.001f || (dot < 0.001f && dot > -0.001f && !self->field_0x89)) {
                tangent.x = -tangent.x;
                tangent.y = -tangent.y;
            }
        }
        UnkSegment2D seg = fn_710096e728(polygon, edge, self->field_0x124 != self->field_0x89);
        UnkVec2Result normal = fn_7100125e78(&seg);
        self->TurnIfInFront(tangent.x * normal.x + tangent.y * normal.y, turned, yaw);
    }
}
