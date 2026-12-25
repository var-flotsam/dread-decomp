// Unit 2702 (CAIComponent): caps a requested value at a minimum while the owner stands at the near end of its
// path, close to it, or close to where its chase state is heading.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CEnemyMovement.h"
#include "game/UnkTU2702.h"
#include "types.h"

extern f32 g_unk_7101cb1dc0;
extern f32 g_unk_7101cb1dc4;

// The movement's chase state (at +0x8e8 of the movement).
struct UnkChaseState_1037bc {
    u8 pad_0x0[0x89];
    bool useHigh;  // 0x89
    u8 pad_0x8a[0x2];
    base::math::CVector2D pos;  // 0x8c
    u8 pad_0x94[0xac];
    u32 hasTarget;  // 0x140
    u8 pad_0x144[0x4];
    base::math::CVector2D target;  // 0x148
};

struct UnkMovement_1037bc {
    u8 pad_0x0[0x8e8];
    UnkChaseState_1037bc chase;  // 0x8e8
};

struct UnkOwner_1037bc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1a0];
    UnkMovement_1037bc* movement;  // 0x218
};

struct UnkPathPoint_1037bc {
    base::math::CVector2D pos;
    f32 z;
};

struct UnkAI_1037bc {
    u8 pad_0x0[0x30];
    UnkOwner_1037bc* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkPathPoint_1037bc* points;  // 0x68
    u32 pointCount;  // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94
    u8 pad_0x95[0x133d];
    bool checkLimits;  // 0x13d2
};

static inline bool Within(f32 dx, f32 dy) {
    return dx * dx + dy * dy < g_unk_7101cb1dc4 * g_unk_7101cb1dc4;
}

// Whether the owner stands near the end of its path it faces, or the limits put the chase target near.
static inline bool NearPathEnd(UnkAI_1037bc* self, UnkChaseState_1037bc* chase) {
    const base::math::Matrix44& transform = fn_710002614c(&self->owner->transform);
    u32 count = self->pointCount;
    u32 open = (self->closed == 0) & (count != 0);
    f32 edgeX;
    if (transform.m[2] > 0.0f) {
        u32 last = count - open;
        if (last == 0)
            return false;
        UnkSegment2D seg(self->points[last - 1].pos, open ? self->points[last].pos : self->points[0].pos);
        edgeX = seg.end.x;
    } else {
        if (count == open)
            return false;
        UnkSegment2D seg(self->points[0].pos, count == 1 ? self->points[0].pos : self->points[1].pos);
        edgeX = seg.start.x;
    }
    f32 x = self->owner->transform.m[3];
    if (!(fabsf(x - edgeX) > -0.001f))
        return false;
    f32 d = x - edgeX;
    if (d * d < g_unk_7101cb1dc4 * g_unk_7101cb1dc4)
        return true;
    if (!self->checkLimits)
        return false;
    base::math::CVector3D low = {};
    base::math::CVector3D high = {};
    if (!chase)
        return false;
    u32 kind = 1;
    if (!fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(self), reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                       reinterpret_cast<UnkBigFistLimit_ovb0050*>(&low),
                       reinterpret_cast<UnkBigFistLimit_ovb0050*>(&high)))
        return false;
    base::math::CVector2D p;
    fn_710007b430(&p, chase->useHigh ? &high : &low);
    return Within(p.x - chase->pos.x, p.y - chase->pos.y);
}

f32 fn_71011037bc(UnkAI_1037bc* self, const base::math::CVector3D* request) {
    f32 value = request->z;
    UnkMovement_1037bc* movement = self->owner->movement;
    UnkChaseState_1037bc* chase = movement && fn_71010cc3a4(movement) == 1 ? &movement->chase : nullptr;
    if (!(g_unk_7101cb1dc0 < value))
        return value;

    bool near = NearPathEnd(self, chase);
    if (chase && !near && chase->hasTarget != 0)
        near = Within(chase->target.x - chase->pos.x, chase->target.y - chase->pos.y);
    return near ? g_unk_7101cb1dc0 : value;
}
