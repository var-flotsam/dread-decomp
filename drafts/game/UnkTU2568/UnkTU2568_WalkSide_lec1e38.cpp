// Unit 2568 (the navigation-mesh manager): follows the mesh's border from a point on a cell's side, in the
// direction given, until there is room for the width asked for or the distance is used up; when neither way
// has room, the point it started from is returned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU356.h"
#include "game/UnkTU363.h"
#include "game/UnkTU373.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

// A 2D point that is returned and passed in memory.
struct UnkPoint_l54a3a8 {
    f32 x;
    f32 y;

    UnkPoint_l54a3a8() {}
    UnkPoint_l54a3a8(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l54a3a8(const UnkPoint_l54a3a8& o) : x(o.x), y(o.y) {}
    UnkPoint_l54a3a8& operator=(const UnkPoint_l54a3a8& o) {
        x = o.x;
        y = o.y;
        return *this;
    }

    UnkPoint_l54a3a8 operator+(const UnkPoint_l54a3a8& o) const { return UnkPoint_l54a3a8(x + o.x, y + o.y); }
    UnkPoint_l54a3a8 operator-(const UnkPoint_l54a3a8& o) const { return UnkPoint_l54a3a8(x - o.x, y - o.y); }
    UnkPoint_l54a3a8 operator-() const { return UnkPoint_l54a3a8(-x, -y); }
    UnkPoint_l54a3a8 operator*(f32 s) const { return UnkPoint_l54a3a8(x * s, y * s); }
    f32 Dot(const UnkPoint_l54a3a8& o) const { return x * o.x + y * o.y; }
};

char* fn_7100287924(UnkMsg_b152* self, u16 cell, u8 side, const UnkPoint_l54a3a8* point, f32 distance);

// A place on the mesh's edge: a cell, one of its sides, the point there and the distance walked to it.
struct UnkMeshPlace_l54a3a8 {
    u16 cell;
    u8 side;
    UnkPoint_l54a3a8 point;
    f32 distance;

    UnkMeshPlace_l54a3a8() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    UnkMeshPlace_l54a3a8(u16 cell_, u8 side_, const UnkPoint_l54a3a8& point_, f32 distance_) {
        fn_7100287924(reinterpret_cast<UnkMsg_b152*>(this), cell_, side_, &point_, distance_);
    }
    ~UnkMeshPlace_l54a3a8() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};
static_assert(sizeof(UnkMeshPlace_l54a3a8) == 0x10, "UnkMeshPlace_l54a3a8 layout");

// UnkNavMeshEdge with the members used here.
struct UnkEdge_lec1e38 {
    u8 pad_0x0[0x8];
    f32 length;            // 0x8
    UnkPoint_l54a3a8 dir;  // 0xc, from the side's start to its end
};
static_assert(__builtin_offsetof(UnkEdge_lec1e38, dir) == 0xc, "UnkEdge_lec1e38 layout");

// UnkNavMeshSideSegment, empty until it is filled.
struct UnkSegment_lec1e38 {
    UnkPoint_l54a3a8 start;
    UnkPoint_l54a3a8 end;
    f32 field_0x10;

