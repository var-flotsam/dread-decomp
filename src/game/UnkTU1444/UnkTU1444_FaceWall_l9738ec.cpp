// Unit 1444 of tools/tu_map.py: puts the owner against the wall its stored target names: moves it to the
// wall's point, turns it to the target's angles (the side axes mirrored when +0x1ff is set) and, unless it
// already faces that way or is a side enemy, stores the new angles.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU376.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkUnit1444_o0309;
struct UnkUnit1444_ovb0177;
void fn_7100077a60(Matrix44* mat, f32 a, f32 b, f32 c);
void fn_71000769f0(base::math::Matrix44* out, const void* a, const void* b, const void* c, const void* d);
// The origin the facing matrix is built at.
__attribute__((visibility("hidden"))) extern const f32 g_unk_710164b31c[3];

// The stored target: the side of the wall (0xff for none) and the angles to face.
struct UnkWallTarget_l9738ec {
    u8 pad_0x0[0x1c];
    u8 side;  // 0x1c
    u8 pad_0x1d[0xb];
    f32 angle_x;  // 0x28
    f32 angle_y;  // 0x2c
    f32 angle_z;  // 0x30
    u8 pad_0x34[0x100 - 0x34];

    UnkWallTarget_l9738ec() { fn_71002b57bc(AsObject()); }
    ~UnkWallTarget_l9738ec() { fn_71002b6094(AsObject()); }
    UnkObject_0x100* AsObject() { return reinterpret_cast<UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkWallTarget_l9738ec) == 0x100, "layout");

struct UnkWallState_l9738ec {
    u8 pad_0x0[0x70];
    u32 state;  // 0x70
};

struct UnkWallAI_l9738ec {
    void** vtable;
    u8 pad_0x8[0x16e6 - 0x8];
    u8 wall_side;  // 0x16e6

    void vf_0x598(UnkWallTarget_l9738ec* target) {
        reinterpret_cast<void (*)(UnkWallAI_l9738ec*, UnkWallTarget_l9738ec*)>(vtable[0x598 / 8])(this, target);
    }
};

struct UnkWallMovement_l9738ec {
    void** vtable;
    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkWallMovement_l9738ec*)>(vtable[0])(this);
    }
};

struct UnkWallOwner_l9738ec {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1b8 - 0x94];
    UnkWallState_l9738ec* state;  // 0x1b8
    u8 pad_0x1c0[0x1f0 - 0x1c0];
    UnkWallMovement_l9738ec* movement;  // 0x1f0
    u8 pad_0x1f8[0x240 - 0x1f8];
    UnkWallAI_l9738ec* ai;  // 0x240
    u8 pad_0x248[0x3b0 - 0x248];
    bool moved;  // 0x3b0
    u8 pad_0x3b1[0xf];
    bool turned;  // 0x3c0

    void vf_0x118(Transform* x, u32* what) {
        reinterpret_cast<void (*)(UnkWallOwner_l9738ec*, Transform*, u32*)>(vtable[0x118 / 8])(this, x, what);
    }
    bool IsSideEnemy() {
        return movement && fn_710009d50c(movement->vf_0x0(), fn_71009b57c4());
    }
};
static_assert(__builtin_offsetof(UnkWallOwner_l9738ec, turned) == 0x3c0, "layout");

struct UnkWallSensor_l9738ec {
    void** vtable;
    base::math::Vector3 vf_0x370() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkWallSensor_l9738ec*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkUnit1444_l9738ec {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkWallOwner_l9738ec* owner;  // 0x30
    UnkWallSensor_l9738ec* sensor;  // 0x38
    u8 pad_0x40[0x90];
    UnkWallTarget_l9738ec target;  // 0xd0
    bool has_target;  // 0x1d0
    u8 pad_0x1d1[2];
    u8 side;  // 0x1d3
    bool use_side;  // 0x1d4
    u8 pad_0x1d5[0x1ff - 0x1d5];
    bool mirrored;  // 0x1ff
};
static_assert(__builtin_offsetof(UnkUnit1444_l9738ec, mirrored) == 0x1ff, "layout");

// The vector, or its opposite when mirrored.
static inline base::math::Vector3 Mirror(const base::math::Vector3& v, bool mirrored) {
    if (mirrored)
        return -v;
    return v;
}
// A column of the matrix's rotation.
static inline base::math::Vector3 Axis(const base::math::Matrix44& matrix, int column) {
    return base::math::Vector3(matrix.m[column], matrix.m[4 + column], matrix.m[8 + column]);
}

// The vector's x and y.
static inline void Flatten(CVector2D* out, const base::math::Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(&v));
}

