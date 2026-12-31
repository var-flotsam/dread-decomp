// UnkTU2568 (unit 2568, the navigation mesh's queries): walks along the mesh's sides from one of them, corner by
// corner, for a length or until something stops it, and answers what did; the point, cell and side reached go
// where the search asks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include <new>

#include "base/FixedVector.h"
#include "base/UnkCountedArray.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/GetOrGrowOwnedListAt.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU367.h"
#include "game/navmesh/CNavMesh.h"
#include "game/navmesh/UnkNavMeshItem.h"
#include "types.h"

using base::math::CVector2D;

bool fn_71002b106c(UnkNavMesh* mesh, u16 cell_id, u8 side, u32 cell_flags, u32 neighbour_flags, u32* reason);

// What ended a walk.
enum UnkWalkEnd_lebff90 : u32 {
    kWalkLength = 0,
    kWalkSlope = 1,
    kWalkVertex = 2,
    kWalkOtherSides = 3,
    kWalkVertexAtStart = 4,
    kWalkCloses = 5,
    kWalkGroup = 6,
    kWalkGroupAtStart = 7,
    kWalkCrossing = 8,
    kWalkReason1 = 9,
    kWalkReason2 = 10,
    kWalkReason3 = 11,
    kWalkReason4 = 12,
    kWalkNoSide = 13,
    kWalkCallback = 14,
    kWalkNone = 15,
};

// A point that is copied word by word, as base::math::Vector3 is.
struct UnkPoint_lebff90 : CVector2D {
    UnkPoint_lebff90() {}
    UnkPoint_lebff90(const CVector2D& v) { Set(v); }
    UnkPoint_lebff90(const UnkPoint_lebff90& v) { Set(v); }
    UnkPoint_lebff90& operator=(const UnkPoint_lebff90& v) {
        Set(v);
        return *this;
    }
    void Set(const CVector2D& v) {
        reinterpret_cast<a_u32&>(x) = reinterpret_cast<const a_u32&>(v.x);
        reinterpret_cast<a_u32&>(y) = reinterpret_cast<const a_u32&>(v.y);
    }
};

// A side's segment, empty until it is filled.
struct UnkSide_lebff90 {
    UnkPoint_lebff90 start;
    UnkPoint_lebff90 end;
    f32 field_0x10;

    UnkSide_lebff90() : field_0x10(-1.0f) {
        start.x = 0.0f;
        start.y = 0.0f;
        end.x = 0.0f;
        end.y = 0.0f;
    }
    UnkNavMeshSideSegment* Out() { return reinterpret_cast<UnkNavMeshSideSegment*>(this); }
    const UnkSegment2D* Segment() const { return reinterpret_cast<const UnkSegment2D*>(this); }
};
static_assert(sizeof(UnkSide_lebff90) == sizeof(UnkSegment2D), "UnkSide_lebff90 layout");

struct UnkVertexList_lebff90 {
    u16* data;
    u32 count;

    const u16* End() const { return &data[count]; }
    const u16* Find(u16 vertex) const {
        for (u64 i = 0; i < count; ++i)
            if (data[i] == vertex)
                return &data[i];
        return End();
    }
};

// Asked at each side; it may stop the walk, and says whether the walk's end is then to be settled.
struct UnkSideTest_lebff90 {
    void* ctx;
    bool (*fn)(void* ctx, const UnkSide_lebff90& previous, const UnkSide_lebff90& side, bool forward, u16 cell,
               u8 index, UnkPoint_lebff90 widths, u32 layer, bool* settle);

    bool operator()(const UnkSide_lebff90& previous, const UnkSide_lebff90& side, bool forward, u16 cell, u8 index,
                    UnkPoint_lebff90 widths, u32 layer, bool* settle) const {
        return fn(ctx, previous, side, forward, cell, index, widths, layer, settle);
    }
};

// Whether a cell and a side index name a side.
struct UnkIsSide_lebff90 {
    bool operator()(u16 cell, u8 side) const { return cell != 0xffff && side != 0xff; }
};

// Settles where a stopped walk ends: steps back by the search's margin.
struct UnkSettle_lebff90 {
    const UnkPathSearch_l0fb43c* walk;
    UnkNavMesh* mesh;
    u16* last_cell;
    u8* last_side;
    u16* cell;
    u8* side;
    const UnkIsSide_lebff90* is_side;
};
void fn_7100ec0884(UnkSettle_lebff90* self);

