// CAutclastChargeAttack unit: whether an autclast has room to charge from `from` along `dir`. It finds
// the navigation-mesh wall behind the start, then walks both ways along the wall, testing its body shape
// at each step, until a spot is found and tells whether the way forward is clear there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU54.h"
#include "game/UnkTU55.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// CTunableCharClassAutclastAIComponent's values read here.
struct UnkAutclastTunable_l3b514c {
    u8 pad_0x0[0x24];
    u32 field_0x24;  // attempts along the wall
    u8 pad_0x28[0x4];
    f32 field_0x2c;      // body depth, and the distance walked per attempt
    f32 reach_forward;   // 0x30
    f32 reach_sideways;  // 0x34
    f32 reach_down;      // 0x38
    f32 min_reach;       // 0x3c
    u8 pad_0x40[0x14];
    f32 field_0x54;  // how far round a corner the walk may go

    const f32& Reach(const CVector2D& direction) const {
        if (fabsf(direction.x) > 0.9f)
            return reach_sideways;
        if (direction.y < -0.9f)
            return reach_down;
        return reach_forward;
    }
};
static_assert(__builtin_offsetof(UnkAutclastTunable_l3b514c, field_0x54) == 0x54, "layout");

// The object at the actor's +0x240, holding its AI component at +0x10.
struct UnkAutclastAISlot_l3b514c {
    u8 pad_0x0[0x10];
    ReflectedObject* component;
};

// The body's size along the wall, copied word by word.
struct UnkWidths_l3b514c {
    f32 depth;
    f32 reach;
    UnkWidths_l3b514c(f32 depth_, f32 reach_) : depth(depth_), reach(reach_) {}
    UnkWidths_l3b514c(const UnkWidths_l3b514c& o) {
        reinterpret_cast<u32&>(depth) = reinterpret_cast<const u32&>(o.depth);
        reinterpret_cast<u32&>(reach) = reinterpret_cast<const u32&>(o.reach);
    }
};

struct UnkSweepPoint_l3b514c {
    f32 x;
    f32 y;
    UnkSweepPoint_l3b514c(f32 x_, f32 y_) : x(x_), y(y_) {}
};

struct UnkSweep_l3b514c {
    UnkSweepPoint_l3b514c start;
    UnkSweepPoint_l3b514c end;
    UnkSweepPoint_l3b514c delta;
    UnkSweep_l3b514c(const UnkSweepPoint_l3b514c& s, const UnkSweepPoint_l3b514c& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

// fn_7100ebfa7c's result: the cell and side crossed, and where.
struct UnkSweepResult_l3b514c {
    u16 cell;
    u8 side;
    UnkSweepPoint_l3b514c points[5];
    f32 distance;
    UnkSweepResult_l3b514c()
        : cell(0xffff), side(0xff),
          points{{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}}, distance(0.0f) {}
};

// A box around `pos`, turned by `turn`.
struct UnkBoxDesc_l3b514c : UnkRotatedShapeDesc_a48fe0 {
    UnkBoxDesc_l3b514c(const CVector2D& pos, f32 turn, f32 length, f32 depth) {
        center.x = pos.x;
        center.y = pos.y;
        axis_x = CVector2D{cosf(turn), sinf(turn)};
        axis_y = CVector2D{-sinf(turn), cosf(turn)};
        size = CVector2D{length, depth};
        angle = turn;
        field_0x24 = 0;
    }
};

// Where the two walks along the wall stand: the cell and the side of each.
struct UnkWalkPlaces_l3b514c {
    u16 cells[2];
    u8 sides[2];
};

struct UnkBox_l3b514c {
    u8 raw[0xd8];

    explicit UnkBox_l3b514c(const UnkRotatedShapeDesc_a48fe0& desc) { fn_7100d68324(Shape(), &desc); }
    ~UnkBox_l3b514c() { fn_7100d6845c(Shape()); }
    UnkRotatedShape_a48fe0* Shape() { return reinterpret_cast<UnkRotatedShape_a48fe0*>(this); }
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

static inline bool Sweep(const UnkSweep_l3b514c& sweep, UnkSweepResult_l3b514c* result, f32 distance) {
    return fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&sweep),
                         reinterpret_cast<Result*>(result), distance, 0, -1.0f);
}

static inline ReflectedObject* CastTo(ReflectedObject* object, const base::reflection::CClass* (*get_class)()) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), get_class()) ? object : nullptr;
}

static inline const CVector2D& Vertex(UnkNavMesh* mesh, u16 index) {
    return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
}

// The side after `side` of `cell`, forward or back, for a body of these widths; false when there is none.
static inline bool NextSide(UnkNavMesh* mesh, u16 cell, u8 side, bool forward, UnkWidths_l3b514c widths, u32 flags,
                            u16* next_cell, u8* next_side) {
    return fn_710027c460(mesh, cell, side, forward, reinterpret_cast<const CVector2D*>(&widths), flags, next_cell,
                         next_side);
}