static inline f32 Dot(const CVector2D& a, const CVector2D& b) { return a.x * b.x + a.y * b.y; }

// The owner's component at +0x240, or null without an owner.
static inline UnkWallAI_l9738ec* AIOf(const UnkWallOwner_l9738ec* owner) { return owner ? owner->ai : nullptr; }

// Whether the dot product of the two is under 0.99.
static inline bool Differ(const CVector2D& a, const CVector2D& b) { return Dot(a, b) < 0.99f; }

void fn_71009738ec(UnkUnit1444_ovb0177* unit) {
    UnkUnit1444_l9738ec* self = reinterpret_cast<UnkUnit1444_l9738ec*>(unit);
    UnkWallState_l9738ec* state = self->owner->state;
    if (state && state->state == 2)
        return;

    UnkWallTarget_l9738ec target;
    if (self->has_target)
        fn_71002b5c90(target.AsObject(), self->target.AsObject());
    self->owner->ai->vf_0x598(&target);

    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    if (!manager->navmesh || target.side == 0xff)
        return;

    base::math::Vector3 wall = fn_7100973658(reinterpret_cast<UnkUnit1444_o0309*>(self));
    u8 side = self->use_side ? self->side : 0;
    AIOf(self->owner)->wall_side = side;
    UnkWallOwner_l9738ec* owner = self->owner;
    owner->xform.SetTranslation(wall);
    {
        u32 moved = 1;
        owner->vf_0x118(&owner->xform, &moved);
    }
    owner->moved = true;

    base::math::Matrix44 rotation;
    for (int i = 0; i < 16; ++i)
        rotation.m[i] = 0.0f;
    rotation.m[15] = 1.0f;
    rotation.m[10] = 1.0f;
    rotation.m[5] = 1.0f;
    rotation.m[0] = 1.0f;
    fn_7100077a60(&rotation, target.angle_x, target.angle_y, target.angle_z);

    bool mirrored = self->mirrored;
    base::math::Matrix44 facing;
    {
        base::math::Vector3 side_axis = Mirror(Axis(rotation, 0), mirrored);
        base::math::Vector3 up_axis = Axis(rotation, 1);
        base::math::Vector3 front_axis = Mirror(Axis(rotation, 2), mirrored);
        fn_71000769f0(&facing, &side_axis, &up_axis, &front_axis, g_unk_710164b31c);
    }

    CVector2D front_flat;
    CVector2D wanted_flat;
    CVector2D up_flat;
    CVector2D current_flat;
    Flatten(&front_flat, Axis(facing, 2));
    Flatten(&wanted_flat, self->sensor->vf_0x370());
    if (!Differ(front_flat, wanted_flat) || self->owner->IsSideEnemy()) {
        Flatten(&up_flat, Axis(facing, 1));
        Flatten(&current_flat, Axis(self->owner->xform.GetMatrix(), 1));
        if (!Differ(up_flat, current_flat) || self->owner->IsSideEnemy())
            return;
    }

    AIOf(self->owner)->wall_side = side;
    owner = self->owner;
    base::math::Vector3 angles = fn_7100076acc(reinterpret_cast<const Transform*>(&facing));
    owner->xform.SetAngle(angles);
    u32 turned = 2;
    owner->vf_0x118(&owner->xform, &turned);
    owner->turned = true;
}
