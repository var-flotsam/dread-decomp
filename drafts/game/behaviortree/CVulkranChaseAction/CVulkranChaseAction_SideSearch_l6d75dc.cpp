// CVulkranChaseAction's unit: runs the path follower's side search (fn_710035e8d8) from the actor toward
// its target and returns the point found and the side flag. Names and layouts are placeholders.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAIPathFollower;

// The follower at +0x68 of the component.
struct UnkVulkranFollower_l6d75dc {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
    u8 pad_0xc[0x20];
    u8 flag;  // 0x2c

    // Ready when the count is above one, or one with the flag set.
    bool IsReady() const { return count != (u32)(!flag & (count != 0)); }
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

// The search itself, once the follower's path is ready.
static inline bool UnkFindSide(UnkVulkranChaseAction_l6d75dc* self, CVector2D& point, bool& side, s32& edge_from,
                               s32& edge_to) {
    UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(&self->ai->follower);
    CVector2D from;
    fn_710007b430(&from, &static_cast<const CVector3D&>(UnkTranslation(self->actor)));
    CVector2D to;
    fn_710007b430(&to, &static_cast<const CVector3D&>(UnkTranslation(fn_7100d7c990(self->actor))));
    CVector2D dir;
    fn_710007b430(&dir, &static_cast<UnkVulkranChaseMovement_l6d75dc*>(self->actor->field_0x218)->dir);
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
    CVector2D facing;
    fn_710007b430(&facing, &static_cast<const CVector3D&>(UnkAxisZ(m)));

    point = CVector2D{0.0f, 0.0f};
    side = false;
    bool blocked = false;
    edge_from = -1;
    edge_to = -1;
    f32 distance = -1.0f;
    UnkAIPathSearchOut out;
    return fn_710035e8d8(follower, &from, &to, &dir, &facing, self->ai->field_0x14732, &point,
                         reinterpret_cast<u32*>(&side), 0.0f, &blocked, reinterpret_cast<f32*>(&edge_from),
                         reinterpret_cast<f32*>(&edge_to), reinterpret_cast<u32*>(&distance), &out,
                         std::function<void()>());
}

static inline s32 UnkSearchSide(UnkVulkranChaseAction_l6d75dc* self, CVector3D* outPoint, bool* outSide) {
    if (!self->ai->follower.IsReady()) {
        return 0;
    } else {
        CVector2D point;
        bool side;
        s32 edge_from;
        s32 edge_to;
        if (UnkFindSide(self, point, side, edge_from, edge_to) && edge_from != -1 && edge_to != -1) {
            outPoint->x = point.x;
            outPoint->y = point.y;
            outPoint->z = 0.0f;
            *outSide = side;
            self->ai->pending = false;
            return 1;
        }
        return 0;
    }
}

bool fn_71006d75dc(UnkVulkranChaseAction_l6d75dc* self, CVector3D* outPoint, bool* outSide) {
    if (!fn_7100d7c990(self->actor))
        return false;
    if (self->ai && self->actor->field_0x298 && self->actor->field_0x218)
        return UnkSearchSide(self, outPoint, outSide);
    return false;
}
