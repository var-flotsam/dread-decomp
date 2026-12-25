// CShakernautAIComponent's unit: finds a point of the owner's target a circle (size 10) is accepted at: its position
// or 20 above or below it, or, when it is not a ball, its "Listener", chest or right leg colliders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkShakernautAI_l6a6eac;
struct UnkShakernautAI_l6b03f4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164a68c[];

bool fn_71006b0800(UnkShakernautAI_l6a6eac* self, Vector3 point);
struct UnkShakernaut_l6af8ec;
struct UnkShape;
bool fn_71006af8ec(UnkShakernaut_l6af8ec* self, const base::math::CVector3D* from, const base::math::CVector3D* to,
                   UnkShape* shape, bool* out);

// Whether the way from `from` to `to` is free for the shape.
static inline bool PathClear(UnkShakernautAI_l6a6eac* ai, const Vector3* from, const Vector3& to,
                             UnkLavaDropsShape_A2_b71* shape, bool* out) {
    return fn_71006af8ec(reinterpret_cast<UnkShakernaut_l6af8ec*>(ai),
                         reinterpret_cast<const base::math::CVector3D*>(from),
                         reinterpret_cast<const base::math::CVector3D*>(&to), reinterpret_cast<UnkShape*>(shape), out);
}

static inline Transform& TransformOf(UnkActor* actor) {
    return *reinterpret_cast<Transform*>(actor->field_0x38);
}

static inline Vector3 Position(UnkActor* actor) {
    return TransformOf(actor).GetTranslation();
}

static inline Vector3 Translation(const base::math::Matrix44& m) {
    return Vector3(m.m[3], m.m[7], m.m[11]);
}

static inline UnkShape* ShapeOf(UnkCollisionObject* collider) {
    return reinterpret_cast<UnkShape*>(collider);
}

static inline bool IsNearZero(f32 value) {
    return value - 0.01f <= 0.0f && value + 0.01f >= 0.0f;
}

bool fn_71006b03f4(UnkShakernautAI_l6a6eac* ai, const Vector3* from, f32 angle, Vector3* out) {
    UnkShakernautAI_l6b03f4* self = reinterpret_cast<UnkShakernautAI_l6b03f4*>(ai);
    UnkActor* target = fn_7100d7c990(self->owner);
    CStrId leg("RightLeg003", true);
    CStrId chest("Chest001", true);
    UnkCollisionContainer* collision = target->field_0x2a0;
    UnkCollisionObject* chest_collider = fn_71008640a4(collision, &chest);
    UnkCollisionObject* listener_collider = fn_71008640a4(collision, &GameManagerIdTable().field_0x1650);
    UnkCollisionObject* leg_collider = fn_71008640a4(collision, &leg);

    bool reachable = fn_71006b0800(ai, *from);
    bool flag = false;
    UnkLavaDropsShape_A2_b71 shape(g_unk_710164a68c, 10.0f);
    if (reachable && IsNearZero(angle))
        return false;

    if (target->field_0x210) {
        bool found = PathClear(ai, from, Position(target), &shape, &flag);
        Vector3 place = Position(target);
        if (!found) {
            auto z = place.z;
            auto y = place.y;
            place = Vector3(0.0f + place.x, y + 20.0f, z + 0.0f);
            Vector3 above = place;
            found = PathClear(ai, from, above, &shape, &flag);
            if (!found) {
                place = Position(target);
                place.y -= 20.0f;
                Vector3 below = place;
                found = PathClear(ai, from, below, &shape, &flag);
            }
        }
        if (found) {
            *out = place;
            return true;
        }
    } else {
        bool found = PathClear(ai, from, Translation(fn_7100d36a2c(ShapeOf(listener_collider))), &shape, &flag);
        Vector3 place = Translation(fn_7100d36a2c(ShapeOf(listener_collider)));
        if (found) {
            *out = place;
            return true;
        }
        found = PathClear(ai, from, Translation(fn_7100d36a2c(ShapeOf(chest_collider))), &shape, &flag);
        place = Translation(fn_7100d36a2c(ShapeOf(chest_collider)));
        if (found) {
            *out = place;
            return true;
        }
        found = PathClear(ai, from, Translation(fn_7100d36a2c(ShapeOf(leg_collider))), &shape, &flag);
        place = Translation(fn_7100d36a2c(ShapeOf(leg_collider)));
        if (found) {
            *out = place;
            return true;
        }
    }
    return false;
}
