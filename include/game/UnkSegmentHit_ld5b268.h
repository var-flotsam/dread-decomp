#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkTU365.h"
#include "types.h"

// The hit of a segment swept through the collision tree. Names and layouts are placeholders.

struct UnkTree;

struct UnkHitObject_ld5b268 : base::RefCounted {};

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_ld5b268 {
    UnkHitObject_ld5b268* ptr;

    UnkHitRef_ld5b268() : ptr(nullptr) {}
    ~UnkHitRef_ld5b268() {
        if (UnkHitObject_ld5b268* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_ld5b268& operator=(const UnkHitRef_ld5b268& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkHitVec_ld5b268 {
    f32 x, y, z;

    UnkHitVec_ld5b268(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_ld5b268& operator=(const UnkHitVec_ld5b268& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): two references, an id, three vectors and flags.
struct UnkHit_ld5b268 {
    UnkHitRef_ld5b268 object;
    UnkHitRef_ld5b268 field_0x8;
    s32 id;
    UnkHitVec_ld5b268 point;
    UnkHitVec_ld5b268 field_0x20;
    UnkHitVec_ld5b268 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_ld5b268()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_ld5b268& operator=(const UnkHit_ld5b268& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkHit_ld5b268) == 0x48, "UnkHit_ld5b268 layout");

// Sweeps the segment between two points, flattened to 2D, through the tree. The callers pass two more flags
// than it reads.
bool fn_7100d5b268(UnkTree* tree, u32 mask, const base::math::CVector3D* from, const base::math::CVector3D* to,
                   UnkHit_ld5b268* out_hit, bool, bool);
