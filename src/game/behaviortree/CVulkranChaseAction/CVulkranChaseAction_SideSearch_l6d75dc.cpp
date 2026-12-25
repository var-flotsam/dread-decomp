// CVulkranChaseAction's unit: runs the path follower's side search (fn_710035e8d8) from the actor toward its
// target, and gives the point of the path it finds and the side when it found an edge there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAIPathFollower;
struct UnkVulkranChaseAction;

// The path follower, at +0x68 of the component.
struct UnkVulkranFollower_l6d75dc {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8, the path's points
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    // The path's edges: one fewer than its points, unless it is closed.
    u32 EdgeCount() const { return count - (u32)(!closed & (count != 0)); }
};

struct UnkVulkranChaseAI_l6d75dc {
    u8 pad_0x0[0x68];
    UnkVulkranFollower_l6d75dc follower;  // 0x68
    u8 pad_0x98[0x14732 - 0x98];
    bool field_0x14732;
    bool pending;  // 0x14733
};
static_assert(__builtin_offsetof(UnkVulkranChaseAI_l6d75dc, field_0x14732) == 0x14732, "layout");

struct UnkVulkranChaseMovement_l6d75dc {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
};

struct UnkVulkranChaseAction_l6d75dc {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x10];
    UnkVulkranChaseAI_l6d75dc* ai;  // 0x30
};

// The side search's result as this function holds it: 0x14 bytes.
struct UnkVulkranSearchOut_l6d75dc {
    CVector2D a;
    CVector2D b;
    f32 distance;

    UnkVulkranSearchOut_l6d75dc() : a{0.0f, 0.0f}, b{0.0f, 0.0f}, distance(-1.0f) {}
};

// A 3D point or direction projected to 2D.
struct UnkPlanePoint_l6d75dc : CVector2D {
    explicit UnkPlanePoint_l6d75dc(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline CVector3D UnkTranslation(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

// The third column of a transform: the direction it faces.
static inline CVector3D UnkAxisZ(const base::math::Matrix44& m) {
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

// Whether a search gave an edge: both of its indices are set.
static inline bool HasEdge(s32 from, s32 to) {
    return from != -1 && to != -1;
}

bool fn_71006d75dc(UnkVulkranChaseAction* action, void* out_point, bool* outSide) {
    auto* self = reinterpret_cast<UnkVulkranChaseAction_l6d75dc*>(action);
    auto* outPoint = static_cast<CVector3D*>(out_point);
    if (!fn_7100d7c990(self->actor))
        return false;
    if (!self->ai || !self->actor->field_0x298 || !self->actor->field_0x218)
        return false;

    UnkVulkranFollower_l6d75dc* follower = &self->ai->follower;
    s32 sides = 0;  // sides found: none or one
    if (follower->EdgeCount() != 0) {
        UnkPlanePoint_l6d75dc from(UnkTranslation(self->actor));
        UnkPlanePoint_l6d75dc to(UnkTranslation(fn_7100d7c990(self->actor)));
        UnkPlanePoint_l6d75dc dir(static_cast<UnkVulkranChaseMovement_l6d75dc*>(self->actor->field_0x218)->dir);
        UnkPlanePoint_l6d75dc facing(
            UnkAxisZ(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38))));

        CVector2D point = {0.0f, 0.0f};
        bool side = false;
        bool blocked = false;
        s32 edge_from = -1;
        s32 edge_to = -1;
        f32 distance = -1.0f;
        UnkVulkranSearchOut_l6d75dc out;
        bool found = fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(follower), &from, &to, &dir, &facing,
                                   self->ai->field_0x14732, &point, reinterpret_cast<u32*>(&side), 0.0f, &blocked,
                                   reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                                   reinterpret_cast<u32*>(&distance), reinterpret_cast<UnkAIPathSearchOut*>(&out),
                                   std::function<void()>());
        if (found && HasEdge(edge_from, edge_to)) {
            outPoint->x = point.x;
            outPoint->y = point.y;
            outPoint->z = 0.0f;
            *outSide = side;
            self->ai->pending = false;
            sides = 1;
        }
    }
    return sides != 0;
}