// The entries of a mesh item (game/navmesh/UnkNavMeshItem.h).
struct UnkItemView_lebff90 {
    u8 pad_0x0[0x124];
    base::UnkCountedArray<UnkNavMeshItemEntry, 8> entries;  // 0x124
};

// The members of a cell this function reads beyond game/UnkNavMeshCell.h's.
struct UnkCellView_lebff90 {
    u8 pad_0x0[0x68];
    UnkItemView_lebff90* item;  // 0x68
};

static inline UnkItemView_lebff90* ItemOf(UnkNavMeshCell* cell) {
    return reinterpret_cast<UnkCellView_lebff90*>(cell)->item;
}

static inline bool Add(UnkCellList_l0fb43c* cells, const u16& cell) {
    if (cells->count >= 0x800)
        return false;
    new (&cells->items()[cells->count]) u16(cell);
    ++cells->count;
    return true;
}

// Whether the entry is a door that is open to the walk.
static inline bool IsDoor(const UnkNavMeshItemEntry& entry) {
    if (!entry.handle || !entry.handle->target)
        return false;
    UnkDoorLock* door = fn_71002af860(entry.handle->target);
    return door && fn_71008d5e08(door);
}

// The point the walk starts at.
static inline const UnkPoint_lebff90& StartOf(const UnkPathSearch_l0fb43c* search) {
    return static_cast<const UnkPoint_lebff90&>(*search->from);
}

// Where the search asks for the point the walk ended at.
static inline UnkPoint_lebff90& PointOf(const UnkPathSearch_l0fb43c* search) {
    return static_cast<UnkPoint_lebff90&>(*search->point);
}

// Whether some of the length is left; a negative limit is none.
static inline bool GoesOn(f32 left, f32 limit) {
    return left > 0.0f || limit < 0.0f;
}

