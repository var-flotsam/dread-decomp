// Unit 356: where the way from a search node to the next one crosses the side between their cells: the side
// drawn in by the agent's size at a corner that isn't free, and the spans before, at and after the crossing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavPathNode.h"
#include "game/UnkTU356.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

struct UnkCrossing_l281a24;
struct UnkNavMesh_l27d180;
struct UnkUnit357Object;

struct UnkSize2f {
    f32 x, y;
    UnkSize2f(f32 x, f32 y) : x(x), y(y) {}
    UnkSize2f(const UnkSize2f& o) : x(o.x), y(o.y) {}
};

// The size as two halves of one word.
struct alignas(8) UnkExtent_l2853a4 {
    f32 x, y;
};

// The agent's size.
UnkSize2f fn_7100286a0c(UnkUnit357Object* self, u32 arg);
// Whether the way round the corner after a side (forwards or backwards) meets something other than the cell on
// its other side: a corner the agent has to keep clear of.
bool fn_710027d180(UnkNavMesh_l27d180* mesh, const u16* cell, const u8* side, bool forward, u32 flags);

// A 2D point, copied component by component.
struct UnkPoint_l2853a4 {
    f32 x, y;

    UnkPoint_l2853a4(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l2853a4(const UnkPoint_l2853a4& other) : x(other.x), y(other.y) {}
    UnkPoint_l2853a4& operator=(const UnkPoint_l2853a4& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

inline UnkPoint_l2853a4 operator+(const UnkPoint_l2853a4& a, const UnkPoint_l2853a4& b) {
    return UnkPoint_l2853a4(a.x + b.x, a.y + b.y);
}

inline UnkPoint_l2853a4 operator-(const UnkPoint_l2853a4& a, const UnkPoint_l2853a4& b) {
    return UnkPoint_l2853a4(a.x - b.x, a.y - b.y);
}

inline UnkPoint_l2853a4 operator*(f32 s, const UnkPoint_l2853a4& v) {
    return UnkPoint_l2853a4(s * v.x, s * v.y);
}

inline f32 Dot_l2853a4(const UnkPoint_l2853a4& a, const UnkPoint_l2853a4& b) {
    return a.x * b.x + a.y * b.y;
}

// A quarter turn to the left.
inline UnkPoint_l2853a4 Perp_l2853a4(const UnkPoint_l2853a4& v) {
    return UnkPoint_l2853a4(-v.y, v.x);
}

// The three spans of the side: before, at and after the crossing.
struct UnkSpans_l2853a4 {
    UnkPoint_l2853a4 before_left, before_right;
    UnkPoint_l2853a4 at_left, at_right;        // 0x10
    UnkPoint_l2853a4 after_left, after_right;  // 0x20
    bool left_blocked;                         // 0x30
    bool right_blocked;
};

// The edge of a cell: the cell and side on the other side, its length and its direction.
struct UnkEdge_l2853a4 {
    u8 index;
    u8 pad_0x1;
    u16 cell;
    u8 side;  // 0x4
    u8 pad_0x5[0x3];
    f32 length;                  // 0x8
    UnkPoint_l2853a4 direction;  // 0xc
};

inline u16 CellOf_l2853a4(const UnkNavPathNode* node) {
    return node->cell;
}

inline u8 SideOf_l2853a4(const UnkNavPathNode* node) {
    return node->side;
}

inline const UnkEdge_l2853a4* EdgeOf_l2853a4(UnkNavMeshCell* cell, const u8& side) {
    return reinterpret_cast<const UnkEdge_l2853a4*>(fn_71002afbe4(cell, &side));
}

// The side before or after a side, round a cell of `count` sides.
inline u8 Before_l2853a4(u8 side, u8 count) {
    return (side == 0 ? count : side) - 1;
}

inline u8 After_l2853a4(u8 side, u8 count) {
    return count - 1 == side ? 0 : side + 1;
}

inline const UnkPoint_l2853a4& Vertex_l2853a4(UnkNavMesh* mesh, u16 index) {
    return reinterpret_cast<const UnkPoint_l2853a4&>(*CNavMesh_GetVertex(mesh, index));
}

inline UnkNavMeshSidePair VerticesOf_l2853a4(UnkNavMeshCell* cell, u8&& side) {
    return fn_71002afe60(cell, &side);
}

inline bool IsCorner_l2853a4(UnkNavMesh* mesh, const u16& cell, const u8& side, bool forward, u32 flags) {
    return fn_710027d180(reinterpret_cast<UnkNavMesh_l27d180*>(mesh), &cell, &side, forward, flags);
}

// Half of the agent's size along an edge: its width along a steep one, its height along a flat one.
inline f32 Clamp_l2853a4(f32 v, f32 low, f32 high) {
    return !(v <= low) ? (!(v >= high) ? v : high) : low;
}

// A side of a cell as a line: its two ends and its normal.
struct UnkLine_l2853a4 {
    UnkPoint_l2853a4 left;
    UnkPoint_l2853a4 right;
    UnkPoint_l2853a4 normal;
};

void fn_71002853a4(UnkNavQueryState_b0202* self, UnkNavPathNode* node, UnkNavPathNode* next,
                   UnkNavPathNode* previous, UnkCrossing_l281a24* out) {
    UnkNavMeshQueryState* state = reinterpret_cast<UnkNavMeshQueryState*>(self);
    UnkSpans_l2853a4* spans = reinterpret_cast<UnkSpans_l2853a4*>(out);

    UnkNavMeshCell* cell = fn_710027a33c(state->mesh, node->cell);
    UnkEdge_l2853a4* edge = const_cast<UnkEdge_l2853a4*>(EdgeOf_l2853a4(cell, SideOf_l2853a4(node)));
    UnkNavMeshCell* neighbour = fn_710027a33c(state->mesh, edge->cell);
    UnkNavMeshSidePair ids = fn_71002afe60(neighbour, &edge->side);
    spans->before_left = Vertex_l2853a4(state->mesh, ids.a);
    spans->before_right = Vertex_l2853a4(state->mesh, ids.b);

    const bool left_corner =
        IsCorner_l2853a4(state->mesh, CellOf_l2853a4(node), SideOf_l2853a4(node), true, state->cell_flags);
    const bool right_corner =
        IsCorner_l2853a4(state->mesh, CellOf_l2853a4(node), SideOf_l2853a4(node), false, state->cell_flags);
    UnkSize2f size = fn_7100286a0c(reinterpret_cast<UnkUnit357Object*>(state->field_0x5dc20), node->field_0x108);
    if (size.x > edge->length)
        size.x = edge->length;
    if (size.y > edge->length)
        size.y = edge->length;
    const auto& extent = reinterpret_cast<const UnkExtent_l2853a4&>(size);

    const UnkEdge_l2853a4* own_before = EdgeOf_l2853a4(cell, Before_l2853a4(node->side, cell->field_0x10));
    const UnkEdge_l2853a4* own_after = EdgeOf_l2853a4(cell, After_l2853a4(node->side, cell->field_0x10));
    const UnkEdge_l2853a4* other_before = EdgeOf_l2853a4(neighbour, Before_l2853a4(edge->side, neighbour->field_0x10));
    const UnkEdge_l2853a4* other_after = EdgeOf_l2853a4(neighbour, After_l2853a4(edge->side, neighbour->field_0x10));

    UnkPoint_l2853a4 left_way(0.0f, 0.0f);
    UnkPoint_l2853a4 right_way(0.0f, 0.0f);
    if (left_corner) {
        const UnkPoint_l2853a4 dir_a = own_after->direction;
        f32 half_a = extent.y;
        if (dir_a.y < -0.70710677f || dir_a.y > 0.70710677f)
            half_a = extent.x;
        half_a *= 0.5f;
        const UnkPoint_l2853a4 dir_b = other_before->direction;
        f32 half_b = size.y;
        if (dir_b.y < -0.70710677f || dir_b.y > 0.70710677f)
            half_b = size.x;
        half_b *= 0.5f;
        const UnkPoint_l2853a4 off_a = half_a * Perp_l2853a4(dir_a);
        const UnkPoint_l2853a4 off_b = half_b * Perp_l2853a4(dir_b);
        const UnkPoint_l2853a4 way = off_b + off_a;
        left_way = UnkPoint_l2853a4(Clamp_l2853a4(way.x, size.x * -0.5f, size.x * 0.5f),
                                  Clamp_l2853a4(way.y, size.y * -0.5f, size.y * 0.5f));
    }
    if (right_corner) {
        const UnkPoint_l2853a4 dir_a = own_before->direction;
        f32 half_a = extent.y;
        if (dir_a.y < -0.70710677f || dir_a.y > 0.70710677f)
            half_a = extent.x;
        half_a *= 0.5f;
        const UnkPoint_l2853a4 dir_b = other_after->direction;
        f32 half_b = size.y;
        if (dir_b.y < -0.70710677f || dir_b.y > 0.70710677f)
            half_b = size.x;
        half_b *= 0.5f;
        const UnkPoint_l2853a4 off_a = half_a * Perp_l2853a4(dir_a);
        const UnkPoint_l2853a4 off_b = half_b * Perp_l2853a4(dir_b);
        const UnkPoint_l2853a4 way = off_b + off_a;
        right_way = UnkPoint_l2853a4(Clamp_l2853a4(way.x, size.x * -0.5f, size.x * 0.5f),
                                  Clamp_l2853a4(way.y, size.y * -0.5f, size.y * 0.5f));
    }

    // Draw the side in at the corners.
    const UnkPoint_l2853a4 moved_left = left_way + spans->before_left;
    const UnkPoint_l2853a4 moved_right = right_way + spans->before_right;
    const UnkPoint_l2853a4 dir_m = edge->direction;
    f32 half_m = extent.y;
    if (dir_m.y < -0.70710677f || dir_m.y > 0.70710677f)
        half_m = extent.x;
    half_m *= 0.5f;
    if (left_corner)
        spans->before_left = spans->before_left - half_m * edge->direction;
    if (right_corner)
        spans->before_right = spans->before_right + half_m * edge->direction;

    // A way that leads back over the side is blocked before the crossing, the other after it.
    const f32 left_side = Dot_l2853a4(left_way, Perp_l2853a4(edge->direction));
    const f32 right_side = Dot_l2853a4(right_way, Perp_l2853a4(edge->direction));
    spans->left_blocked = left_side >= 0.0f;
    spans->right_blocked = right_side >= 0.0f;
    bool keep_left = true;
    bool keep_right = true;
    if (next && !(spans->left_blocked && spans->right_blocked) && next->side != 0xff) {
        UnkNavMeshCell* line_cell = fn_710027a33c(state->mesh, next->cell);
        const UnkEdge_l2853a4* line_edge = EdgeOf_l2853a4(line_cell, SideOf_l2853a4(next));
        UnkNavMeshSidePair line_ids = VerticesOf_l2853a4(line_cell, SideOf_l2853a4(next));
        const UnkLine_l2853a4 line = {Vertex_l2853a4(state->mesh, line_ids.b), Vertex_l2853a4(state->mesh, line_ids.a),
                                      Perp_l2853a4(line_edge->direction)};
        if (!spans->left_blocked)
            keep_left = Dot_l2853a4(left_way, line.normal) >= 0.0f;
        if (!spans->right_blocked)
            keep_right = Dot_l2853a4(right_way, line.normal) >= 0.0f;
    }
    if (previous && (spans->left_blocked | spans->right_blocked) && previous->side != 0xff) {
        UnkNavMeshCell* line_cell = fn_710027a33c(state->mesh, previous->cell);
        const UnkEdge_l2853a4* line_edge = EdgeOf_l2853a4(line_cell, SideOf_l2853a4(previous));
        UnkNavMeshSidePair line_ids = VerticesOf_l2853a4(line_cell, SideOf_l2853a4(previous));
        const UnkLine_l2853a4 line = {Vertex_l2853a4(state->mesh, line_ids.b), Vertex_l2853a4(state->mesh, line_ids.a),
                                      Perp_l2853a4(line_edge->direction)};
        if (spans->left_blocked)
            keep_left = Dot_l2853a4(left_way, line.normal) <= 0.0f;
        if (spans->right_blocked)
            keep_right = Dot_l2853a4(right_way, line.normal) <= 0.0f;
    }

    spans->at_left = spans->before_left;
    spans->after_left = spans->before_left;
    if (keep_left) {
        (spans->left_blocked ? spans->at_left.x : spans->after_left.x) = moved_left.x;
        (spans->left_blocked ? spans->at_left.y : spans->after_left.y) = moved_left.y;
    }
    spans->at_right = spans->before_right;
    spans->after_right = spans->before_right;
    if (keep_right) {
        (spans->right_blocked ? spans->at_right.x : spans->after_right.x) = moved_right.x;
        (spans->right_blocked ? spans->at_right.y : spans->after_right.y) = moved_right.y;
    }
}
