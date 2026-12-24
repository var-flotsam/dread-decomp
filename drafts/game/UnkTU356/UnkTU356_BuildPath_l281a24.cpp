// Unit 356: builds the path from a finished search of the navigation mesh. The chain of search nodes becomes a list
// of portals, the list is pulled taut, and the portals the path turns at become its points, together with the ids of
// the cells it touches. Names and layouts are placeholders.
#include <new>

#include "base/UnkNoArg.h"
#include "base/math/IsNear.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshPath.h"
#include "game/UnkNavPathNode.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

struct UnkNavMeshPathIds;
struct UnkNavMeshPathPos;
struct UnkPointTable_l2ac720;
struct UnkPortalList_l285a58;
struct UnkCrossing_l281a24;

struct UnkState_l281a24;

void SNavMeshPath_AddUniqueId(UnkNavMeshPathIds* self, s16 id);
void fn_71002adc7c(UnkNavMeshPath* self, void* value);
void fn_71002adfb4(UnkNavMeshPath* self, void* value);
void fn_71002ac624(UnkNavMeshPath* self, u16 a, u8 b, const UnkNavMeshPathPos* pos, const UnkObject_0x100* data,
                   bool f0, bool f1);
void fn_71002ac720(UnkPointTable_l2ac720* self, u32 index);
// Where the way from `node` to `next` crosses the side between them. This unit defines it, so the compiler knows it
// doesn't keep `out`'s address; noescape says so here.
void fn_71002853a4(UnkState_l281a24* self, UnkNavPathNode* node, UnkNavPathNode* next, UnkNavPathNode* previous,
                   UnkCrossing_l281a24* __attribute__((noescape)) out);
void fn_7100285a58(void* self, UnkPortalList_l285a58* list);

// A 2D point, copied component by component.
struct UnkPoint_l281a24 {
    f32 x, y;

    UnkPoint_l281a24() : x(0.0f), y(0.0f) {}
    UnkPoint_l281a24(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l281a24(const UnkPoint_l281a24& other) : x(other.x), y(other.y) {}
    UnkPoint_l281a24& operator=(const UnkPoint_l281a24& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

inline const UnkPoint_l281a24& AsPoint(const base::math::CVector2D& v) {
    return reinterpret_cast<const UnkPoint_l281a24&>(v);
}

// A link between two cells that do not touch: the side, cell and point at either end, and the cells it passes.
struct UnkLink_l281a24 {
    u8 field_0x0;
    u8 to_side;
    u16 to_cell;
    base::math::CVector2D to;  // 0x4
    u8 pad_0xc[0x10];
    u8 from_side;  // 0x1c
    u8 pad_0x1d;
    u16 from_cell;
    base::math::CVector2D from;  // 0x20
    u8 pad_0x28[0x30];
    const u16* cells;  // 0x58
    u32 cell_count;
    u8 pad_0x64[0x9c];

    UnkLink_l281a24() { fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(this)); }
    UnkLink_l281a24(const UnkLink_l281a24& other) {
        fn_71002b58c0(reinterpret_cast<UnkObject_0x100*>(this), reinterpret_cast<const UnkObject_0x100*>(&other));
    }
    ~UnkLink_l281a24() { fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(this)); }

    bool IsSet() const { return to_cell != 0xffff && from_cell != 0xffff; }
};
static_assert(sizeof(UnkLink_l281a24) == 0x100, "UnkLink_l281a24 layout");

// The link a search node was reached by.
inline const UnkLink_l281a24& LinkOf(const UnkNavPathNode* node) {
    return reinterpret_cast<const UnkLink_l281a24&>(node->data);
}

// A portal the path goes through: its two ends, and the point the path takes through it.
struct UnkPortal_l281a24 {
    u32 type;  // 2: a single point the path must pass
    u16 cell;
    u8 side;
    UnkPoint_l281a24 left;   // 0x8
    UnkPoint_l281a24 right;  // 0x10
    UnkLink_l281a24 link;    // 0x18
    UnkPoint_l281a24 point;  // 0x118
    bool on_path;            // 0x120

