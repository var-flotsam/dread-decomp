// UnkTU1126: steers the owner's movement towards the goal, or towards a point 150 further along the path when there
// is one, looking along the way or as the request says; marks the request done once the target is in range.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkVec3.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

// SNavMeshPath's unit.
struct UnkNavMeshPath_l2ac84c;
struct UnkNavMeshPath_l2aca40;
struct UnkNavMeshPath_l2acbac;
void fn_71002ac84c(UnkNavMeshPath_l2ac84c* self, const UnkVec3* point, s32* segment, f32* fraction, f32* distance);
f32 fn_71002aca40(UnkNavMeshPath_l2aca40* self, s32 segment, f32 fraction);
void fn_71002acbac(UnkNavMeshPath_l2acbac* self, f32 distance, u32* segment, f32* fraction);
bool fn_71002adec8(char* path);  // whether the path is usable

// A node of a path (0x120 bytes): its links to its neighbours and the point to cross at.
struct UnkPathNode_l704b8c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* vf_0x18();  // the node's position
    u8 pad_0x8[0x12];
    s16 field_0x1a;
    CVector2D point;  // 0x1c
    u8 pad_0x24[0x12];
    s16 field_0x36;
    u8 pad_0x38[0xe8];
};
static_assert(sizeof(UnkPathNode_l704b8c) == 0x120, "layout");

#pragma pack(push, 4)
struct UnkNodeList_l704b8c {
    u8 pad_0x0[0xc];
    u8 storage[sizeof(UnkPathNode_l704b8c)];  // 0xc: the nodes, one after another

    UnkPathNode_l704b8c* begin() { return reinterpret_cast<UnkPathNode_l704b8c*>(storage); }
};
#pragma pack(pop)

// The request: where to go and look, and the path there.
struct UnkRequest_l704b8c {
    u8 pad_0x0[0x18];
    CVector3D target;  // 0x18
    Vector3 look;      // 0x24
    u8 pad_0x30[0x12ab8 - 0x30];
    char path[0x10];           // 0x12ab8
    UnkNodeList_l704b8c list;  // 0x12ac8: the path's nodes
    u8 pad_0x12bf4[0x37fcc - 0x12bf4];
    Vector3 goal;                // 0x37fcc
    f32 speed;                   // 0x37fd8
    bool done;                   // 0x37fdc

    Vector3 Goal() const { return goal; }
};
static_assert(__builtin_offsetof(UnkRequest_l704b8c, done) == 0x37fdc, "layout");

struct UnkMovementConfig_l704b8c {
    virtual const base::reflection::CClass* refl_GetDynamicClass();
    u8 pad_0x8[0x1c1];
    bool look_horizontally;  // 0x1c9: CCharClassEnemyMovement::bLookAtHorizontalDir
};
static_assert(__builtin_offsetof(UnkMovementConfig_l704b8c, look_horizontally) == 0x1c9, "layout");

struct UnkMovement_l704b8c {
    u8 pad_0x0[0x10];
    UnkMovementConfig_l704b8c* config;  // 0x10
};

struct UnkOwner_l704b8c {
    u8 pad_0x0[0x38];
    f32 transform[4][4];  // 0x38: a Transform, whose matrix comes first
    u8 pad_0x78[0x1a0];
    UnkMovement_l704b8c* movement;  // 0x218

    CVector3D Position() const { return CVector3D{transform[0][3], transform[1][3], transform[2][3]}; }
};
static_assert(__builtin_offsetof(UnkOwner_l704b8c, movement) == 0x218, "layout");

struct UnkSteering_l704b8c {
    u8 pad_0x0[0x10];
    UnkOwner_l704b8c* owner;      // 0x10
    UnkRequest_l704b8c* request;  // 0x18
};

template <class T>
struct UnkOptional_l704b8c {
    T value;
    bool has;

    void operator=(const T& v) {
        value = v;
        has = true;
    }
};

// The block a movement takes (fn_71010c7e6c): what to change of its speeds and directions.
struct UnkMoveParams_l704b8c {
    void** vtable;
    UnkOptional_l704b8c<f32> speed;      // 0x8
    UnkOptional_l704b8c<f32> distance;   // 0x10
    UnkOptional_l704b8c<Vector3> look;  // 0x18
    UnkOptional_l704b8c<Vector3> move;  // 0x28
    u32 kind;                            // 0x38
    bool field_0x3c;
    bool field_0x3d;

    UnkMoveParams_l704b8c() {
        speed.has = false;
        distance.has = false;
        look.has = false;
        move.has = false;
        vtable = g_unk_7101a2e208 + 2;
        field_0x3d = false;
        kind = 3;
    }
};
static_assert(__builtin_offsetof(UnkMoveParams_l704b8c, kind) == 0x38, "layout");

