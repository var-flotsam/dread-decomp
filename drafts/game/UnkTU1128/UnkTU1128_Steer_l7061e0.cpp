// UnkTU1128's unit (tools/tu_map.py): runs the walker's side search from the owner toward the navigation
// target and sends the movement (+0x218) a steering request along the side found.
// Inferred names, layouts and comments are unchecked unless marked.

#include <cmath>
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkTU2523.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPolygon2D_71001196d8;
bool fn_71001196d8(UnkPolygon2D_71001196d8* polygon, u32 vertex, const CVector2D* point, bool flag, f32 tolerance, void* a,
                   void* b);
bool fn_7100707d28(char* self);

// The movement at the owner's +0x218.
struct UnkSteerMovement_l7061e0 {
    u8 pad_0x0[0x971];
    u8 field_0x971;
    u8 pad_0x972[2];
    CVector2D position;
    u8 pad_0x97c[0x90];
    u8 field_0xa0c;
};
static_assert(__builtin_offsetof(UnkSteerMovement_l7061e0, position) == 0x974, "position");
static_assert(__builtin_offsetof(UnkSteerMovement_l7061e0, field_0xa0c) == 0xa0c, "field_0xa0c");

// A closed path of 3D points walked in 2D.
struct UnkSteerPath_l7061e0 {
    CVector3D* points;
    u32 count;

    UnkSegment2D Edge(u32 i) const {
        CVector3D* p = points;
        const CVector3D* cur = &p[i];
        const CVector3D* next = count - 1 == i ? p : &p[i + 1];
        return UnkSegment2D(*reinterpret_cast<const CVector2D*>(cur), *reinterpret_cast<const CVector2D*>(next));
    }
};

// The walker at the owner's +0x240.
struct UnkSteerWalker_l7061e0 {
    void** vtable;
    u8 pad_0x8[0x60];
    UnkSteerPath_l7061e0 path;

    f32 vf_0x178(bool arg) { return reinterpret_cast<f32 (*)(UnkSteerWalker_l7061e0*, bool)>(vtable[0x178 / 8])(this, arg); }
    f32 vf_0x6f0() { return reinterpret_cast<f32 (*)(UnkSteerWalker_l7061e0*)>(vtable[0x6f0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkSteerWalker_l7061e0, path) == 0x68, "path");

struct UnkSteerOwner_l7061e0 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;
    u8 pad_0x78[0x1a0];
    UnkSteerMovement_l7061e0* movement;
    u8 pad_0x220[0x20];
    UnkSteerWalker_l7061e0* walker;
};
static_assert(__builtin_offsetof(UnkSteerOwner_l7061e0, movement) == 0x218, "movement");
static_assert(__builtin_offsetof(UnkSteerOwner_l7061e0, walker) == 0x240, "walker");

struct UnkSteerSet_l7061e0 {
    void** vtable;

    bool vf_0x20() { return reinterpret_cast<bool (*)(UnkSteerSet_l7061e0*)>(vtable[0x20 / 8])(this); }
};

struct UnkSteerEntry_l7061e0 {
    u8 pad_0x0[0x1a];
    s16 field_0x1a;
    u8 pad_0x1c[0x1a];
    s16 field_0x36;
    u8 pad_0x38[0xe8];
};
static_assert(sizeof(UnkSteerEntry_l7061e0) == 0x120, "entry");

struct UnkSteerTarget_l7061e0 {
    u32 id;
    CVector3D position;
};

// The navigation state at +0x18.
struct UnkSteerNav_l7061e0 {
    u8 pad_0x0[0x24];
    CVector3D direction;
    u8 pad_0x30[0x12a88];
    UnkSteerSet_l7061e0 set;
    u8 pad_0x12ac0[0x14];
    UnkSteerEntry_l7061e0 entries[528];
    u8 pad_0x37cd4[0x2f4];
    UnkSteerTarget_l7061e0 target;
    u32 field_0x37fd8;
};
static_assert(__builtin_offsetof(UnkSteerNav_l7061e0, set) == 0x12ab8, "set");
static_assert(__builtin_offsetof(UnkSteerNav_l7061e0, entries) == 0x12ad4, "entries");
static_assert(__builtin_offsetof(UnkSteerNav_l7061e0, target) == 0x37fc8, "target");
static_assert(__builtin_offsetof(UnkSteerNav_l7061e0, field_0x37fd8) == 0x37fd8, "field_0x37fd8");

struct UnkSteerTask_l7061e0 {
    u8 pad_0x0[0x10];
    UnkSteerOwner_l7061e0* owner;
    UnkSteerNav_l7061e0* nav;
};

// What the side search fills: the side's two ends and a distance.
struct UnkSteerSide_l7061e0 {
    CVector2D start;
    CVector2D end;
    f32 distance;