    UnkPortal_l281a24() : type(0), cell(0xffff), side(0xff), on_path(false) {}
    // A portal without a width.
    UnkPortal_l281a24(u32 type_, u16 cell_, u8 side_, UnkPoint_l281a24 at)
        : type(type_), cell(cell_), side(side_), left(at), right(at), on_path(false) {}
    UnkPortal_l281a24(u32 type_, u16 cell_, u8 side_, const base::math::CVector2D& at)
        : type(type_), cell(cell_), side(side_), left(at.x, at.y), right(left), on_path(false) {}
    UnkPortal_l281a24(u32 type_, u16 cell_, u8 side_, const UnkPoint_l281a24& left_, const UnkPoint_l281a24& right_)
        : type(type_), cell(cell_), side(side_), left(left_), right(right_), on_path(false) {}
    // The portal a link is left by.
    UnkPortal_l281a24(u32 type_, u16 cell_, u8 side_, const UnkPoint_l281a24& left_, const UnkPoint_l281a24& right_,
                      const UnkLink_l281a24& link_)
        : type(type_), cell(cell_), side(side_), left(left_), right(right_), link(link_), on_path(false) {}
};
static_assert(sizeof(UnkPortal_l281a24) == 0x128, "UnkPortal_l281a24 layout");

// Up to 250 portals with their count in front.
struct UnkPortals_l281a24 {
    u32 count;
    u8 storage[250 * sizeof(UnkPortal_l281a24)];

    UnkPortals_l281a24() : count(0) {}
    ~UnkPortals_l281a24() {
        for (u64 i = 0; i < count; ++i)
            Data()[i].~UnkPortal_l281a24();
    }

    UnkPortal_l281a24* Data() { return reinterpret_cast<UnkPortal_l281a24*>(storage); }

    inline void PushBack(const UnkPortal_l281a24& portal) {
        new (&Data()[count]) UnkPortal_l281a24(portal);
        ++count;
    }

    // The portal at `index`, growing the list to cover it first.
    UnkPortal_l281a24& At(u32 index) {
        u32 size = index + 1;
        if (size > count) {
            for (u32 i = count; i < size; ++i)
                new (&Data()[i]) UnkPortal_l281a24();
            count = size;
        }
        return Data()[index];
    }
};

// The three spans of a side fn_71002853a4 finds: before, at and after the crossing.
struct UnkCrossing_l281a24 {
    UnkPoint_l281a24 before_left, before_right;
    UnkPoint_l281a24 at_left, at_right;        // 0x10
    UnkPoint_l281a24 after_left, after_right;  // 0x20
    bool left_blocked;                         // 0x30
    bool right_blocked;
};

struct UnkMesh_l281a24 {
    u8 pad_0x0[0x2e0];
    f32 depth;  // the third coordinate of its points
};

// The search's state (UnkNavQueryState_b0202 of UnkTU356_Query_ovb0202.cpp, with the members this function reads).
struct UnkState_l281a24 {
    UnkNavMesh* mesh;
    u32 open_count;
    u8 open_storage[0x5dc70 - 0xc];
    void* field_0x5dc70;
    u8 pad_0x5dc78[0x18];
    UnkPoint_l281a24 start;  // 0x5dc90
    u16 start_cell;
    u8 start_side;
    u8 pad_0x5dc9b[0x5];
    bool to_goal;  // 0x5dca0
    u8 pad_0x5dca1[0x107];
    void* field_0x5dda8;
    void* field_0x5ddb0;
    void* field_0x5ddb8;
    u8 pad_0x5ddc0[0x18];
    UnkPoint_l281a24 goal;  // 0x5ddd8

    const UnkNavPathNode* BestNode() const {
        return *reinterpret_cast<const UnkNavPathNode* const*>(open_storage);
    }
    f32 Depth() const { return reinterpret_cast<const UnkMesh_l281a24*>(mesh)->depth; }
};
static_assert(__builtin_offsetof(UnkState_l281a24, field_0x5dda8) == 0x5dda8, "UnkState_l281a24 layout");
static_assert(__builtin_offsetof(UnkState_l281a24, goal) == 0x5ddd8, "UnkState_l281a24 layout");

struct UnkPosition_l281a24 {
    f32 x, y, z;

    UnkPosition_l281a24(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkPosition_l281a24(const UnkPoint_l281a24& point, f32 depth) : x(point.x), y(point.y), z(depth) {}
};

struct UnkPathPoints_l281a24 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual s32 vf_0x28();  // their count
};

// The path (navmesh::SNavMeshPath).
struct UnkPath_l281a24 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();  // empties it
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual UnkPathPoints_l281a24* vf_0x30(u32 index);

    bool changed;
    u8 pad_0x9[0x7];
    u8 points[0x12a70];  // 0x10
    f32 cost;            // 0x12a80

    void AddPoint(u16 cell, u8 side, const UnkPosition_l281a24& position, const UnkLink_l281a24& link, bool blocked,
                  bool corner) {
        changed = true;
        fn_71002ac624(reinterpret_cast<UnkNavMeshPath*>(points), cell, side,
                      reinterpret_cast<const UnkNavMeshPathPos*>(&position),
                      reinterpret_cast<const UnkObject_0x100*>(&link), blocked, corner);
    }
    void MarkPoint(u32 index) {
        changed = true;
        fn_71002ac720(reinterpret_cast<UnkPointTable_l2ac720*>(points), index);
    }
};
static_assert(__builtin_offsetof(UnkPath_l281a24, cost) == 0x12a80, "UnkPath_l281a24 layout");

