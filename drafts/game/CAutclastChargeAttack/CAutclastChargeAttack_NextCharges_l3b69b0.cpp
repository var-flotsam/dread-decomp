// CAutclastChargeAttack unit: moves the charge points one step further along the navigation mesh's walls, one
// point each way, and starts a charge from each that still has room; the attack ends once neither has.
// Inferred names, layouts and comments are unchecked unless marked.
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
    UnkVec2_l3b69b0 operator-(const UnkVec2_l3b69b0& v) const { return UnkVec2_l3b69b0(x - v.x, y - v.y); }
    UnkVec2_l3b69b0 operator*(f32 s) const { return UnkVec2_l3b69b0(x * s, y * s); }
    f32 Length() const { return sqrtf(x * x + y * y); }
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

static inline f32 Dot(const UnkVec2Result& a, const UnkVec2f_A5& b) {
    return a.x * b.x + a.y * b.y;
}

static inline UnkVec2_l3b69b0 Direction(const UnkSegment2D& wall) {
    f32 x = wall.end.x - wall.start.x;
    f32 y = wall.end.y - wall.start.y;
    f32 length = sqrtf(x * x + y * y);
    if (length != 0.0f) {
        f32 scale = 1.0f / length;
        x *= scale;
        y *= scale;
    }
    return UnkVec2_l3b69b0(x, y);
}

void fn_71003b69b0(UnkAutclastChargeAttack_l3b6338* attack) {
    UnkChargeAttack_l3b69b0* self = reinterpret_cast<UnkChargeAttack_l3b69b0*>(attack);
    const UnkAutclastTunable_l3b69b0& tunable = static_cast<UnkAutclastTunable_l3b69b0&>(g_tunable_char_class_autclast_ai_component);
    u32 max_charges = tunable.field_0x24;
    if (++self->charges > max_charges) {
        fn_71003b5fb0(attack, 2);
        return;
    }

    const UnkVec2_l3b69b0 widths(tunable.field_0x2c, tunable.field_0x3c);
    for (u32 i = 0; i < 2; i++) {
        if (!self->active[i])
            continue;
        f32 sign = i == 0 ? -1.0f : 1.0f;
        UnkVec2f_A5 facing = fn_71010c9a1c(static_cast<UnkEnemyMovement_A5*>(self->owner->field_0x218));
        f32 remaining = widths.x;  // the distance between charges
        while (remaining > 0.0f) {
            UnkNavMeshSidePair ends = fn_71002afe60(fn_710027a328(self->mesh, self->cells[i]), &self->sides[i]);
            UnkSegment2D wall(self->Vertex(ends.a), self->Vertex(ends.b));
            const CVector2D& corner = i == 0 ? wall.start : wall.end;
            UnkVec2_l3b69b0& point = self->points[i];
            f32 to_corner = sqrtf((corner.x - point.x) * (corner.x - point.x) +
                                  (corner.y - point.y) * (corner.y - point.y));
            if (to_corner >= remaining) {
                point +=Direction(wall) * remaining * sign;
                fn_71003b6da4(reinterpret_cast<UnkAutclastChargeAttack_l3b6da4*>(self), i,
                              reinterpret_cast<const CVector2D*>(&facing));
                break;
            }

            // Past the corner: follow the walls round it until one faces the way the autclast faces.
            u32 flags = self->NavFlags();
            remaining -= to_corner;
            u8 next_side;
            u16 next_cell;
            bool turned = false;
            for (f32 budget = tunable.field_0x54; budget > 0.0f;) {
                if (!fn_710027c460(self->mesh, self->cells[i], self->sides[i], i == 1,
                                   UnkVec2_l3b69b0(widths).AsVector(), flags, &next_cell, &next_side))
                    break;
                self->sides[i] = next_side;
                self->cells[i] = next_cell;
                UnkNavMeshSidePair next_ends =
                    fn_71002afe60(fn_710027a328(self->mesh, self->cells[i]), &self->sides[i]);
                UnkSegment2D next_wall(self->Vertex(next_ends.a), self->Vertex(next_ends.b));
                point = i == 1 ? next_wall.start : next_wall.end;
                if (Dot(fn_7100125e78(&next_wall), facing) > 0.01f) {
                    turned = true;
                    break;
                }
                budget -= fn_7100125fbc(&next_wall);
            }
            if (!turned) {
                self->active[i] = false;
                break;
            }
        }
    }

    if (!self->active[0] && !self->active[1])
        fn_71003b5fb0(attack, 2);
}
