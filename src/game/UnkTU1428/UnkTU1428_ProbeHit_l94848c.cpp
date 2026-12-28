// Unit 1428 (CMorphBallMovement's neighbourhood): queries the collision tracker with the owner's shape, shrunk
// to 97% for the query, at the owner's transform, and returns the closest hit; and the caller that moves the
// ball's actor out of the surface it hits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/Matrix44.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::RefCounted;

// A reference to a counted object, released when the count drops to zero.
struct UnkProbeRef_l9488d8 {
    RefCounted* ptr;

    UnkProbeRef_l9488d8() : ptr(nullptr) {}
    UnkProbeRef_l9488d8(const UnkProbeRef_l9488d8& other) : ptr(nullptr) {
        RefCounted* p = other.ptr;
        if (p) {
            ++p->ref_count;
            ptr = p;
        }
    }
    ~UnkProbeRef_l9488d8() {
        if (RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A vector copied component by component.
struct UnkProbeVec_l9488d8 {
    f32 x, y, z;

    UnkProbeVec_l9488d8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkProbeVec_l9488d8(const UnkProbeVec_l9488d8& o) : x(o.x), y(o.y), z(o.z) {}
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two vectors and
// flags.
struct UnkProbeHit_l9488d8 {
    UnkProbeRef_l9488d8 object;
    UnkProbeRef_l9488d8 field_0x8;
    s32 id;
    UnkProbeVec_l9488d8 point;
    UnkProbeVec_l9488d8 field_0x20;
    UnkProbeVec_l9488d8 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkProbeHit_l9488d8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkProbeHit_l9488d8(const UnkProbeHit_l9488d8& o)
        : object(o.object), field_0x8(o.field_0x8), id(o.id), point(o.point), field_0x20(o.field_0x20),
          normal(o.normal), field_0x38(o.field_0x38), flags(o.flags), field_0x40(o.field_0x40) {}
};
static_assert(sizeof(UnkProbeHit_l9488d8) == 0x48, "layout");

struct UnkProbeXY_l9488d8 {
    f32 x, y;
};

// The query's callback object: the closest hit so far and the query's origin. The vtables (reached through
// the GOT) are the callback's and its base's.
struct UnkProbeQuery_l94848c {
    void** vtable;
    UnkProbeHit_l9488d8 hit;
    bool field_0x50;
    u8 pad_0x51[0x58 - 0x51];
    UnkProbeXY_l9488d8 origin_xy;  // 0x58
    f32 origin_z;                  // 0x60
    u64 field_0x68;

    explicit UnkProbeQuery_l94848c(UnkProbeXY_l9488d8 xy, f32 z) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin_xy = xy;
        origin_z = z;
        field_0x68 = 0;
    }
    ~UnkProbeQuery_l94848c() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(__builtin_offsetof(UnkProbeQuery_l94848c, field_0x50) == 0x50, "layout");
static_assert(__builtin_offsetof(UnkProbeQuery_l94848c, field_0x68) == 0x68, "layout");

// The ball's shape: slot 0x10 restores it, 0x18 gives its kind, 0x30 scales it and 0x40 gives the shape
// a kind-2 one stands for.
struct UnkBallShape_l94848c {
    void** vtable;
    u8 pad_0x8[0xa0];
    f32 radius;  // 0xa8

    void Restore() { reinterpret_cast<void (*)(UnkBallShape_l94848c*)>(vtable[0x10 / 8])(this); }
    s32 Kind() { return reinterpret_cast<s32 (*)(UnkBallShape_l94848c*)>(vtable[0x18 / 8])(this); }
    void Scale(f32 factor) {
        reinterpret_cast<void (*)(UnkBallShape_l94848c*, f32)>(vtable[0x30 / 8])(this, factor);
    }
    UnkBallShape_l94848c* Inner() {
        return reinterpret_cast<UnkBallShape_l94848c* (*)(UnkBallShape_l94848c*)>(vtable[0x40 / 8])(this);
    }
};

struct UnkBallBody_l94848c {
    u8 pad_0x0[0x158];
    UnkBallShape_l94848c* shape;  // 0x158
};

struct UnkBallActor_l94848c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x3b0 - 0x78];
    bool moved;  // 0x3b0
};
static_assert(__builtin_offsetof(UnkBallActor_l94848c, moved) == 0x3b0, "layout");

struct UnkBallSelf_l94848c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkBallActor_l94848c* actor;  // 0x30
    u8 pad_0x38[0x18c - 0x38];
    UnkProbeXY_l9488d8 pos_xy;  // 0x18c
    f32 pos_z;                  // 0x194
    u8 pad_0x198[0x3c8 - 0x198];
    u32 collision_mask;  // 0x3c8
    u8 pad_0x3cc[0x2541 - 0x3cc];
    bool enabled;  // 0x2541

    UnkBallBody_l94848c* Body() {
        return reinterpret_cast<UnkBallBody_l94848c* (*)(UnkBallSelf_l94848c*)>(vtable[0x2a8 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkBallSelf_l94848c, collision_mask) == 0x3c8, "layout");
static_assert(__builtin_offsetof(UnkBallSelf_l94848c, enabled) == 0x2541, "layout");

UnkProbeHit_l9488d8 fn_710094848c(UnkBallSelf_l94848c* self) {
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    UnkBallShape_l94848c* body = self->Body()->shape;
    UnkBallShape_l94848c* shape = (body->Kind() == 2 ? body : nullptr)->Inner();
    shape->Scale(0.97f);
    base::math::Matrix44 xf;
    base::math::CopyMatrix(&xf, fn_710002614c(&self->actor->transform));
    UnkProbeQuery_l94848c query(self->pos_xy, self->pos_z);
    QueryCollisionTreeForTransformedShapeOverlaps(tree, self->collision_mask, reinterpret_cast<UnkShape*>(shape),
                                                  reinterpret_cast<const UnkMtx44*>(&xf), &query, 0);
    shape->Restore();
    return query.hit;
}

// What the hit's object reference points to.
struct UnkHitObject_l94848c : RefCounted {
    void* target;  // 0x10
};

inline bool HasTarget(const UnkProbeHit_l9488d8& hit) {
    const UnkHitObject_l94848c* object = static_cast<const UnkHitObject_l94848c*>(hit.object.ptr);
    return object && object->target;
}

inline bool StillHits(UnkBallSelf_l94848c* self) {
    return HasTarget(fn_710094848c(self));
}

// When enabled, probes at the ball's place; on a hit, moves the ball's actor out of the surface by the ball
// radius, and if that still hits, the other way instead.
void fn_71009482b0(UnkBallSelf_l94848c* self) {
    if (!self->enabled)
        return;

    const UnkProbeHit_l9488d8 hit = fn_710094848c(self);
    if (!HasTarget(hit))
        return;

    UnkBallShape_l94848c* shape = self->Body()->shape;
    UnkBallShape_l94848c* ball = shape->Kind() == 2 ? shape : nullptr;

    const f32 x = ball->radius * hit.normal.x + hit.point.x;
    const f32 y = ball->radius * hit.normal.y + hit.point.y;
    const f32 z = ball->radius * hit.normal.z + hit.point.z;
    UnkBallActor_l94848c* actor = self->actor;
    actor->moved = true;
    actor->transform.m[3] = x;
    actor->transform.m[7] = y;
    actor->transform.m[11] = z;

    if (StillHits(self)) {
        const f32 back_x = hit.point.x - ball->radius * hit.field_0x20.x;
        const f32 back_y = hit.point.y - ball->radius * hit.field_0x20.y;
        const f32 back_z = hit.point.z - ball->radius * hit.field_0x20.z;
        UnkBallActor_l94848c* moved_actor = self->actor;
        moved_actor->transform.m[3] = back_x;
        moved_actor->transform.m[7] = back_y;
        moved_actor->transform.m[11] = back_z;
        moved_actor->moved = true;
    }
}