// The x and y of a point.
static inline void Project(CVector2D* out, const CVector3D& v) {
    fn_710007b430(out, &v);
}
static inline void Project(CVector2D* out, const Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(&v));
}

// Normalises in place by the reciprocal of the length, leaving a zero vector as it is.
static inline void NormalizeFast(CVector2D& v) {
    f32 length = base::math::Length(v);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        v.x *= inverse;
        v.y *= inverse;
    }
}

// Whether the value is further than 0.001 from zero.
static inline bool IsNonZero(f32 value) {
    return value - 0.001f > 0.0f || value + 0.001f < 0.0f;
}

// The movement's class data when it is an enemy's.
static inline UnkMovementConfig_l704b8c* EnemyConfig(UnkMovement_l704b8c* movement) {
    UnkMovementConfig_l704b8c* config = movement->config;
    if (config && fn_710009d50c(config->refl_GetDynamicClass(), fn_710095629c()))
        return config;
    return nullptr;
}

bool fn_7100704b8c(UnkSteering_l704b8c* self, bool look_ahead, f32 range, f32* distance) {
    UnkMovement_l704b8c* movement = self->owner->movement;
    if (!movement)
        return false;
    if (fn_71010cc3a4(movement) != 3)
        return false;

    CVector2D position;
    Project(&position, self->owner->Position());
    CVector2D goal;
    Project(&goal, self->request->Goal());
    CVector2D target;
    Project(&target, self->request->target);

    UnkRequest_l704b8c* request = self->request;
    if (fn_71002adec8(request->path)) {
        u32 segment = 0;
        f32 fraction = 0.0f;
        UnkNodeList_l704b8c* list = &request->list;
        fn_71002ac84c(reinterpret_cast<UnkNavMeshPath_l2ac84c*>(list),
                      reinterpret_cast<const UnkVec3*>(&static_cast<const CVector3D&>(self->owner->Position())),
                      reinterpret_cast<s32*>(&segment), &fraction, nullptr);
        f32 along = fn_71002aca40(reinterpret_cast<UnkNavMeshPath_l2aca40*>(list), segment, fraction);
        fn_71002acbac(reinterpret_cast<UnkNavMeshPath_l2acbac*>(list), along + 150.0f, &segment, &fraction);
        u32 index = segment;
        UnkPathNode_l704b8c* node = &list->begin()[index];
        if (node->field_0x1a != -1 && node->field_0x36 != -1) {
            goal.x = node->point.x;
            goal.y = node->point.y;
        } else {
            UnkPathNode_l704b8c* next = &list->begin()[index + 1];
            CVector2D start;
            Project(&start, *node->vf_0x18());
            CVector2D end;
            Project(&end, *next->vf_0x18());
            UnkSegment2D line(start, end);
            CVector2D step = line.end - line.start;
            NormalizeFast(step);
            step = step * fraction;
            goal = step * fn_7100125fbc(&line) + line.start;
        }
    }

    CVector2D direction = goal - position;
    NormalizeFast(direction);
    f32 left = base::math::Length(position - goal);
    if (left <= range)
        left = 0.0f;
    *distance = left;

    Vector3 look(0.0f, 0.0f, 0.0f);
    if (look_ahead) {
        if (IsNear(direction.x, 0.0f) && IsNear(direction.y, 0.0f)) {
            const f32* m = reinterpret_cast<const f32*>(
                &fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->transform)));
            look = Vector3(m[2], m[6], m[10]);
        } else {
            look.x = direction.x;
            look.y = direction.y;
            if (self->owner && self->owner->movement) {
                UnkMovementConfig_l704b8c* config = EnemyConfig(self->owner->movement);
                if (config && config->look_horizontally) {
                    if (direction.x > 0.0f)
                        look = Vector3(1.0f, 0.0f, 0.0f);
                    else
                        look = Vector3(-1.0f, 0.0f, 0.0f);
                }
            }
        }
    } else {
        const Vector3 wanted = self->request->look;
        if (IsNonZero(wanted.x) || IsNonZero(wanted.y) || IsNonZero(wanted.z))
            look = wanted;
    }

    {
        UnkMoveParams_l704b8c params;
        params.move = Vector3(direction.x, direction.y, 0.0f);
        params.distance = *distance;
        params.look = look;
        params.speed = self->request->speed;
        fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->owner->movement), &params, 1);
    }

    if (base::math::Length(position - target) <= range)
        self->request->done = true;
    return true;
}
