// Unit 1428 (CMorphBallMovement's neighbourhood): queries the collision tracker with the owner's shape,
// shrunk to 97% for the query, at the owner's transform moved to the given point, and returns the closest hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/Matrix44.h"
#include "game/UnkGameManager.h"
#include "game/UnkHit_l948b68.h"
#include "game/UnkProbeXY_l9488d8.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::RefCounted;

// The vtable of this query's callback (reached through the GOT).
extern void* g_unk_7101a84618[];

struct UnkProbePos_l9488d8 {
    f32 x, y, z;
};

// The query's callback object: the closest hit so far and the query's origin. The vtables (reached through
// the GOT) are the callback's and its base's.
struct UnkProbeQuery_l9488d8 {
    void** vtable;
    UnkHit_l948b68 hit;
    bool field_0x50;
    UnkProbeXY_l9488d8 origin_xy;
    f32 origin_z;

    explicit UnkProbeQuery_l9488d8(UnkProbeXY_l9488d8 xy, f32 z) {
        vtable = g_unk_7101a84618 + 2;
        field_0x50 = false;
        origin_xy = xy;
        origin_z = z;
    }
    ~UnkProbeQuery_l9488d8() { vtable = g_unk_7101a20ed8 + 2; }
};

// The shape queried: slot 0x10 restores it, 0x18 gives its kind, 0x30 scales it and 0x40 gives the shape
// a kind-2 one stands for.
struct UnkProbeShape_l9488d8 {
    void** vtable;

    void Restore() { reinterpret_cast<void (*)(UnkProbeShape_l9488d8*)>(vtable[0x10 / 8])(this); }
    s32 Kind() { return reinterpret_cast<s32 (*)(UnkProbeShape_l9488d8*)>(vtable[0x18 / 8])(this); }
    void Scale(f32 factor) {
        reinterpret_cast<void (*)(UnkProbeShape_l9488d8*, f32)>(vtable[0x30 / 8])(this, factor);
    }
    UnkProbeShape_l9488d8* Inner() {
        return reinterpret_cast<UnkProbeShape_l9488d8* (*)(UnkProbeShape_l9488d8*)>(vtable[0x40 / 8])(this);
    }
};

struct UnkProbeBody_l9488d8 {
    u8 pad_0x0[0x158];
    UnkProbeShape_l9488d8* shape;  // 0x158
};

struct UnkProbeActor_l9488d8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};

struct UnkProbeSelf_l9488d8 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkProbeActor_l9488d8* actor;  // 0x30
    u8 pad_0x38[0x18c - 0x38];
    UnkProbeXY_l9488d8 pos_xy;  // 0x18c
    f32 pos_z;                  // 0x194
    u8 pad_0x198[0x3c8 - 0x198];
    u32 collision_mask;  // 0x3c8

    UnkProbeBody_l9488d8* Body() {
        return reinterpret_cast<UnkProbeBody_l9488d8* (*)(UnkProbeSelf_l9488d8*)>(vtable[0x2a8 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkProbeSelf_l9488d8, collision_mask) == 0x3c8, "layout");

UnkHit_l948b68 fn_71009488d8(UnkProbeSelf_l9488d8* self, const UnkProbePos_l9488d8& at) {
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    UnkProbeShape_l9488d8* body = self->Body()->shape;
    UnkProbeShape_l9488d8* shape = (body->Kind() == 2 ? body : nullptr)->Inner();
    shape->Scale(0.97f);
    base::math::Matrix44 xf;
    base::math::CopyMatrix(&xf, fn_710002614c(&self->actor->transform));
    f32 x = at.x;
    f32 y = at.y;
    f32 z = at.z;
    xf.m[3] = x;
    xf.m[7] = y;
    xf.m[11] = z;
    UnkProbeQuery_l9488d8 query(self->pos_xy, self->pos_z);
    QueryCollisionTreeForTransformedShapeOverlaps(tree, self->collision_mask, reinterpret_cast<UnkShape*>(shape),
                  reinterpret_cast<const UnkMtx44*>(&xf), &query, 0);
    shape->Restore();
    return query.hit;
}

// What the hit's object reference points to.
struct UnkHitObject_l948718 : RefCounted {
    void* target;  // 0x10
};

struct UnkBallShape_l948718 {
    void** vtable;
    u8 pad_0x8[0xa0];
    f32 radius;  // 0xa8
};

inline bool Hits(const UnkHit_l948b68& hit) {
    const UnkHitObject_l948718* object = static_cast<const UnkHitObject_l948718*>(hit.object.ptr);
    return object && object->target;
}

inline bool HitsAt(UnkProbeSelf_l9488d8* self, const UnkProbePos_l9488d8& at) {
    return Hits(fn_71009488d8(self, at));
}

void fn_7100948718(UnkProbeSelf_l9488d8* self, UnkProbePos_l9488d8* pos) {
    const UnkHit_l948b68 hit = fn_71009488d8(self, *pos);
    if (!Hits(hit))
        return;

    reinterpret_cast<void (*)(UnkProbeSelf_l9488d8*, const UnkHit_l948b68&)>(self->vtable[0x218 / 8])(self, hit);
    UnkProbeShape_l9488d8* shape = self->Body()->shape;
    UnkBallShape_l948718* ball = reinterpret_cast<UnkBallShape_l948718*>(shape->Kind() == 2 ? shape : nullptr);

    const f32 x = ball->radius * hit.normal.x + hit.point.x;
    const f32 y = ball->radius * hit.normal.y + hit.point.y;
    const f32 z = ball->radius * hit.normal.z + hit.point.z;
    pos->x = x;
    pos->y = y;
    pos->z = z;

    if (HitsAt(self, *pos)) {
        const f32 back_x = hit.point.x - ball->radius * hit.field_0x20.x;
        const f32 back_y = hit.point.y - ball->radius * hit.field_0x20.y;
        const f32 back_z = hit.point.z - ball->radius * hit.field_0x20.z;
        pos->x = back_x;
        pos->y = back_y;
        pos->z = back_z;
    }
}
