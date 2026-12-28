// CInfesterAIComponent's unit (tools/tu_map.py, unit 892): whether the infester ball can roll from the
// movement's point along the navigation mesh's sides to one side and reach the target's body (a box over the
// rolled part of a side touches it) before its roll distance runs out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU344.h"
#include "game/UnkTU362.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::reflection::ReflectedObject;

ReflectedObject* fn_7101193ee0(UnkActorDefFactory* self, const CStrId* id);
struct UnkActorDefEntry345;
struct UnkActorDef345;
UnkActorDefEntry345* fn_7100255334(const UnkActorDef345* self, const u64* id);

extern CStrId g_unk_71726ec438 __attribute__((visibility("hidden")));  // the infester ball's character class
extern u64 g_unk_71726ec440 __attribute__((visibility("hidden")));     // its AI component's id

// A box shape, set up from its place and size.
struct UnkInfesterBox_l5cbe00 {
    u8 raw[0xd8];

    explicit UnkInfesterBox_l5cbe00(const UnkRotatedShapeDesc_a48fe0& desc) { fn_7100d68324(Shape(), &desc); }
    ~UnkInfesterBox_l5cbe00() { fn_7100d6845c(Shape()); }
    UnkRotatedShape_a48fe0* Shape() { return reinterpret_cast<UnkRotatedShape_a48fe0*>(this); }
};

struct UnkInfesterPathState_l5cbe00 {
    u8 pad_0x0[0x8c];
    CVector2D pos;  // 0x8c
};

// The movement: its current cell (vf_0x2d0) and hit (vf_0x2d8), and its path state at +0x8e8.
struct UnkInfesterMovement_l5cbe00 {
    void** vtable;
    u8 pad_0x8[0x8e0];
    UnkInfesterPathState_l5cbe00 state;  // 0x8e8

    const u16* Cell() { return reinterpret_cast<const u16* (*)(UnkInfesterMovement_l5cbe00*)>(vtable[0x2d0 / 8])(this); }
    UnkNavMeshHit Hit() {
        return reinterpret_cast<UnkNavMeshHit (*)(UnkInfesterMovement_l5cbe00*)>(vtable[0x2d8 / 8])(this);
    }
};

struct UnkInfesterOwner_l5cbe00;

// The ball's AI component: its roll distance (vf_0xb0, scaled by +0x50c).
struct UnkInfesterBallAI_l5cbe00 {
    void** vtable;
    u8 pad_0x8[0x504];
    f32 field_0x50c;

    f32 vf_0xb0(UnkInfesterOwner_l5cbe00* owner) {
        return reinterpret_cast<f32 (*)(UnkInfesterBallAI_l5cbe00*, UnkInfesterOwner_l5cbe00*)>(vtable[0xb0 / 8])(this, owner);
    }
};

struct UnkInfesterAISlot_l5cbe00 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkInfesterOwner_l5cbe00 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x240 - 0x78];
    UnkInfesterAISlot_l5cbe00* ai;  // 0x240
};

struct UnkInfesterAI_ovb0130;
struct UnkInfesterSelf_l5cbe00 {
    u8 pad_0x0[0x30];
    UnkInfesterOwner_l5cbe00* owner;  // 0x30
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// The object when it is of the class, else null.
static inline ReflectedObject* CastTo(ReflectedObject* object, const base::reflection::CClass* (*get_class)()) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), get_class()) ? object : nullptr;
}

static inline const CVector2D& Vertex(UnkNavMesh* mesh, u16 index) {
    return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
}

// Whether `value` is within 0.01 of `target`.
static inline bool Near(f32 value, f32 target) {
    return value - 0.01f <= target && value + 0.01f >= target;
}

// Whether the side is a wall that faces left, or right.
static inline bool FacesLeft(const UnkSegment2D& side) {
    return Near(fn_7100125e78(&side).x, -1.0f) && Near(fn_7100125e78(&side).y, 0.0f);
}

static inline bool FacesRight(const UnkSegment2D& side) {
    return Near(fn_7100125e78(&side).x, 1.0f) && Near(fn_7100125e78(&side).y, 0.0f);
}

// Whether the side stops a ball that rolls in `direction` (0 left, 1 right).
static inline bool Blocks(const UnkSegment2D& side, u32 direction) {
    return direction == 1 ? FacesLeft(side) : FacesRight(side);
}

// The angle of a side from its normal, in quarter turns.
static inline f32 SideAngle(const UnkVec2Result& normal) {
    f32 angle = 0.0f;
    if (normal.x < -0.5f)
        angle = 6.2831855f;
    else if (normal.y > 0.5f)
        angle = 1.5707964f;
    else if (normal.y < -0.5f)
        angle = 4.712389f;
    return angle;
}

