// UnkTU1128's unit (tools/tu_map.py): runs the AI path's side search from the owner toward the walker's
// goal and hands the movement (+0x218) a request along the side found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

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
using base::math::Vector3;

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

// The AI at the owner's +0x240.
struct UnkSteerAI_l7061e0 {
    void** vtable;
    u8 pad_0x8[0x60];
    UnkSteerPath_l7061e0 path;

    f32 vf_0x178(bool arg) { return reinterpret_cast<f32 (*)(UnkSteerAI_l7061e0*, bool)>(vtable[0x178 / 8])(this, arg); }
    f32 vf_0x6f0() { return reinterpret_cast<f32 (*)(UnkSteerAI_l7061e0*)>(vtable[0x6f0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkSteerAI_l7061e0, path) == 0x68, "path");

struct UnkSteerOwner_l7061e0 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;
    u8 pad_0x78[0x1a0];
    UnkSteerMovement_l7061e0* movement;
    u8 pad_0x220[0x20];
    UnkSteerAI_l7061e0* ai;
};
static_assert(__builtin_offsetof(UnkSteerOwner_l7061e0, movement) == 0x218, "movement");
static_assert(__builtin_offsetof(UnkSteerOwner_l7061e0, ai) == 0x240, "ai");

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
    Vector3 position;
};

// The walker's nodes.
struct UnkSteerNodes_l7061e0 {
    void** vtable;
    u32 count;
    alignas(UnkSteerEntry_l7061e0) u8 storage[528 * sizeof(UnkSteerEntry_l7061e0)];

    UnkSteerEntry_l7061e0& operator[](u32 i) { return reinterpret_cast<UnkSteerEntry_l7061e0*>(storage)[i]; }
};

// The path walker at +0x18.
struct UnkSteerWalker_l7061e0 {
    u8 pad_0x0[0x24];
    Vector3 direction;
    u8 pad_0x30[0x12a88];
    UnkSteerSet_l7061e0 set;
    u8 pad_0x12ac0[0x8];
    UnkSteerNodes_l7061e0 nodes;
    u8 pad_0x37cd8[0x2f0];
    UnkSteerTarget_l7061e0 target;
    u32 field_0x37fd8;
};
static_assert(__builtin_offsetof(UnkSteerWalker_l7061e0, set) == 0x12ab8, "set");
static_assert(__builtin_offsetof(UnkSteerWalker_l7061e0, nodes) == 0x12ac8, "nodes");
static_assert(__builtin_offsetof(UnkSteerWalker_l7061e0, target) == 0x37fc8, "target");
static_assert(__builtin_offsetof(UnkSteerWalker_l7061e0, field_0x37fd8) == 0x37fd8, "field_0x37fd8");

struct UnkSteerTask_l7061e0 {
    u8 pad_0x0[0x10];
    UnkSteerOwner_l7061e0* owner;
    UnkSteerWalker_l7061e0* walker;
};

// What the side search fills: the side's two ends and a distance.
struct UnkSteerSide_l7061e0 {
    CVector2D start;
    CVector2D end;
    f32 distance;

    UnkSteerSide_l7061e0() : start(), end(), distance(-1.0f) {}
};

// A value that may be unset.
template <typename T>
struct UnkSteerOpt_l7061e0 {
    T value;
    bool set;

    void Set(const T& v) {
        value = v;
        set = true;
    }
};

struct UnkSteerOptVec3Data_l7061e0 {
    Vector3 value;
    bool set;

    void Set(const Vector3& v) {
        value = v;
        set = true;
    }
};

// Constructing it clears the value and the flag.
struct UnkSteerOptVec3_l7061e0 : UnkSteerOptVec3Data_l7061e0 {
    UnkSteerOptVec3_l7061e0() : UnkSteerOptVec3Data_l7061e0() {}
};

// The request handed to the movement.
struct UnkSteerRequest_l7061e0 {
    void** vtable;
    UnkSteerOpt_l7061e0<u32> id;        // 0x8
    UnkSteerOpt_l7061e0<f32> distance;  // 0x10
    UnkSteerOptVec3_l7061e0 field_0x18;
    UnkSteerOptVec3_l7061e0 direction;  // 0x28
    u32 field_0x38;
    UnkSteerOpt_l7061e0<bool> field_0x3c;
    UnkSteerOpt_l7061e0<bool> field_0x3e;
    UnkSteerOpt_l7061e0<bool> field_0x40;
    Vector3 point;                      // 0x44
    bool has_point;                     // 0x50
    UnkSteerOpt_l7061e0<bool> field_0x51;

    UnkSteerRequest_l7061e0() : field_0x18(), direction() {
        vtable = g_unk_7101a24db8 + 2;
        field_0x3e.set = false;
        field_0x40.set = false;
        field_0x51.set = false;
        field_0x38 = 1;
    }
};
static_assert(__builtin_offsetof(UnkSteerRequest_l7061e0, field_0x18) == 0x18, "field_0x18");
static_assert(__builtin_offsetof(UnkSteerRequest_l7061e0, point) == 0x44, "point");
static_assert(__builtin_offsetof(UnkSteerRequest_l7061e0, field_0x51) == 0x51, "field_0x51");