    UnkSegment_lec1e38() : start(0.0f, 0.0f), end(0.0f, 0.0f), field_0x10(-1.0f) {}
};
static_assert(sizeof(UnkSegment_lec1e38) == sizeof(UnkNavMeshSideSegment), "UnkSegment_lec1e38 layout");

struct UnkCellSlot_lec1e38 {
    u8 pad_0x0[0x70];
};

struct UnkMesh_lec1e38 {
    u8 pad_0x0[0x290];
    UnkCellSlot_lec1e38* cells;  // 0x290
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

static inline UnkNavMeshCell* CellAt(UnkNavMesh* mesh, u16 index) {
    return reinterpret_cast<UnkNavMeshCell*>(&reinterpret_cast<UnkMesh_lec1e38*>(mesh)->cells[index]);
}

static inline const UnkEdge_lec1e38* EdgeOf(UnkNavMeshCell* cell, const u8& side) {
    return reinterpret_cast<const UnkEdge_lec1e38*>(fn_71002afbe4(cell, &side));
}

static inline void GetSegment(UnkNavMeshCell* cell, const u8& side, UnkSegment_lec1e38* out) {
    fn_71002afea8(cell, &side, reinterpret_cast<UnkNavMeshSideSegment*>(out));
}

// Whether two sides run in the same direction, or nearly so.
static inline bool IsStraight(const UnkEdge_lec1e38* a, const UnkEdge_lec1e38* b) {
    return a->dir.Dot(b->dir) > 0.99f;
}

// Moves `place` over the side found next, or to where `limit` ends on it; false when it goes no further.
inline bool TakeSide_lec1e38(UnkNavMesh* mesh, const UnkEdge_lec1e38* edge, bool forward, f32 limit, u16 cell,
                             const u8& side, UnkMeshPlace_l54a3a8* place) {
    UnkNavMeshCell* next = CellAt(mesh, cell);
    const UnkEdge_lec1e38* next_edge = EdgeOf(next, side);
    if (!IsStraight(next_edge, edge))
        return false;
    UnkSegment_lec1e38 segment;
    GetSegment(next, side, &segment);
    if (limit <= 0.0f || place->distance + next_edge->length < limit) {
        place->distance += next_edge->length;
        place->point = forward ? segment.end : segment.start;
        place->cell = cell;
        place->side = side;
        return true;
    }
    f32 rest = limit - place->distance;
    place->distance = limit;
    UnkPoint_l54a3a8 step = next_edge->dir * rest;
    place->point = forward ? segment.start + step : segment.end - step;
    place->cell = cell;
    place->side = side;
    return false;
}

// Goes on from `place`, which is at the end of its side, over the sides in line with `edge`.
inline void FollowSides_lec1e38(UnkNavMesh* mesh, const UnkEdge_lec1e38* edge, bool forward,
                                const UnkPoint_l54a3a8& widths, f32 limit, UnkMeshPlace_l54a3a8* place) {
    while (true) {
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        if (!fn_710027c460(mesh, place->cell, place->side, forward, reinterpret_cast<const CVector2D*>(&widths), 0,
                           &next_cell, &next_side))
            break;
        if (!TakeSide_lec1e38(mesh, edge, forward, limit, next_cell, next_side, place))
            break;
    }
}

// Puts `place` at `fraction` of a side, which is copied to `segment`; returns the side's edge.
inline const UnkEdge_lec1e38* PlaceOnSide_lec1e38(UnkNavMesh* mesh, u16 cell, const u8& side, f32 fraction,
                                                  UnkSegment_lec1e38* segment, UnkMeshPlace_l54a3a8* place) {
    UnkNavMeshCell* first = CellAt(mesh, cell);
    const UnkEdge_lec1e38* edge = EdgeOf(first, side);
    GetSegment(first, side, segment);
    place->cell = cell;
    place->side = side;
    place->point = segment->start + (segment->end - segment->start) * fraction;
    place->distance = 0.0f;
    return edge;
}

// Moves `place` from `fraction` of its side to the side's end; false when `limit` ends before it.
inline bool FinishSide_lec1e38(const UnkEdge_lec1e38* edge, const UnkSegment_lec1e38& segment, f32 fraction,
                               bool forward, f32 limit, UnkMeshPlace_l54a3a8* place) {
    f32 distance = (forward ? 1.0f - fraction : fraction) * edge->length;
    if (limit <= 0.0f || distance < limit) {
        place->distance = distance;
        place->point = forward ? segment.end : segment.start;
        return true;
    }
    place->distance = limit;
    place->point = place->point + (forward ? edge->dir * limit : -(edge->dir * limit));
    return false;
}

// The place reached from the point at `fraction` of a side, at most `limit` away when that is above 0.
static inline UnkMeshPlace_l54a3a8 Walk(UnkNavMesh* mesh, u16 cell, const u8& side, const UnkEdge_lec1e38* edge,
                                        f32 fraction, bool forward, const UnkPoint_l54a3a8& widths, f32 limit) {
    UnkMeshPlace_l54a3a8 place;
    if (side != 0xff) {
        UnkSegment_lec1e38 segment;
        const UnkEdge_lec1e38* first = PlaceOnSide_lec1e38(mesh, cell, side, fraction, &segment, &place);
        if (IsStraight(first, edge) && FinishSide_lec1e38(first, segment, fraction, forward, limit, &place))
            FollowSides_lec1e38(mesh, edge, forward, widths, limit, &place);
    }
    return place;
}

UnkMeshPlace_l54a3a8 fn_7100ec1e38(UnkNavMeshManager* self, u16 cell, u8 side, UnkPoint_l54a3a8 from,
                                   UnkPoint_l54a3a8 dir, f32 width, f32 distance) {
    UnkMeshPlace_l54a3a8 result(cell, side, from, 0.0f);
    if (cell != 0xffff) {
        UnkNavMesh* mesh = NavMeshManager()->navmesh;
        UnkNavMeshCell* start = fn_710027a328(mesh, cell);
        UnkSegment_lec1e38 segment;
        GetSegment(start, side, &segment);
        const UnkEdge_lec1e38* edge = EdgeOf(start, side);
        f32 fraction = (from - segment.start).Dot(edge->dir) / edge->length;
        bool forward = edge->dir.Dot(dir) > 0.0f;
        f32 room = width * 2.0f;

        UnkMeshPlace_l54a3a8 ahead = Walk(mesh, cell, side, edge, fraction, forward, UnkPoint_l54a3a8(room, room), 0.0f);
        if (!fn_71002b005c(fn_710027a328(mesh, ahead.cell)) && ahead.distance < distance) {
            UnkMeshPlace_l54a3a8 back = Walk(mesh, cell, side, edge, fraction, !forward, UnkPoint_l54a3a8(room, room),
                                             distance - ahead.distance);
            result = back;
            return result;
        }
        UnkMeshPlace_l54a3a8 behind =
            Walk(mesh, cell, side, edge, fraction, !forward, UnkPoint_l54a3a8(room, room), 0.0f);
        if (!fn_71002b005c(fn_710027a328(mesh, behind.cell)) && behind.distance < distance) {
            UnkMeshPlace_l54a3a8 back = Walk(mesh, cell, side, edge, fraction, forward, UnkPoint_l54a3a8(room, room),
                                             distance - behind.distance);
            result = back;
            return result;
        }
    }
    return result;
}