bool fn_71003b514c(UnkAutclastBody_ovb0088* body, const CVector2D* from, const CVector2D* dir) {
    UnkActor* actor = reinterpret_cast<UnkActor*>(body);
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    void* target = fn_71010d7a6c(fn_7100d7c990(actor)->field_0x200);
    if (!target)
        return false;

    const auto& tunable =
        reinterpret_cast<const UnkAutclastTunable_l3b514c&>(g_tunable_char_class_autclast_ai_component);
    u32 attempts = tunable.field_0x24;
    CVector2D origin;
    origin.x = from->x;
    origin.y = from->y;
    UnkSweepResult_l3b514c hit;
    CVector2D far{dir->x * 100.0f, dir->y * 100.0f};
    UnkSweep_l3b514c ray({far.x + origin.x, far.y + origin.y}, {origin.x - far.x, origin.y - far.y});
    if (!Sweep(ray, &hit, 5.0f))
        return false;

    u8 side = hit.side;
    u16 cell = hit.cell;
    fn_710007b444(&origin, reinterpret_cast<const UnkVec3*>(&hit.points[0]));
    bool active[2] = {true, true};
    UnkWalkPlaces_l3b514c at = {{cell, cell}, {side, side}};
    f32 depth = tunable.field_0x2c;
    CVector2D points[2] = {{origin.x, origin.y}, {origin.x, origin.y}};
    f32 length = tunable.Reach(*dir);
    UnkWidths_l3b514c widths(depth, tunable.min_reach);

    f32 angle = 0.0f;
    if (dir->x < -0.5f)
        angle = 6.2831855f;
    else if (dir->y > 0.5f)
        angle = 1.5707964f;
    else if (dir->y < -0.5f)
        angle = 4.712389f;

    UnkBoxDesc_l3b514c start_desc(origin, angle, length, depth);
    UnkBox_l3b514c start_box(start_desc);
    base::math::Vector3 offset(length * dir->x * 0.5f, length * dir->y * 0.5f, 0.0f);
    UnkMatrix44_7100078c9c transform = BuildTranslationMatrixFromVec3(offset);

    for (u32 i = 0; i < 2; i++) {
        f32 sign = i == 0 ? -1.0f : 1.0f;
        for (u32 attempt = 0; attempt < attempts; attempt++) {
            if (!active[i])
                continue;
            f32 remaining = depth;
            while (remaining > 0.0f) {
                u16 current = at.cells[i];
                UnkNavMeshSidePair ends = fn_71002afe60(fn_710027a33c(mesh, current), &at.sides[i]);
                UnkSegment2D wall(Vertex(mesh, ends.a), Vertex(mesh, ends.b));
                const CVector2D& corner = i == 0 ? wall.start : wall.end;
                CVector2D& point = points[i];
                f32 to_corner = base::math::Length(CVector2D{corner.x - point.x, corner.y - point.y});

                if (to_corner >= remaining) {
                    CVector2D along{wall.end.x - wall.start.x, wall.end.y - wall.start.y};
                    f32 wall_length = base::math::Length(along);
                    if (wall_length != 0.0f) {
                        f32 inv = 1.0f / wall_length;
                        along.x *= inv;
                        along.y *= inv;
                    }
                    CVector2D step{remaining * along.x, remaining * along.y};
                    point.x += sign * step.x;
                    point.y += sign * step.y;

                    CVector2D probe = point;
                    if (attempt == 0) {
                        CVector2D lead = i == 1 ? CVector2D{along.x * 20.0f, along.y * 20.0f}
                                                : CVector2D{along.x * -20.0f, along.y * -20.0f};
                        probe = CVector2D{lead.x + point.x, lead.y + point.y};
                    }
                    UnkBoxDesc_l3b514c probe_desc(probe, angle, length, depth);
                    UnkBox_l3b514c probe_box(probe_desc);
                    if (!fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(&probe_box), &transform, target,
                                       nullptr, 0))
                        break;

                    // Clear unless a wall stops the charge short.
                    UnkSweep_l3b514c ahead({point.x, point.y},
                                           {point.x + length * dir->x, point.y + length * dir->y});
                    UnkSweepResult_l3b514c wall_hit;
                    if (Sweep(ahead, &wall_hit, 50.0f)) {
                        CVector2D reached;
                        fn_710007b430(&reached, reinterpret_cast<const CVector3D*>(&wall_hit.points[0]));
                        f32 distance = base::math::Length(CVector2D{reached.x - origin.x, reached.y - origin.y});
                        distance = distance > widths.reach ? distance : widths.reach;
                        if (distance < length)
                            return false;
                    }
                    return true;
                } else {
                    // Past the corner: follow the walls round it until one faces along `dir`.
                    ReflectedObject* ai =
                        CastTo(static_cast<UnkAutclastAISlot_l3b514c*>(actor->field_0x240)->component, fn_7100408b2c);
                    u32 flags = fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(ai));
                    bool blocked = true;
                    f32 turning = tunable.field_0x54;
                    u8 next_side;
                    u16 next_cell;
                    if (turning > 0.0f) {
                        do {
                            if (!NextSide(mesh, current, at.sides[i], i == 1, widths, flags, &next_cell, &next_side))
                                break;
                            current = next_cell;
                            at.sides[i] = next_side;
                            UnkNavMeshSidePair next_ends = fn_71002afe60(fn_710027a33c(mesh, current), &at.sides[i]);
                            UnkSegment2D next(Vertex(mesh, next_ends.a), Vertex(mesh, next_ends.b));
                            const CVector2D& near_end = i == 1 ? next.start : next.end;
                            point.x = near_end.x;
                            point.y = near_end.y;
                            UnkVec2Result normal = fn_7100125e78(&next);
                            if (normal.x * dir->x + normal.y * dir->y > 0.01f) {
                                blocked = false;
                                break;
                            }
                            turning -= fn_7100125fbc(&next);
                        } while (turning > 0.0f);
                        at.cells[i] = current;
                    }
                    remaining -= to_corner;
                    if (blocked) {
                        active[i] = false;
                        break;
                    }
                }
            }
        }
    }
    return false;
}