inline bool Same(const UnkPoint_l281a24& a, const UnkPoint_l281a24& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y);
}

// The two ends of side `cell_side` of a cell.
inline void ReadSide(UnkNavMeshSideSegment* segment, const UnkNavMeshCell* cell, const u8& cell_side) {
    *segment = {};
    segment->field_0x10 = -1.0f;
    const u8 side = cell_side;
    fn_71002afea8(cell, &side, segment);
}

// Whether the path can pass the cell of a portal only through a door or the like.
static inline bool IsBlocked(UnkNavMesh* mesh, u16 cell) {
    return fn_71002b005c(fn_710027a33c(mesh, cell));
}

bool fn_7100281a24(UnkState_l281a24* self, UnkNavPathNode* node, UnkNavMeshPathIds* ids) {
    UnkPath_l281a24* path = reinterpret_cast<UnkPath_l281a24*>(ids);
    UnkNavMeshPath* links = reinterpret_cast<UnkNavMeshPath*>(ids);

    path->vf_0x18();
    if (!self->mesh)
        return false;
    fn_71002ad978(links, self->field_0x5dc70);
    fn_71002ad688(links, reinterpret_cast<UnkWeakTarget*>(self->mesh));
    fn_71002adbb0(links, self->field_0x5ddb0);
    fn_71002adc7c(links, self->field_0x5ddb8);
    fn_71002adfb4(links, self->field_0x5dda8);

    if (!node) {
        // Start and goal are in one cell: a straight line.
        path->AddPoint(self->start_cell, self->start_side, {self->start.x, self->start.y, self->Depth()},
                       UnkLink_l281a24(), false, false);
        path->AddPoint(self->start_cell, self->start_side, {self->goal, self->Depth()},
                       UnkLink_l281a24(), false, true);
        SNavMeshPath_AddUniqueId(ids, self->start_cell);
        return true;
    }

    path->cost = node->costs[2] + node->costs[1];
    UnkPortals_l281a24 portals;
    UnkNavPathNode* previous = nullptr;
    UnkNavPathNode* current = node;
    UnkNavPathNode* next = node->parent;
    {
        UnkPortal_l281a24 first;
        first.type = node->kind;
        first.cell = node->cell;
        first.side = node->side;
        if (self->to_goal)
            first.left = self->goal;
        else
            first.left = reinterpret_cast<const UnkPoint_l281a24&>(node->pos);
        first.right = first.left;
        portals.PushBack(first);
    }

    for (; next; previous = current, current = next, next = next->parent) {
        if (current->kind == 1) {
            const UnkLink_l281a24& link = LinkOf(current);
            if (link.IsSet()) {
                const u32 from_type = link.from_side != 0xff ? 2 : 1;
                const u32 to_type = link.to_side != 0xff ? 2 : 1;
                UnkPortal_l281a24 from(from_type, link.from_cell, link.from_side, link.from);
                portals.PushBack(from);
                UnkPortal_l281a24 to(to_type, link.to_cell, link.to_side, AsPoint(link.to), AsPoint(link.to), link);
                portals.PushBack(to);
                continue;
            }
            UnkCrossing_l281a24 crossing;
            fn_71002853a4(self, current, next, previous, &crossing);
            UnkNavMeshCell* cell = fn_710027a33c(self->mesh, current->cell);
            const u8 side = current->side;
            const UnkNavMeshEdge* edge = fn_71002afbe4(cell, &side);
            const u8& neighbour_side = edge->pad_0x4[0];
            if (Same(crossing.at_left, crossing.after_left) && Same(crossing.at_right, crossing.after_right)) {
                UnkPortal_l281a24 portal(current->kind, edge->field_0x2, neighbour_side, crossing.at_left,
                                         crossing.at_right);
                portals.PushBack(portal);
                continue;
            }
            const bool is_first = current == self->BestNode();
            const bool is_last = next->parent == nullptr;
            bool has_before = false;
            if (is_first) {
                if (!(crossing.left_blocked && crossing.right_blocked)) {
                    UnkPortal_l281a24 portal(current->kind, edge->field_0x2, neighbour_side, crossing.before_left,
                                             crossing.before_right);
                    portals.PushBack(portal);
                    has_before = true;
                }
            } else {
                UnkPortal_l281a24 portal(current->kind, edge->field_0x2, neighbour_side, crossing.at_left,
                                         crossing.at_right);
                portals.PushBack(portal);
            }
            if (!is_last) {
                UnkPortal_l281a24 portal(current->kind, edge->field_0x2, neighbour_side, crossing.after_left,
                                         crossing.after_right);
                portals.PushBack(portal);
            } else if (!has_before && (crossing.left_blocked || crossing.right_blocked)) {
                UnkPortal_l281a24 portal(current->kind, edge->field_0x2, neighbour_side, crossing.before_left,
                                         crossing.before_right);
                portals.PushBack(portal);
            }
        } else if (current->kind == 2) {
            UnkNavMeshSideSegment segment;
            ReadSide(&segment, fn_710027a33c(self->mesh, current->cell), current->side);
            UnkNavMeshSideSegment next_segment;
            ReadSide(&next_segment, fn_710027a33c(self->mesh, next->cell), next->side);
            const UnkLink_l281a24& link = LinkOf(current);
            if (link.IsSet()) {
                const u32 from_type = link.from_side != 0xff ? 2 : 1;
                const u32 to_type = link.to_side != 0xff ? 2 : 1;
                UnkPortal_l281a24 from(from_type, link.from_cell, link.from_side, link.from);
                portals.PushBack(from);
                UnkPortal_l281a24 to(to_type, link.to_cell, link.to_side, AsPoint(link.to), AsPoint(link.to), link);
                portals.PushBack(to);
            } else if (Same(AsPoint(next_segment.start), AsPoint(segment.start)) ||
                       Same(AsPoint(next_segment.end), AsPoint(segment.start))) {
                // The two sides meet at the start of this one.
                if (previous && LinkOf(previous).IsSet()) {
                    UnkNavMeshSideSegment to_segment;
                    ReadSide(&to_segment, fn_710027a33c(self->mesh, LinkOf(previous).to_cell), LinkOf(previous).to_side);
                    UnkPortal_l281a24 to(previous->kind, LinkOf(previous).to_cell, LinkOf(previous).to_side,
                                         AsPoint(to_segment.start));
                    portals.PushBack(to);
                }
                UnkPortal_l281a24 corner(current->kind, current->cell, current->side, AsPoint(segment.start));
                portals.PushBack(corner);
            } else if (Same(AsPoint(next_segment.start), AsPoint(segment.end)) ||
                       Same(AsPoint(next_segment.end), AsPoint(segment.end))) {
                if (previous && LinkOf(previous).IsSet()) {
                    UnkNavMeshSideSegment to_segment;
                    ReadSide(&to_segment, fn_710027a33c(self->mesh, LinkOf(previous).to_cell), LinkOf(previous).to_side);
                    UnkPortal_l281a24 to(previous->kind, LinkOf(previous).to_cell, LinkOf(previous).to_side,
                                         AsPoint(to_segment.end));
                    portals.PushBack(to);
                }
                UnkPortal_l281a24 corner(current->kind, current->cell, current->side, AsPoint(segment.end));
                portals.PushBack(corner);
            }
        }
    }

    UnkPortal_l281a24 last;
    last.left = self->start;
    last.right = last.left;
    last.cell = self->start_cell;
    last.side = self->start_side;
    portals.PushBack(last);
    reinterpret_cast<void (*)(UnkNoArg, UnkPortals_l281a24*)>(fn_7100285a58)(UnkNoArg(), &portals);

    s32 point = -1;
    bool blocked = false;
    for (s32 i = portals.count - 1; i >= 0; --i) {
        const UnkPortal_l281a24& portal = portals.At(i);
        if (portal.on_path) {
            blocked = portal.cell != 0xffff && IsBlocked(self->mesh, portal.cell);
            path->AddPoint(portal.cell, portal.side, {portal.point, self->Depth()}, portal.link,
                           blocked, portal.type == 2);
            point = path->vf_0x30(0)->vf_0x28() - 1;
        } else if (!blocked && point >= 0 && portal.cell != 0xffff && IsBlocked(self->mesh, portal.cell)) {
            path->MarkPoint(point);
            blocked = true;
        }
        SNavMeshPath_AddUniqueId(ids, portal.cell);
        const UnkNavMeshEdge* edge = fn_71002afbe4(fn_710027a33c(self->mesh, portal.cell), &portal.side);
        if (edge->field_0x2 != 0xffff)
            SNavMeshPath_AddUniqueId(ids, edge->field_0x2);
        if (portal.link.IsSet()) {
            for (const u16 *id = portal.link.cells, *end = id + portal.link.cell_count; id != end; ++id)
                SNavMeshPath_AddUniqueId(ids, *id);
        }
    }
    return true;
}
