// CAutclastChargeAttack unit: whether the wall the autclast stands on runs straight far enough both ways. The
// wall is followed back, then forward, round its corners; it fails where a wall turns away from the way the
// autclast faces.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkVec2f_A5.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::reflection::ReflectedObject;

struct UnkEnemyMovement_A5;
UnkVec2f_A5 fn_71010c9a1c(UnkEnemyMovement_A5* self);

// A 2D point copied component by component.
struct UnkPoint_l3b4c7c {
    f32 x;
    f32 y;

    UnkPoint_l3b4c7c(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l3b4c7c(const CVector2D& v) : x(v.x), y(v.y) {}
    UnkPoint_l3b4c7c(const UnkPoint_l3b4c7c& v) : x(v.x), y(v.y) {}
    UnkPoint_l3b4c7c& operator=(const UnkPoint_l3b4c7c& v) {
        x = v.x;
        y = v.y;
        return *this;
    }
};

// CTunableCharClassAutclastAIComponent's value read here.
struct UnkAutclastTunable_l3b4c7c : UnkTunable {
    u8 pad_0x8[0x50];
    f32 field_0x58;  // how far the wall must run straight each way
};
static_assert(__builtin_offsetof(UnkAutclastTunable_l3b4c7c, field_0x58) == 0x58, "layout");

// The movement's state while it follows a wall.
struct UnkWallState_l3b4c7c {
    u8 pad_0x0[0x8c];
    UnkPoint_l3b4c7c position;  // 0x8c
};

struct UnkMovement_l3b4c7c {
    void** vtable;
    u8 pad_0x8[0x8e0];
    UnkWallState_l3b4c7c wall_state;  // 0x8e8

    UnkWallState_l3b4c7c* WallState() { return fn_71010cc3a4(this) == 1 ? &wall_state : nullptr; }
    const u16& Cell() { return *reinterpret_cast<const u16* (*)(UnkMovement_l3b4c7c*)>(vtable[0x2d0 / 8])(this); }
    UnkNavMeshHit Place() {
        return reinterpret_cast<UnkNavMeshHit (*)(UnkMovement_l3b4c7c*)>(vtable[0x2d8 / 8])(this);
    }
};

// The object at the actor's +0x240, holding its AI component at +0x10.
struct UnkComponents_l3b4c7c {
    u8 pad_0x0[0x10];
    ReflectedObject* ai;
};

// The attack as read here.
struct UnkChargeAttack_l3b4c7c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x48];
    UnkNavMesh* mesh;  // 0x58

    const CVector2D& Vertex(u16 index) {
        return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
    }

    u32 NavFlags() {
        ReflectedObject* ai = static_cast<UnkComponents_l3b4c7c*>(owner->field_0x240)->ai;
        ReflectedObject* ai_component =
            ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100408b2c()) ? ai : nullptr;
        return fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(ai_component));
    }
};

static inline f32 Dot(const UnkVec2Result& a, const UnkVec2f_A5& b) {
    return a.x * b.x + a.y * b.y;
}

inline f32 Distance(const CVector2D& a, const UnkPoint_l3b4c7c& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

static inline f32 Reach() {
    return static_cast<UnkAutclastTunable_l3b4c7c&>(g_tunable_char_class_autclast_ai_component).field_0x58;
}

bool fn_71003b4c7c(CAttack* self_) {
    UnkChargeAttack_l3b4c7c* self = reinterpret_cast<UnkChargeAttack_l3b4c7c*>(self_);
    UnkMovement_l3b4c7c* movement = static_cast<UnkMovement_l3b4c7c*>(self->owner->field_0x218);
    UnkPoint_l3b4c7c start = movement->WallState()->position;
    UnkVec2f_A5 facing = fn_71010c9a1c(reinterpret_cast<UnkEnemyMovement_A5*>(movement));
    u16 start_cell = movement->Cell();
    u8 start_side = movement->Place().side;

    // Back along the wall.
    UnkPoint_l3b4c7c position = start;
    u16 cell = start_cell;
    u8 side = start_side;
    for (f32 remaining = Reach(); remaining > 0.0f;) {
        bool straight = false;
        {
            UnkNavMeshSidePair ends = fn_71002afe60(&fn_710027a328(self->mesh, cell), &side);
            UnkSegment2D wall(self->Vertex(ends.a), self->Vertex(ends.b));
            f32 to_corner = Distance(wall.start, position);
            if (to_corner >= remaining)
                break;
            u8 next_side;
            u16 next_cell;
            f32 along;  // how much the wall past the corner faces the way the autclast does
            u32 flags = self->NavFlags();
            do {
                if (fn_710027c460(self->mesh, cell, side, false,
                                  &static_cast<const CVector2D&>(CVector2D{100.0f, 100.0f}), flags, &next_cell,
                                  &next_side)) {
                    side = next_side;
                    cell = next_cell;
                    {
                        UnkNavMeshSidePair next_ends = fn_71002afe60(&fn_710027a328(self->mesh, cell), &side);
                        UnkSegment2D next(self->Vertex(next_ends.a), self->Vertex(next_ends.b));
                        position = next.end;
                        along = Dot(fn_7100125e78(&next), facing);
                    }
                    if (!(along > 0.99f))
                        break;
                }
                straight = true;
            } while (false);
            remaining -= to_corner;
        }
        if (!straight)
            return false;
    }

    // Then forward.
    position = start;
    cell = start_cell;
    side = start_side;
    for (f32 remaining = Reach(); remaining > 0.0f;) {
        bool straight = false;
        {
            UnkNavMeshSidePair ends = fn_71002afe60(&fn_710027a328(self->mesh, cell), &side);
            UnkSegment2D wall(self->Vertex(ends.a), self->Vertex(ends.b));
            f32 to_corner = Distance(wall.end, position);
            if (to_corner >= remaining)
                break;
            u8 next_side;
            u16 next_cell;
            f32 along;  // how much the wall past the corner faces the way the autclast does
            u32 flags = self->NavFlags();
            do {
                if (fn_710027c460(self->mesh, cell, side, true,
                                  &static_cast<const CVector2D&>(CVector2D{100.0f, 100.0f}), flags, &next_cell,
                                  &next_side)) {
                    side = next_side;
                    cell = next_cell;
                    {
                        UnkNavMeshSidePair next_ends = fn_71002afe60(&fn_710027a328(self->mesh, cell), &side);
                        UnkSegment2D next(self->Vertex(next_ends.a), self->Vertex(next_ends.b));
                        position = next.start;
                        along = Dot(fn_7100125e78(&next), facing);
                    }
                    if (!(along > 0.99f))
                        break;
                }
                straight = true;
            } while (false);
            remaining -= to_corner;
        }
        if (!straight)
            return false;
    }
    return true;
}
