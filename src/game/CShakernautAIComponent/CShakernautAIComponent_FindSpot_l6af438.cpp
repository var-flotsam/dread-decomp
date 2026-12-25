// CShakernautAIComponent's unit: whether a circle (size 10) is accepted at some point of the owner's target: the
// target's position and 20 above and below it, or, when the target is ahead of and above the owner, its "Listener",
// chest and right leg colliders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU1501.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkShakernautAI_l6a6eac;
struct UnkShakernautAI_l6af438 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164a68c[];

struct UnkShakernaut_l6af8ec;
struct UnkShape;
bool fn_71006af8ec(UnkShakernaut_l6af8ec* self, const base::math::CVector3D* from, const base::math::CVector3D* to,
                   UnkShape* shape, bool* out);

static inline Transform& TransformOf(UnkActor* actor) {
    return *reinterpret_cast<Transform*>(actor->field_0x38);
}

// Whether the way from `from` to `to` is free for the shape.
static inline bool PathClear(UnkShakernautAI_l6a6eac* ai, const Vector3* from, const Vector3& to,
                             UnkLavaDropsShape_A2_b71* shape, bool* out) {
    return fn_71006af8ec(reinterpret_cast<UnkShakernaut_l6af8ec*>(ai),
                         reinterpret_cast<const base::math::CVector3D*>(from),
                         reinterpret_cast<const base::math::CVector3D*>(&to), reinterpret_cast<UnkShape*>(shape), out);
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

// Whether the actor's forward axis points from `origin` towards `position`.
static inline bool IsFacingAway(UnkActor* actor, const Vector3& position, const Vector3& origin) {
    const base::math::Matrix44& m = TransformOf(actor).GetMatrix();
    Vector3 forward(m.m[2], m.m[6], m.m[10]);
    Vector3 delta(position.x - origin.x, position.y - origin.y, position.z - origin.z);
    return delta.x * forward.x + delta.y * forward.y + delta.z * forward.z > 0.0f;
}

// Whether `origin` is below `position` with the actor facing from one to the other.
static inline bool IsAheadBelow(UnkActor* actor, const Vector3& position, const Vector3& origin) {
    return position.y > origin.y && IsFacingAway(actor, position, origin);
}

bool fn_71006af438(UnkShakernautAI_l6a6eac* ai, const Vector3* from, bool* out) {
    UnkShakernautAI_l6af438* self = reinterpret_cast<UnkShakernautAI_l6af438*>(ai);
    UnkActor* target = fn_7100d7c990(self->owner);
    if (UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608) {
        void* tree = sub->field_0x820;
        if (!target || !tree)
            return false;

        // The target's position does, unless it is up (fn_71009e12d0), above the owner and facing away from it.
        bool at_position;
        Vector3 position = Position(target);
        void* movement = target->field_0x208;
        UnkActor* other;
        if (movement && fn_71009e12d0(movement) && (other = fn_7100d7c990(self->owner)) &&
            IsAheadBelow(other, position, Position(self->owner)))
            at_position = false;
        else
            at_position = true;

        UnkLavaDropsShape_A2_b71 shape(g_unk_710164a68c, 10.0f);
        void* ball = target->field_0x210;
        if (at_position || ball) {
            if (PathClear(ai, from, Position(target), &shape, out))
                return true;
            Vector3 above = Position(target);
            above.x += 0.0f;
            above.y += 20.0f;
            above.z += 0.0f;
            if (PathClear(ai, from, above, &shape, out))
                return true;
            Vector3 place = Position(target);
            Vector3 below(place.x, place.y - 20.0f, place.z);
            if (PathClear(ai, from, below, &shape, out))
                return true;
        } else {
            CStrId leg("RightLeg003", true);
            CStrId chest("Chest001", true);
            UnkCollisionContainer* collision = target->field_0x2a0;
            UnkCollisionObject* chest_collider = fn_71008640a4(collision, &chest);
            UnkCollisionObject* listener_collider = fn_71008640a4(collision, &GameManagerIdTable().field_0x1650);
            UnkCollisionObject* leg_collider = fn_71008640a4(collision, &leg);
            bool at_listener =
                PathClear(ai, from, Translation(fn_7100d36a2c(ShapeOf(listener_collider))), &shape, out);
            bool at_chest = false;
            bool at_leg = false;
            if (!at_listener) {
                at_chest =
                    PathClear(ai, from, Translation(fn_7100d36a2c(ShapeOf(chest_collider))), &shape, out);
                if (!at_chest)
                    at_leg =
                        PathClear(ai, from, Translation(fn_7100d36a2c(ShapeOf(leg_collider))), &shape, out);
            }
            if (at_listener || at_chest || at_leg)
                return true;
        }
    }
    return false;
}