// The x and y of `v`.
static inline void Flatten_l7061e0(CVector2D* out, const Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(&v));
}

// The point `v` at height `z`.
static inline Vector3 AtHeight_l7061e0(const CVector2D& v, f32 z) {
    return Vector3(v.x, v.y, z);
}

static inline f32 Distance_l7061e0(const Vector3& from, const CVector2D& to) {
    CVector2D flat;
    Flatten_l7061e0(&flat, from);
    f32 dx = flat.x - to.x;
    f32 dy = flat.y - to.y;
    return sqrtf(dx * dx + dy * dy);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71007061e0(UnkSteerTask_l7061e0* self, bool along_side, f32* distance, f32 margin) {
    UnkSteerMovement_l7061e0* movement = self->owner->movement;
    if (!movement || fn_71010cc3a4(movement) != 1)
        return false;

    CVector2D from;
    {
        Vector3 pos = fn_7100d7c7a0(reinterpret_cast<const UnkEntityCollided*>(self->owner));
        Flatten_l7061e0(&from, pos);
    }
    UnkSteerAI_l7061e0* ai = self->owner->ai;
    UnkSteerPath_l7061e0* path = &ai->path;
    CVector2D point = {0.0f, 0.0f};
    bool forward = true;
    bool blocked = false;
    u32 edge = 0xffffffff;
    u32 other = 0xffffffff;
    f32 side_distance = 0.0f;
    f32 limit = ai->vf_0x6f0();
    UnkSteerSide_l7061e0 side;
    UnkSteerWalker_l7061e0* walker = self->walker;
    Vector3 target = walker->target.position;
    u32 target_id = walker->target.id;

    bool found;
    {
        CVector2D to;
        Flatten_l7061e0(&to, target);
        CVector2D facing;
        Vector3 direction;
        if (along_side) {
            facing = CVector2D{0.0f, 0.0f};
        } else {
            direction = self->walker->direction;
            Flatten_l7061e0(&facing, direction);
        }
        CVector2D axis;
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        Vector3 column(m.m[2], m.m[6], m.m[10]);
        Flatten_l7061e0(&axis, column);
        found = fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(path), &from, &to, &facing, &axis,
                                   (movement->field_0xa0c != 0) ^ (movement->field_0x971 != 0), &point,
                                   reinterpret_cast<u32*>(&forward), limit, &blocked, reinterpret_cast<f32*>(&edge),
                                   reinterpret_cast<f32*>(&other), reinterpret_cast<u32*>(&side_distance),
                                   reinterpret_cast<UnkAIPathSearchOut*>(&side), std::function<void()>());
    }

    if (!fn_7100707d28(reinterpret_cast<char*>(self->walker)))
        *distance = side_distance;
    if (!found)
        return true;

    Vector3 hit = AtHeight_l7061e0(point, target.z);
    f32 dist = Distance_l7061e0(hit, movement->position);
    bool answer = walker->set.vf_0x20();
    if (target_id != 0xffffffff && answer) {
        f32 reach = margin;
        if (walker->nodes[target_id].field_0x1a != -1 && walker->nodes[target_id].field_0x36 != -1) {
            reach = 10.0f;
        } else if (dist <= self->owner->ai->vf_0x178(false)) {
            UnkSegment2D seg = ai->path.Edge(edge);
            UnkVec2Result normal = fn_7100125e78(&seg);
            if (!fn_71001196d8(reinterpret_cast<UnkPolygon2D_71001196d8*>(path), edge, &movement->position, forward,
                               self->owner->ai->vf_0x178(false), &point, &normal))
                reach = self->owner->ai->vf_0x178(false) + reach;
        }
        if (dist <= reach)
            *distance = 0.0f;
    }

    // The unit direction along the side, the way the path goes.
    bool ahead = forward;
    f32 dx = side.end.x - side.start.x;
    f32 dy = side.end.y - side.start.y;
    f32 length = sqrtf(dx * dx + dy * dy);
    if (ahead) {
        if (length != 0.0f) {
            f32 inv = 1.0f / length;
            dx *= inv;
            dy *= inv;
        }
    } else {
        if (length != 0.0f) {
            f32 inv = 1.0f / length;
            dx *= inv;
            dy *= inv;
        }
        dx = -dx;
        dy = -dy;
    }

    UnkSteerRequest_l7061e0 request;
    request.id.Set(self->walker->field_0x37fd8);
    request.distance.Set(*distance);
    request.field_0x3c.Set(true);
    request.point = hit;
    request.has_point = true;
    if (side_distance != 0.0f) {
        request.direction.Set(Vector3(dx, dy, 0.0f));
        Vector3 facing;
        if (along_side)
            facing = Vector3(dx, dy, 0.0f);
        else
            facing = self->walker->direction;
        request.field_0x18.Set(facing);
    }
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->owner->movement), &request, 1);
    return true;
}