bool fn_71005cbe00(UnkInfesterAI_ovb0130* component, u32 direction, ReflectedObject* object) {
    UnkInfesterSelf_l5cbe00* self = reinterpret_cast<UnkInfesterSelf_l5cbe00*>(component);
    UnkInfesterMovement_l5cbe00* movement = reinterpret_cast<UnkInfesterMovement_l5cbe00*>(object);
    void* body = fn_71010d7a6c(fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner))->field_0x200);
    if (!body)
        return false;

    u32 flags = fn_7100413fd0(
        reinterpret_cast<UnkSource_7100286798*>(CastTo(self->owner->ai->component, fn_7100408b2c)));
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    u16 cell = *movement->Cell();
    u8 side = movement->Hit().side;
    f32 sign = direction == 0 ? -1.0f : 1.0f;
    UnkInfesterPathState_l5cbe00* state = fn_71010cc3a4(movement) == 1 ? &movement->state : nullptr;
    f32 x = state->pos.x;
    f32 y = state->pos.y;

    ReflectedObject* char_class = CastTo(fn_7101193ee0(g_unk_71726a0220, &g_unk_71726ec438), fn_71011abbd4);
    ReflectedObject* ball_component = reinterpret_cast<ReflectedObject*>(
        fn_7100255334(reinterpret_cast<const UnkActorDef345*>(char_class), &g_unk_71726ec440));
    if (!ball_component)
        return false;
    if (!fn_710009d50c(ball_component->refl_GetDynamicClass(), fn_71005cd300()))
        return false;
    UnkInfesterBallAI_l5cbe00* ball = reinterpret_cast<UnkInfesterBallAI_l5cbe00*>(ball_component);

    UnkNavMeshSidePair start_ends = fn_71002afe60(fn_710027a33c(mesh, cell), &side);
    UnkSegment2D start(Vertex(mesh, start_ends.a), Vertex(mesh, start_ends.b));
    if (Blocks(start, direction))
        return false;
    // Upside down it drops on the target.
    if (Near(fn_710002614c(&self->owner->transform).m[5], -1.0f))
        return true;

    f32 distance = ball->vf_0xb0(self->owner) * ball->field_0x50c;
    while (distance > 0.0f) {
        UnkNavMeshSidePair ends = fn_71002afe60(fn_710027a33c(mesh, cell), &side);
        UnkSegment2D edge(Vertex(mesh, ends.a), Vertex(mesh, ends.b));
        const CVector2D& far_end = direction == 0 ? edge.start : edge.end;
        f32 length = base::math::Length(CVector2D{far_end.x - x, far_end.y - y});
        if (Blocks(edge, direction))
            return false;

        // The box over the rolled part.
        f32 travel = sign * length;
        CVector2D along = edge.end - edge.start;
        f32 along_length = base::math::Length(along);
        f32 half = travel * 0.5f;
        if (along_length != 0.0f) {
            f32 inv = 1.0f / along_length;
            along.x *= inv;
            along.y *= inv;
        }
        CVector2D offset{half * along.x, half * along.y};
        CVector2D center{x + offset.x, y + offset.y};
        UnkVec2Result normal = fn_7100125e78(&edge);
        f32 angle = SideAngle(normal);
        UnkRotatedShapeDesc_a48fe0 desc;
        desc.center = center;
        desc.axis_x = CVector2D{cosf(angle), sinf(angle)};
        desc.axis_y = CVector2D{-sinf(angle), cosf(angle)};
        desc.size = CVector2D{200.0f, length};
        desc.angle = angle;
        desc.field_0x24 = 0;
        UnkInfesterBox_l5cbe00 box(desc);
        if (fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(&box), &g_unk_7101a1a680, body, nullptr, 0))
            return true;

        if (length >= distance) {
            CVector2D rest = edge.end - edge.start;
            f32 rest_length = base::math::Length(rest);
            if (rest_length != 0.0f) {
                f32 inv = 1.0f / rest_length;
                rest.x *= inv;
                rest.y *= inv;
            }
            CVector2D step{distance * rest.x, distance * rest.y};
            step = CVector2D{sign * step.x, sign * step.y};
            x += step.x;
            y += step.y;
            break;
        }

        // On to the next side.
        bool stopped = false;
        u8 next_side;
        u16 next_cell;
        if (fn_710027c460(mesh, cell, side, direction == 1, &static_cast<const CVector2D&>(CVector2D{50.0f, 50.0f}), flags,
                          &next_cell, &next_side)) {
            cell = next_cell;
            side = next_side;
            UnkNavMeshSidePair next_ends = fn_71002afe60(fn_710027a33c(mesh, cell), &side);
            UnkSegment2D next(Vertex(mesh, next_ends.a), Vertex(mesh, next_ends.b));
            const CVector2D& near_end = direction == 1 ? next.start : next.end;
            x = near_end.x;
            y = near_end.y;
        } else {
            stopped = true;
        }
        distance -= length;
        if (stopped)
            break;
    }
    return false;
}
