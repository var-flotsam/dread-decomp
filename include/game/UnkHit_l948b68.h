#pragma once

// What fn_7100948b68 (unit 1428) returns.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "types.h"

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l948b68 {
    base::RefCounted* ptr;

    UnkHitRef_l948b68() : ptr(nullptr) {}
    UnkHitRef_l948b68(const UnkHitRef_l948b68& other) : ptr(nullptr) {
        base::RefCounted* p = other.ptr;
        if (p) {
            ++p->ref_count;
            ptr = p;
        }
    }
    ~UnkHitRef_l948b68() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A vector copied component by component.
struct UnkHitVec_l948b68 {
    f32 x, y, z;

    UnkHitVec_l948b68(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l948b68(const UnkHitVec_l948b68& o) : x(o.x), y(o.y), z(o.z) {}
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two vectors and
// flags.
struct UnkHit_l948b68 {
    UnkHitRef_l948b68 object;
    UnkHitRef_l948b68 field_0x8;
    s32 id;
    UnkHitVec_l948b68 point;
    UnkHitVec_l948b68 field_0x20;
    UnkHitVec_l948b68 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l948b68()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_l948b68(const UnkHit_l948b68& o)
        : object(o.object), field_0x8(o.field_0x8), id(o.id), point(o.point), field_0x20(o.field_0x20),
          normal(o.normal), field_0x38(o.field_0x38), flags(o.flags), field_0x40(o.field_0x40) {}
};
static_assert(sizeof(UnkHit_l948b68) == 0x48, "layout");

struct UnkBallSelf_l948b68;
struct UnkBallRay_l948b68;
UnkHit_l948b68 fn_7100948b68(UnkBallSelf_l948b68* self, const UnkBallRay_l948b68& ray);