    UnkSteerSide_l7061e0() : start(), end(), distance(-1.0f) {}
};

struct UnkOptVec3_l7061e0 {
    CVector3D value;
    bool set;
};

// The steering request sent to the movement.
struct UnkSteerRequest_l7061e0 {
    void** vtable;
    u32 id;
    bool has_id;
    f32 distance;
    bool has_distance;
    UnkOptVec3_l7061e0 facing;
    UnkOptVec3_l7061e0 direction;
    u32 field_0x38;
    u8 field_0x3c;
    u8 field_0x3d;
    u8 pad_0x3e;
    u8 field_0x3f;
    u8 pad_0x40;
    u8 field_0x41;
    u8 pad_0x42[2];
    CVector3D point;
    u8 field_0x50;
    u8 pad_0x51;
    u8 field_0x52;
};
static_assert(__builtin_offsetof(UnkSteerRequest_l7061e0, facing) == 0x18, "facing");
static_assert(__builtin_offsetof(UnkSteerRequest_l7061e0, point) == 0x44, "point");

bool fn_71007061e0(UnkSteerTask_l7061e0* self, bool keep_facing, f32* distance, f32 margin) {
    UnkSteerMovement_l7061e0* movement = self->owner->movement;
    if (!movement || fn_71010cc3a4(movement) != 1)
        return false;

    CVector2D from;
    {
        base::math::Vector3 pos = fn_7100d7c7a0(reinterpret_cast<const UnkEntityCollided*>(self->owner));
        fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&pos));
    }
    UnkSteerWalker_l7061e0* walker = self->owner->walker;
    UnkSteerPath_l7061e0* path = &walker->path;
    CVector2D point = {0.0f, 0.0f};
    bool forward = true;
    bool blocked = false;
    u32 edge = 0xffffffff;
    u32 other = 0xffffffff;
    f32 side_distance = 0.0f;
    f32 limit = walker->vf_0x6f0();
    UnkSteerSide_l7061e0 side;
    UnkSteerNav_l7061e0* nav = self->nav;
    CVector3D target = {nav->target.position.x, nav->target.position.y, nav->target.position.z};
    u32 target_id = nav->target.id;

    CVector2D to;
    fn_710007b430(&to, &target);
    CVector2D facing;
    if (keep_facing) {
        facing = CVector2D{0.0f, 0.0f};
    } else {
        CVector3D direction = self->nav->direction;
        fn_710007b430(&facing, &direction);
    }
    CVector2D axis;
    {
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        CVector3D column = {m.m[2], m.m[6], m.m[10]};
        fn_710007b430(&axis, &column);
    }
    bool found = fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(path),&from, &to, &facing, &axis,
                               (movement->field_0xa0c != 0) ^ (movement->field_0x971 != 0), &point,
                               reinterpret_cast<u32*>(&forward), limit, &blocked, reinterpret_cast<f32*>(&edge),
                               reinterpret_cast<f32*>(&other), reinterpret_cast<u32*>(&side_distance),
                               reinterpret_cast<UnkAIPathSearchOut*>(&side), std::function<void()>());

    if (!fn_7100707d28(reinterpret_cast<char*>(self->nav)))
        *distance = side_distance;
    if (!found)
        return true;

    CVector3D hit = {point.x, point.y, target.z};
    {
        CVector2D hit2;
        fn_710007b430(&hit2, &hit);
        f32 dx = hit2.x - movement->position.x;
        f32 dy = hit2.y - movement->position.y;
        f32 dist = sqrtf(dx * dx + dy * dy);
        bool ready = nav->set.vf_0x20();
        if (target_id != 0xffffffff && ready) {
            f32 reach = margin;
            if (nav->entries[target_id].field_0x1a != -1 && nav->entries[target_id].field_0x36 != -1) {
                reach = 10.0f;
            } else if (dist <= self->owner->walker->vf_0x178(false)) {
                UnkSegment2D seg = walker->path.Edge(edge);
                UnkVec2Result normal = fn_7100125e78(&seg);
                if (!fn_71001196d8(reinterpret_cast<UnkPolygon2D_71001196d8*>(path), edge,
                                   &movement->position, forward, self->owner->walker->vf_0x178(false), &point,
                                   &normal))
                    reach = self->owner->walker->vf_0x178(false) + reach;
            }
            if (dist <= reach)
                *distance = 0.0f;
        }
    }

    f32 dx = side.end.x - side.start.x;
    f32 dy = side.end.y - side.start.y;
    f32 len = sqrtf(dx * dx + dy * dy);
    if (forward) {
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            dx *= inv;
            dy *= inv;
        }
    } else {
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            dx *= inv;
            dy *= inv;
        }
        dx = -dx;
        dy = -dy;
    }

    UnkSteerRequest_l7061e0 request;
    request.vtable = g_unk_7101a24db8 + 2;
    request.id = self->nav->field_0x37fd8;
    request.has_id = true;
    request.distance = *distance;
    request.has_distance = true;
    request.facing.value = CVector3D{0.0f, 0.0f, 0.0f};
    request.facing.set = false;
    request.direction.value = CVector3D{0.0f, 0.0f, 0.0f};
    request.direction.set = false;
    request.field_0x38 = 1;
    request.field_0x3c = 1;
    request.field_0x3d = 1;
    request.field_0x3f = 0;
    request.field_0x41 = 0;
    request.point = hit;
    request.field_0x50 = 1;
    request.field_0x52 = 0;
    if (side_distance != 0.0f) {
        request.direction.value = CVector3D{dx, dy, 0.0f};
        request.direction.set = true;
        if (keep_facing)
            request.facing.value = CVector3D{dx, dy, 0.0f};
        else
            request.facing.value = self->nav->direction;
        request.facing.set = true;
    }
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->owner->movement), &request, 1);
    return true;
}
