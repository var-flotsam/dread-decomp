// CAutclastChargeAttack unit: moves the charge points one step further along the navigation mesh's walls, one
// point each way, and starts a charge from each that still has room; the attack ends once neither has.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkVec2f_A5.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::reflection::ReflectedObject;

struct UnkEnemyMovement_A5;
UnkVec2f_A5 fn_71010c9a1c(UnkEnemyMovement_A5* self);
void fn_71003b5fb0(UnkAutclastChargeAttack_l3b6338* self, u32 state);
struct UnkAutclastChargeAttack_l3b6da4;
void fn_71003b6da4(UnkAutclastChargeAttack_l3b6da4* self, s32 side, const CVector2D* direction);

// A 2D vector copied component by component.
struct UnkVec2_l3b69b0 {
    f32 x;
    f32 y;

    UnkVec2_l3b69b0(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2_l3b69b0(const CVector2D& v) : x(v.x), y(v.y) {}
    UnkVec2_l3b69b0(const UnkVec2_l3b69b0& v) : x(v.x), y(v.y) {}
    UnkVec2_l3b69b0& operator=(const UnkVec2_l3b69b0& v) {
        x = v.x;
        y = v.y;
        return *this;
    }
    UnkVec2_l3b69b0& operator+=(const UnkVec2_l3b69b0& v) {
        x += v.x;
        y += v.y;
        return *this;
    }
    UnkVec2_l3b69b0& operator*=(f32 s) {
        x *= s;
        y *= s;
        return *this;
    }
    UnkVec2_l3b69b0 operator*(f32 s) const { return UnkVec2_l3b69b0(x * s, y * s); }
    f32 Length() const { return sqrtf(x * x + y * y); }
    void Normalize() {
        f32 length = Length();
        if (length != 0.0f)
            *this *= 1.0f / length;
    }
    const CVector2D* AsVector() const { return reinterpret_cast<const CVector2D*>(this); }
};

// CTunableCharClassAutclastAIComponent's values read here.
struct UnkAutclastTunable_l3b69b0 : UnkTunable {
    u8 pad_0x8[0x1c];
    u32 field_0x24;  // charges on each side
    u8 pad_0x28[0x4];
    f32 field_0x2c;  // the distance between charges
    u8 pad_0x30[0xc];
    f32 field_0x3c;  // the smallest width of the way round a corner
    u8 pad_0x40[0x14];
    f32 field_0x54;  // how far round a corner a point may go
};
static_assert(__builtin_offsetof(UnkAutclastTunable_l3b69b0, field_0x54) == 0x54, "layout");

// The object at the actor's +0x240, holding its AI component at +0x10.
struct UnkComponents_l3b69b0 {
    u8 pad_0x0[0x10];
    ReflectedObject* ai;
};

static inline f32 Dot(const UnkVec2Result& a, const UnkVec2f_A5& b) {
    return a.x * b.x + a.y * b.y;
}

// The attack as read here.
struct UnkChargeAttack_l3b69b0 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x48];
    UnkNavMesh* mesh;  // 0x58
    u32 charges;       // 0x60
    u8 pad_0x64[0x8];
    bool active[2];  // 0x6c
    u8 pad_0x6e[0x2];
    UnkVec2_l3b69b0 points[2];  // 0x70
    u16 cells[2];               // 0x80
    u8 sides[2];                // 0x84

    const CVector2D& Vertex(u16 index) {
        return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
    }

    u32 NavFlags() {
        ReflectedObject* ai = static_cast<UnkComponents_l3b69b0*>(owner->field_0x240)->ai;
        ReflectedObject* ai_component =
            ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100408b2c()) ? ai : nullptr;
        return fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(ai_component));
    }
};
static_assert(__builtin_offsetof(UnkChargeAttack_l3b69b0, sides) == 0x84, "layout");

static inline UnkVec2_l3b69b0 Direction(const UnkSegment2D& wall) {
    UnkVec2_l3b69b0 direction(wall.end.x - wall.start.x, wall.end.y - wall.start.y);
    direction.Normalize();
    return direction;
}

// Moves the point of one side a charge's distance along the walls and starts a charge there; the side is done
// when the way round a corner is closed or too long.
static inline void AdvanceSide(UnkChargeAttack_l3b69b0* self, u32 i, f32 distance, f32 width) {
    f32 sign = i == 0 ? -1.0f : 1.0f;
    UnkVec2f_A5 facing = fn_71010c9a1c(static_cast<UnkEnemyMovement_A5*>(self->owner->field_0x218));
    f32 remaining = distance;
    while (remaining > 0.0f) {
        UnkNavMeshSidePair ends = fn_71002afe60(&fn_710027a328(self->mesh, self->cells[i]), &self->sides[i]);
        UnkSegment2D wall(self->Vertex(ends.a), self->Vertex(ends.b));
        const CVector2D& corner = i == 0 ? wall.start : wall.end;
        f32 dx = corner.x - self->points[i].x;
        f32 dy = corner.y - self->points[i].y;
        f32 to_corner = sqrtf(dx * dx + dy * dy);
        if (to_corner >= remaining) {
            self->points[i] += Direction(wall) * remaining * sign;
            fn_71003b6da4(reinterpret_cast<UnkAutclastChargeAttack_l3b6da4*>(self), i,
                          reinterpret_cast<const CVector2D*>(&facing));
            return;
        }

        // Past the corner: follow the walls round it until one faces the way the autclast faces.
        u32 flags = self->NavFlags();
        remaining -= to_corner;
        u8 next_side;
        u16 next_cell;
        f32 budget = static_cast<UnkAutclastTunable_l3b69b0&>(g_tunable_char_class_autclast_ai_component).field_0x54;
        while (true) {
            if (!(budget > 0.0f)) {
                self->active[i] = false;
                return;
            }
            if (!fn_710027c460(self->mesh, self->cells[i], self->sides[i], i == 1,
                                                   &static_cast<const CVector2D&>(CVector2D{distance, width}), flags,
                                                   &next_cell, &next_side)) {
                self->active[i] = false;
                return;
            }
            self->sides[i] = next_side;
            self->cells[i] = next_cell;
            UnkNavMeshSidePair next_ends = fn_71002afe60(&fn_710027a328(self->mesh, self->cells[i]), &self->sides[i]);
            UnkSegment2D next_wall(self->Vertex(next_ends.a), self->Vertex(next_ends.b));
            self->points[i] = i == 1 ? next_wall.start : next_wall.end;
            if (Dot(fn_7100125e78(&next_wall), facing) > 0.01f)
                break;
            budget -= fn_7100125fbc(&next_wall);
        }
    }
}

void fn_71003b69b0(UnkAutclastChargeAttack_l3b6338* attack) {
    UnkChargeAttack_l3b69b0* self = reinterpret_cast<UnkChargeAttack_l3b69b0*>(attack);
    const UnkAutclastTunable_l3b69b0& tunable =
        static_cast<UnkAutclastTunable_l3b69b0&>(g_tunable_char_class_autclast_ai_component);
    u32 max_charges = tunable.field_0x24;
    if (++self->charges > max_charges) {
        fn_71003b5fb0(attack, 2);
        return;
    }

    f32 distance = tunable.field_0x2c;
    f32 width = tunable.field_0x3c;
    for (u32 i = 0; i < 2; i++) {
        if (self->active[i])
            AdvanceSide(self, i, distance, width);
    }

    if (!self->active[0] && !self->active[1])
        fn_71003b5fb0(attack, 2);
}
