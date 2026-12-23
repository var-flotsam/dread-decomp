// CShakernautAIComponent's unit: finds a spot a circle (size 10) is accepted at, at the target's position,
// 20 above or below it, or at its "damage", chest or right leg colliders. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164a68c[];

struct UnkShakernautAI_l6b03f4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

bool fn_71006b0800(UnkShakernautAI_l6b03f4* self, const CVector3D* point);
bool fn_71006af8ec(UnkShakernautAI_l6b03f4* self, const CVector3D* from, const CVector3D* point,
                   UnkLavaDropsShape_A2_b71* shape, bool* flag);

static inline bool TryAt(UnkShakernautAI_l6b03f4* self, const CVector3D* from, CVector3D point,
                         UnkLavaDropsShape_A2_b71* shape, bool* flag) {
    return fn_71006af8ec(self, from, &point, shape, flag);
}


static inline CVector3D PositionOf(const UnkActor* actor) {
    CVector3D v = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    return v;
}

static inline CVector3D PlaceOf(UnkCollisionObject* collider) {
    const base::math::Matrix44 m = fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider));
    CVector3D v = {m.m[3], m.m[7], m.m[11]};
    return v;
}

bool fn_71006b03f4(UnkShakernautAI_l6b03f4* self, const CVector3D* pos, CVector3D* out, f32 tolerance) {
    UnkActor* target = fn_7100d7c990(self->owner);
    CStrId leg("RightLeg003", true);
    CStrId chest("Chest001", true);
    UnkCollisionContainer* collision = target->field_0x2a0;
    UnkCollisionObject* chest_collider = fn_71008640a4(collision, &chest);
    UnkCollisionObject* damage_collider = fn_71008640a4(collision, &GameManagerIdTable().field_0x1650);
    UnkCollisionObject* leg_collider = fn_71008640a4(collision, &leg);

    CVector3D start = *pos;
    bool reachable = fn_71006b0800(self, &start);
    bool flag = false;
    UnkLavaDropsShape_A2_b71 shape(g_unk_710164a68c, 10.0f);

    if (reachable && tolerance + 0.01f >= 0.0f && tolerance + -0.01f <= 0.0f)
        return false;

    if (target->field_0x210) {
        bool found = TryAt(self, pos, PositionOf(target), &shape, &flag);
        CVector3D at = PositionOf(target);
        if (found) {
            *out = at;
            return true;
        }
        CVector3D above = {at.x + 0.0f, at.y + 20.0f, at.z + 0.0f};
        if (TryAt(self, pos, above, &shape, &flag)) {
            *out = above;
            return true;
        }
        CVector3D below = PositionOf(target);
        below.y += -20.0f;
        if (TryAt(self, pos, below, &shape, &flag)) {
            *out = below;
            return true;
        }
        return false;
    }

    {
        bool found = TryAt(self, pos, PlaceOf(damage_collider), &shape, &flag);
        CVector3D at = PlaceOf(damage_collider);
        if (found) {
            *out = at;
            return true;
        }
    }
    {
        bool found = TryAt(self, pos, PlaceOf(chest_collider), &shape, &flag);
        CVector3D at = PlaceOf(chest_collider);
        if (found) {
            *out = at;
            return true;
        }
    }
    {
        bool found = TryAt(self, pos, PlaceOf(leg_collider), &shape, &flag);
        CVector3D at = PlaceOf(leg_collider);
        if (found) {
            *out = at;
            return true;
        }
    }
    return false;
}
