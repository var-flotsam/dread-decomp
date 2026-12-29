#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSweepContact.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

// What the sweeps of unit 2509 give UnkSweepSinkOf: an id, a point, the normals and the param of an
// UnkSweepContact, and flags.
struct UnkIdSweepContact {
    s32 id;
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkIdSweepContact(s32 id_, const Vec3_d56604& point_, const UnkSweepContact& c, u32 flags_)
        : id(id_), point(point_), normal_a(c.normal_a), normal_b(c.normal_b), param(c.param), flags(flags_) {}
    UnkIdSweepContact(s32 id_, const Vec3_d56604& point_, const UnkSweepContact& c)
        : id(id_), point(point_), normal_a(c.normal_a), normal_b(c.normal_b), param(c.param), flags(c.flags | 8) {}
    UnkIdSweepContact(const UnkIdSweepContact& o)
        : id(o.id), point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};
