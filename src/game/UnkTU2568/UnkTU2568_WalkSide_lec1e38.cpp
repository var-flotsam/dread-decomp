// Unit 2568 (the navigation-mesh manager): from a point on a cell's side, walks along the sides in line with it,
// in the direction given and then the other way, and answers the place reached.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkMeshPlace_l54a3a8.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU356.h"
#include "game/UnkTU363.h"
#include "game/UnkTU373.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

// A side's record (UnkNavMeshEdge), with its length. Its direction, a unit vector, is field_0xc and field_0x10.
struct UnkWalkEdge_lec1e38 {
    u8 pad_0x0[0x8];
    f32 length;  // 0x8
};

struct UnkWalkCell_lec1e38 {
    UnkNavMeshCell cell;
    u8 pad_0x68[8];
};

struct UnkWalkMesh_lec1e38 {
    u8 pad_0x0[0x290];
    UnkWalkCell_lec1e38* cells;  // 0x290
};

// The manager, created on first use with its constructor (fn_7100ebf278) inlined.
static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        manager->navmesh = nullptr;
        fn_71002810b0(&manager->state);
        fn_71002b4934(&manager->reach);
        manager->field_0x62e38 = nullptr;
        manager->field_0x62e40 = nullptr;
        manager->field_0x62e30 = nullptr;
        manager->field_0x62e48 = 10;
        manager->field_0x62e4c = 0x57;
        manager->allocator = GetDefaultAllocator();
        fn_7100ebf2fc(&manager->pool, 100, 0, 0x57, nullptr);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline UnkNavMeshCell* CellAt(UnkNavMesh* mesh, u16 cell) {
    return &reinterpret_cast<UnkWalkMesh_lec1e38*>(mesh)->cells[cell].cell;
}

inline CVector2D DirectionOf_lec1e38(const UnkNavMeshEdge* edge) {
    return {edge->field_0xc, edge->field_0x10};
}

static inline f32 LengthOf(const UnkNavMeshEdge* edge) {
    return reinterpret_cast<const UnkWalkEdge_lec1e38*>(edge)->length;
}

// Whether a direction is that of the side `first`, or nearly so.
inline bool IsStraight_lec1e38(CVector2D direction, const UnkNavMeshEdge* first) {
    return direction.x * first->field_0xc + direction.y * first->field_0x10 > 0.99f;
}

// Walks the sides from a point `along` the side given for as long as `step` takes a side's direction, the sides
// go on and the walk is not `limit` long (0 for no limit).
template <class Step>
static inline UnkMeshPlace_l54a3a8 WalkSides(UnkNavMesh* const& mesh, const u16& first_cell, const u8& first_side,
                                             f32 along, f32 limit, bool forward, const CVector2D& widths,
                                             const u32& flags, Step step) {
    UnkMeshPlace_l54a3a8 end;
    if (first_cell == 0xffff || first_side == 0xff)
        return end;
    UnkNavMeshCell* cell = CellAt(mesh, first_cell);
    UnkNavMeshEdge* edge = fn_71002afbe4(cell, &first_side);
    UnkNavMeshSideSegment segment = {};
    segment.field_0x10 = -1.0f;
    fn_71002afea8(cell, &first_side, &segment);
    const CVector2D way = segment.end - segment.start;
    const CVector2D offset = {along * way.x, along * way.y};
    end.distance = 0.0f;
    end.Point() = segment.start + offset;
    end.side = first_side;
    end.cell = first_cell;
    if (!step(DirectionOf_lec1e38(edge)))
        return end;

    f32 rest = (forward ? 1.0f - along : along) * LengthOf(edge);
    if (!(limit <= 0.0f || rest < limit)) {
        end.distance = limit;
        const CVector2D delta = {limit * edge->field_0xc, limit * edge->field_0x10};
        end.Point() = forward ? end.Point() + delta : end.Point() - delta;
        return end;
    }
    const CVector2D& far = forward ? segment.end : segment.start;
    end.Point().x = far.x;
    end.Point().y = far.y;
    end.distance = rest;
    for (;;) {
        UnkNavMeshSideSegment next;
        const CVector2D& corner = forward ? next.end : next.start;
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        if (!fn_710027c460(mesh, end.cell, end.side, forward, &widths, flags, &next_cell, &next_side))
            return end;
        cell = CellAt(mesh, next_cell);
        edge = fn_71002afbe4(cell, &next_side);
        if (!step(DirectionOf_lec1e38(edge)))
            return end;
        next = UnkNavMeshSideSegment{};
        next.field_0x10 = -1.0f;
        fn_71002afea8(cell, &next_side, &next);
        if (!(limit <= 0.0f || end.distance + LengthOf(edge) < limit)) {
            f32 left = limit - end.distance;
            end.distance = limit;
            const CVector2D delta = {left * edge->field_0xc, left * edge->field_0x10};
            end.Point() = forward ? next.start + delta : next.end - delta;
            end.cell = next_cell;
            end.side = next_side;
            break;
        }
        end.distance += LengthOf(edge);
        end.Point().x = corner.x;
        end.Point().y = corner.y;
        end.cell = next_cell;
        end.side = next_side;
    }
    return end;
}

UnkMeshPlace_l54a3a8 fn_7100ec1e38(UnkNavMeshManager* self, u16 cell, u8 side, UnkPoint_l54a3a8 from,
                                   UnkPoint_l54a3a8 dir, f32 width, f32 distance) {
    UnkMeshPlace_l54a3a8 result(cell, side, from, 0.0f);
    if (cell != 0xffff) {
        UnkNavMesh* mesh = NavMeshManager()->navmesh;
        UnkNavMeshCell* start = &fn_710027a328(mesh, cell);
        UnkNavMeshSideSegment segment = {};
        segment.field_0x10 = -1.0f;
        fn_71002afea8(start, &side, &segment);
        const UnkNavMeshEdge* edge = fn_71002afbe4(start, &side);
        const CVector2D offset = reinterpret_cast<const CVector2D&>(from) - segment.start;
        const f32 along = (offset.x * edge->field_0xc + offset.y * edge->field_0x10) / LengthOf(edge);
        const bool forward = edge->field_0xc * dir.x + edge->field_0x10 * dir.y > 0.0f;
        const f32 room = width * 2.0f;

        UnkMeshPlace_l54a3a8 ahead =
            WalkSides(mesh, cell, side, along, 0.0f, forward, CVector2D{room, room}, 0,
                      [edge](CVector2D next) { return IsStraight_lec1e38(next, edge); });
        if (!fn_71002b005c(&fn_710027a328(mesh, ahead.cell)) && ahead.distance < distance) {
            result = WalkSides(mesh, cell, side, along, distance - ahead.distance, !forward, CVector2D{room, room}, 0,
                               [edge](CVector2D next) { return IsStraight_lec1e38(next, edge); });
            return result;
        }

        UnkMeshPlace_l54a3a8 behind =
            WalkSides(mesh, cell, side, along, 0.0f, !forward, CVector2D{room, room}, 0,
                      [edge](CVector2D next) { return IsStraight_lec1e38(next, edge); });
        if (!fn_71002b005c(&fn_710027a328(mesh, behind.cell)) && behind.distance < distance) {
            result = WalkSides(mesh, cell, side, along, distance - behind.distance, forward, CVector2D{room, room}, 0,
                               [edge](CVector2D next) { return IsStraight_lec1e38(next, edge); });
            return result;
        }
    }
    return result;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