u32 fn_7100ebff90(UnkNavMeshManager* self, const UnkPathSearch_l0fb43c& search) {
    const UnkPathSearch_l0fb43c* walk = &search;
    UnkNavMesh* mesh = self->navmesh;
    if (mesh) {
        f32 left = walk->limit;
        if (walk->margin > 0.0f)
            left -= walk->margin;
        u16 cell = walk->cell;
        u8 side = walk->side;
        u16 last_cell = cell;
        u8 last_side = side;
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        const UnkIsSide_lebff90 is_side{};
        UnkPoint_lebff90 from = StartOf(walk);
        bool first = true;

        while (GoesOn(left, walk->limit)) {
            UnkSettle_lebff90 settle{walk, mesh, &last_cell, &last_side, &cell, &side, &is_side};
            if (!is_side(cell, side)) {
                fn_7100ec0884(&settle);
                return kWalkNoSide;
            }
            UnkNavMeshCell* here = &fn_710027a328(mesh, cell);
            UnkNavMeshEdge* edge = fn_71002afbe4(here, &side);
            UnkNavMeshCell* last = &fn_710027a328(mesh, last_cell);
            if (walk->passed) {
                if (!Add(walk->passed, cell))
                    return kWalkNone;
                if (edge->field_0x2 != 0xffff) {
                    if (!Add(walk->passed, edge->field_0x2))
                        return kWalkNone;
                }
            }

            UnkSide_lebff90 segment;
            fn_71002afea8(here, &side, segment.Out());
            UnkSide_lebff90 last_segment;
            fn_71002afea8(last, &last_side, last_segment.Out());

            bool walkable;
            if (walk->along_up) {
                UnkVec2Result up(walk->up->x, walk->up->y);
                Normalize(reinterpret_cast<CVector2D&>(up));
                fn_7100125e78(segment.Segment());  // asked for twice; the first answer goes unused
                const UnkVec2Result n = fn_7100125e78(segment.Segment());
                walkable = up.x * n.x + up.y * n.y >= walk->slope;
            } else {
                walkable = fn_7100125e78(segment.Segment()).y > walk->slope;
            }
            const UnkSideTest_lebff90& test = reinterpret_cast<const UnkSideTest_lebff90&>(walk->test);
            if (test.fn) {
                bool settle_end = false;
                if (!test(last_segment, segment, walk->forward, cell, side, walk->widths, walk->layer, &settle_end)) {
                    if (settle_end)
                        fn_7100ec0884(&settle);
                    return kWalkCallback;
                }
            }
            if (!walkable) {
                fn_7100ec0884(&settle);
                return kWalkSlope;
            }
            if (!walk->crosses && fn_71002afc84(here, &side, walk->layer)) {
                fn_7100ec0884(&settle);
                return kWalkCrossing;
            }
            if (walk->sides != 0) {
                const u32 sides = fn_71002b009c(here);
                if ((walk->sides & sides) != walk->side_mask) {
                    fn_7100ec0884(&settle);
                    return kWalkOtherSides;
                }
            }

            u32 reason = 0;
            if (!fn_71002b106c(self->navmesh, cell, side, walk->cell_flags, walk->neighbour_flags, &reason)) {
                bool passes = false;
                if (reason == 2 && walk->doors) {
                    for (const UnkNavMeshItemEntry& entry : ItemOf(fn_710027a33c(self->navmesh, cell))->entries) {
                        if (!IsDoor(entry))
                            continue;
                        u16 door_cell = 0xffff;
                        u8 door_side = 0xff;
                        fn_710027c460(mesh, cell, side, walk->forward, &walk->widths, walk->layer, &door_cell,
                                      &door_side);
                        if (!is_side(door_cell, door_side) ||
                            fn_71002b106c(self->navmesh, door_cell, door_side, walk->cell_flags,
                                          walk->neighbour_flags, &reason) ||
                            reason != 2 || !walk->doors) {
                            passes = true;
                            continue;
                        }
                        for (const UnkNavMeshItemEntry& other :
                             ItemOf(fn_710027a33c(self->navmesh, door_cell))->entries) {
                            if (IsDoor(other)) {
                                PointOf(walk) = UnkPoint_lebff90(walk->forward ? segment.start : segment.end);
                                return kWalkVertex;
                            }
                        }
                        passes = true;
                    }
                }
                if (!passes) {
                    fn_7100ec0884(&settle);
                    switch (reason) {
                    case 1:
                    case 5:
                        return kWalkReason1;
                    case 2:
                    case 6:
                        return kWalkReason2;
                    case 3:
                    case 7:
                        return kWalkReason3;
                    case 4:
                    case 8:
                        return kWalkReason4;
                    }
                }
            }

            fn_710027c460(mesh, cell, side, walk->forward, &walk->widths, walk->layer, &next_cell, &next_side);
            if (is_side(next_cell, next_side)) {
                UnkNavMeshCell* next = &fn_710027a328(mesh, next_cell);
                if (walk->vertices && walk->vertices->count != 0) {
                    UnkNavMeshSidePair pair = fn_71002afe60(next, &next_side);
                    const u16 vertex = walk->forward ? pair.a : pair.b;
                    if (walk->vertices->Find(vertex) == walk->vertices->End()) {
                        fn_7100ec0884(&settle);
                        return first ? kWalkVertexAtStart : kWalkVertex;
                    }
                }
            }
            if (walk->group && fn_71002882d0(walk->group, cell, side)) {
                if (first)
                    return kWalkGroupAtStart;
                fn_7100ec0884(&settle);
                return kWalkGroup;
            }

            UnkPoint_lebff90 corner = walk->forward ? segment.end : segment.start;
            if (!first && walk->cell == cell && walk->side == side)
                corner = StartOf(walk);
            f32 length = 0.0f;
            if (walk->limit >= 0.0f) {
                length = sqrtf((from.x - corner.x) * (from.x - corner.x) + (from.y - corner.y) * (from.y - corner.y));
                if (length >= left) {
                    const CVector2D along = walk->forward ? segment.end - segment.start : segment.start - segment.end;
                    const f32 along_length = Length(along);
                    const CVector2D end{left * (along.x / along_length) + from.x, left * (along.y / along_length) + from.y};
                    PointOf(walk) = end;
                    if (walk->end_cell)
                        *walk->end_cell = cell;
                    if (walk->end_side)
                        *walk->end_side = side;
                    return kWalkLength;
                }
            }
            if (walk->limit >= 0.0f)
                left -= length;
            PointOf(walk) = corner;
            if (walk->end_cell)
                *walk->end_cell = cell;
            if (walk->end_side)
                *walk->end_side = side;
            if (!first && walk->cell == cell && walk->side == side)
                return kWalkCloses;
            last_cell = cell;
            cell = next_cell;
            last_side = side;
            side = next_side;
            from = corner;
            first = false;
        }
    }
    return kWalkNone;
}
