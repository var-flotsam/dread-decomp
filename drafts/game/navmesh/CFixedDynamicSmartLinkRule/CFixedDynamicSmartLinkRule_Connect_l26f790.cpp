// Applies the rule to one side of a cell, one way: finds where the rule's shape starts and ends on the mesh,
// checks both places, and adds the link between them to the list. Names and layouts are placeholders.
#include <new>

#include "base/UnkCountedArray.h"
#include "base/UnkEmptyDtorElem.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/GetOrGrowOwnedListAt.h"
#include "game/UnkMotionRule.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU54.h"
#include "game/UnkTU55.h"
#include "game/UnkTimeline.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::Matrix44;
using base::math::Vector3;

__attribute__((visibility("hidden"))) extern char g_unk_7101a20e20[];

struct UnkPoint_A1_b63;
struct UnkTreeNode_A1_b63;
struct UnkTreeVisit2_A1_b63;
bool fn_7100273ff0(UnkTreeVisit2_A1_b63* self, UnkTreeNode_A1_b63* node, UnkPoint_A1_b63* a, UnkPoint_A1_b63* b);
bool fn_71002b106c(UnkNavMesh* mesh, u16 cell_id, u8 side, u32 cell_flags, u32 neighbour_flags, u32* reason);

struct UnkPoint2_l2b5aa8;
struct UnkLinkKeys_l2b5aa8;
struct UnkLinkRecord_l2b5aa8;
void fn_71002b5aa8(UnkLinkRecord_l2b5aa8* self, const u16* from_id, const u8* from_kind,
                   const UnkPoint2_l2b5aa8* from_point, const base::math::Vector3* from_pos, u32 from_value,
                   const u16* to_id, const u8* to_kind, const UnkPoint2_l2b5aa8* to_point,
                   const base::math::Vector3* to_pos, u32 to_value, const CStrId* name, bool flag_a, f32 a, f32 b,
                   bool flag_b, bool flag_c, f32 c, const CRntVector<u16>* entries, const UnkLinkKeys_l2b5aa8* keys_a,
                   const UnkLinkKeys_l2b5aa8* keys_b, const UnkLinkKeys_l2b5aa8* keys_c);

// A 2D direction or point, copied word by word as base::math::Vector3 is.
struct UnkPoint_l26f790 {
    f32 x;
    f32 y;
    UnkPoint_l26f790(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l26f790(const UnkPoint_l26f790& o) {
        reinterpret_cast<a_u32*>(this)[0] = reinterpret_cast<const a_u32*>(&o)[0];
        reinterpret_cast<a_u32*>(this)[1] = reinterpret_cast<const a_u32*>(&o)[1];
    }
    UnkPoint_l26f790 operator-() const { return UnkPoint_l26f790(-x, -y); }
};

inline bool IsNear(f32 value, f32 centre, f32 margin) { return value - margin <= centre && value + margin >= centre; }

inline bool IsNear(const UnkPoint_l26f790& value, const UnkPoint_l26f790& centre) {
    return IsNear(value.x, centre.x, 0.001f) && IsNear(value.y, centre.y, 0.001f);
}

// The vector turned a quarter turn.
inline UnkPoint_l26f790 Turned(const UnkPoint_l26f790& v) { return UnkPoint_l26f790(-v.y, v.x); }

inline const UnkPoint_l26f790& DirectionOf(const UnkNavMeshEdge* edge) {
    return reinterpret_cast<const UnkPoint_l26f790&>(edge->field_0xc);
}

// The shape of the rule: the vector it starts along, the one it ends along, and its parts.
struct UnkShape_l26f790 {
    UnkPoint_l26f790 first;   // 0x0
    UnkPoint_l26f790 second;  // 0x8
    void* children;           // 0x10
    u8 pad_0x18[0x20];
    bool leaf;        // 0x38
    f32 length;       // 0x3c
    u32 cell_kind;    // 0x40
    u8 pad_0x44[0xc];
};
static_assert(sizeof(UnkShape_l26f790) == 0x50, "UnkShape_l26f790 layout");

struct UnkRule_l26f790 {
    u8 pad_0x0[0x20];
    UnkShape_l26f790 shape;  // 0x20
    f32 end;                 // 0x70
    u32 from_value;          // 0x74
    u32 field_0x78;
    u32 to_value;  // 0x7c
    bool mirrored;  // 0x80
    bool both_ways;
    u8 pad_0x82[6];
    CStrId name;  // 0x88
    bool field_0x90;
    bool field_0x91;
    bool field_0x92;
    f32 field_0x94;
    s32 link_kind;  // 0x98
};
static_assert(__builtin_offsetof(UnkRule_l26f790, link_kind) == 0x98, "UnkRule_l26f790 layout");

// A side of a cell; its elements are destroyed out of line.
struct UnkSideId_l26f790 {
    u16 cell;
    u8 side;
    bool IsValid() const { return cell != 0xffff && side != 0xff; }
    ~UnkSideId_l26f790() { fn_71002874dc(this); }
};
static_assert(sizeof(UnkSideId_l26f790) == 4, "UnkSideId_l26f790 layout");

template <class T>
struct UnkList_l26f790 : CRntVector<T> {
    UnkList_l26f790() : CRntVector<T>(0xf) {}
    ~UnkList_l26f790() { this->Free(); }
};

using UnkCells_l26f790 = UnkList_l26f790<u16>;
using UnkSides_l26f790 = UnkList_l26f790<UnkSideId_l26f790>;

// Follow the shape from a side to its first end, and on from there to the other.
bool fn_71002707c0(UnkRule_l26f790* self, UnkNavMesh* mesh, u32 flags, bool backwards, bool* forward, bool reverse,
                   u16 cell, u8 side, UnkShape_l26f790* shape, void* used, u32 cell_flags, u32 neighbour_flags,
                   UnkCells_l26f790* cells, UnkSides_l26f790* sides, UnkSides_l26f790* side_keys,
                   UnkSides_l26f790* cell_keys, bool* to_forward, u16* to_cell, u8* to_side, CVector2D* to_point,
                   u16* last_cell, u8* last_side, bool field_0x70, u16* from_cell, u8* from_side,
                   CVector2D* from_point, bool field_0x90);
bool fn_71002714a0(UnkRule_l26f790* self, UnkNavMesh* mesh, u32 flags, bool forward, bool reverse, u16 cell, u8 side,
                   UnkShape_l26f790* shape, void* used, u32 cell_flags, u32 neighbour_flags, UnkCells_l26f790* cells,
                   UnkSides_l26f790* sides, UnkSides_l26f790* side_keys, UnkSides_l26f790* cell_keys,
                   bool* to_forward, u16* to_cell, u8* to_side, CVector2D* to_point);

// The callable that walks the shape's parts: a std::function holding the lambda that calls it again.
struct UnkCallable_l26f790 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Destroy();
    virtual void DestroyAndFree();
};

struct UnkVisitor_l26f790 {
    struct Held {
        char* vtable;
        UnkVisitor_l26f790* visit;
        const bool* flip;
        u8 pad_0x18[8];
    };
    alignas(16) Held held;
    UnkCallable_l26f790* target;  // 0x20

    explicit UnkVisitor_l26f790(const bool* flip) {
        held.vtable = g_unk_7101a20e20;
        held.visit = this;
        held.flip = flip;
        target = reinterpret_cast<UnkCallable_l26f790*>(&held);
    }
    ~UnkVisitor_l26f790() {
        if (target == reinterpret_cast<UnkCallable_l26f790*>(&held))
            target->Destroy();
        else if (target)
            target->DestroyAndFree();
    }
    bool Visit(UnkShape_l26f790* shape, CVector2D* a, CVector2D* b) {
        return fn_7100273ff0(reinterpret_cast<UnkTreeVisit2_A1_b63*>(&held.visit),
                             reinterpret_cast<UnkTreeNode_A1_b63*>(shape), reinterpret_cast<UnkPoint_A1_b63*>(a),
                             reinterpret_cast<UnkPoint_A1_b63*>(b));
    }
};
static_assert(__builtin_offsetof(UnkVisitor_l26f790, target) == 0x20, "UnkVisitor_l26f790 layout");

// The record of a link between two sides, built from its parts.
struct alignas(8) UnkLink_l26f790 {
    u8 storage[0x100];

    UnkLink_l26f790(const UnkRule_l26f790* rule, const u16& from_cell, const u8& from_side, const CVector2D& from_point,
                    const Vector3& from_position, const u16& to_cell, const u8& to_side, const CVector2D& to_point,
                    const Vector3& to_position, f32 a, f32 b, const UnkCells_l26f790& cells,
                    const UnkSides_l26f790& sides, const UnkSides_l26f790& side_keys,
                    const UnkSides_l26f790& cell_keys) {
        fn_71002b5aa8(reinterpret_cast<UnkLinkRecord_l2b5aa8*>(this), &from_cell, &from_side,
                      reinterpret_cast<const UnkPoint2_l2b5aa8*>(&from_point), &from_position, rule->from_value,
                      &to_cell, &to_side, reinterpret_cast<const UnkPoint2_l2b5aa8*>(&to_point), &to_position,
                      rule->to_value, &rule->name, rule->field_0x90, a, b, rule->field_0x91, rule->field_0x92,
                      rule->field_0x94, &cells, reinterpret_cast<const UnkLinkKeys_l2b5aa8*>(&sides),
                      reinterpret_cast<const UnkLinkKeys_l2b5aa8*>(&side_keys),
                      reinterpret_cast<const UnkLinkKeys_l2b5aa8*>(&cell_keys));
    }
    UnkLink_l26f790(const UnkLink_l26f790& other) {
        fn_71002b58c0(reinterpret_cast<UnkObject_0x100*>(this), reinterpret_cast<const UnkObject_0x100*>(&other));
    }
    ~UnkLink_l26f790() { fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(this)); }
};

using UnkLinks_l26f790 = base::UnkCountedArray<UnkLink_l26f790, 1>;  // the capacity is not known

// The side before this one, going round the cell.
inline u8 PreviousSide(u8 side, u8 count) { return (side == 0 ? count : side) - 1; }

// Whether the shape is one of the kind and the side is a side at all.
inline bool Takes(const UnkShape_l26f790& shape, u32 kind, u16 cell, u8 side) {
    return shape.cell_kind == kind && cell != 0xffff && side != 0xff;
}

// The motion the timeline makes over its whole length.
static inline void WholeMotion(UnkTimeline* timeline, UnkStruct_71007142e8* motion) {
    fn_71007142e8(motion);
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
}

inline void SetCross(Vector3* out, const Vector3& a, const Vector3& b) {
    out->x = a.y * b.z - a.z * b.y;
    out->y = a.z * b.x - a.x * b.z;
    out->z = a.x * b.y - a.y * b.x;
}

inline Vector3 PositionOf(const Matrix44& matrix) { return Vector3(matrix.m[3], matrix.m[7], matrix.m[11]); }

// Moves the matrix by the point.
inline void Translate(Matrix44* matrix, const CVector2D& point) {
    const Vector3 position = PositionOf(*matrix) + Vector3(point.x, point.y, 0.0f);
    matrix->m[3] = position.x;
    matrix->m[7] = position.y;
    matrix->m[11] = position.z;
}

void fn_710026f790(UnkRule_l26f790* self, UnkTimeline* timeline, UnkNavMesh* mesh, u32 flags, u16 cell_id, u8 side,
                   bool reverse, void* used, UnkLinks_l26f790* links, u32 cell_flags, u32 neighbour_flags) {
    if (self->shape.cell_kind == 1) {
        if (cell_id == 0xffff || side == 0xff)
            return;
    } else if (!Takes(self->shape, 4, cell_id, side)) {
        return;
    }
    if (IsNear(self->shape.first.x, 0.0f, 0.001f) && IsNear(self->shape.first.y, 0.0f, 0.001f))
        return;
    if (self->shape.length - 0.001f <= 0.0f && self->shape.length + 0.001f >= 0.0f)
        return;
    if (used && fn_71002882d0(used, cell_id, side))
        return;
    u32 reason;
    if (!fn_71002b106c(mesh, cell_id, side, cell_flags, neighbour_flags, &reason))
        return;
    UnkNavMeshCell* cell = fn_710027a328(mesh, cell_id);
    if (!cell->flag)
        return;

    // The side has to face the way the shape ends; it is walked forward when the shape starts along it too.
    const UnkNavMeshEdge* edge = fn_71002afbe4(cell, &side);
    const UnkPoint_l26f790 facing = Turned(DirectionOf(edge));
    const UnkPoint_l26f790 last = reverse ? UnkPoint_l26f790(-self->shape.second.x, self->shape.second.y) : self->shape.second;
    if (!IsNear(facing, last))
        return;
    const UnkPoint_l26f790 first = reverse ? UnkPoint_l26f790(-self->shape.first.x, self->shape.first.y) : self->shape.first;
    const bool forward = IsNear(Turned(first), facing);

    UnkCells_l26f790 cells;
    UnkSides_l26f790 sides;
    UnkSides_l26f790 side_keys;
    UnkSides_l26f790 cell_keys;
    u16 to_cell = 0xffff;
    u8 to_side = 0xff;
    CVector2D to_point = {0.0f, 0.0f};
    bool to_forward = forward;
    u16 from_cell = 0xffff;
    u8 from_side = 0xff;
    CVector2D from_point = {0.0f, 0.0f};
    u16 last_cell = 0xffff;
    u8 last_side = 0xff;
    const u8 next_side = forward ? (side == cell->field_0x10 - 1 ? 0 : side + 1)
                                 : PreviousSide(side, cell->field_0x10);
    bool from_forward = forward;
    const bool starts = fn_71002707c0(self, mesh, flags, !forward, &from_forward, reverse, cell_id, next_side,
                                      &self->shape, used, cell_flags, neighbour_flags, &cells, &sides, &side_keys,
                                      &cell_keys, &to_forward, &to_cell, &to_side, &to_point, &last_cell, &last_side,
                                      true, &from_cell, &from_side, &from_point, true);
    if (from_cell == 0xffff || !starts || from_side == 0xff)
        return;
    const bool ends = fn_71002714a0(self, mesh, flags, forward, reverse, cell_id, side, &self->shape, used, cell_flags,
                                    neighbour_flags, &cells, &sides, &side_keys, &cell_keys, &to_forward, &to_cell,
                                    &to_side, &to_point);
    if (!timeline || !ends)
        return;
    if (used && fn_71002882d0(used, to_cell, to_side))
        return;
    const UnkSideId_l26f790* ids = sides.data;
    const u32 id_count = sides.count;
    for (const UnkSideId_l26f790* id = ids; id != ids + id_count; ++id) {
        if (id->IsValid()) {
            u32 why;
            if (!fn_71002b106c(mesh, id->cell, id->side, cell_flags, neighbour_flags, &why))
                return;
        }
    }

    UnkNavMeshSideSegment from_segment;
    from_segment.start.x = 0.0f;
    from_segment.start.y = 0.0f;
    from_segment.end.x = 0.0f;
    from_segment.end.y = 0.0f;
    from_segment.field_0x10 = -1.0f;
    fn_71002afea8(cell, &side, &from_segment);
    UnkNavMeshCell* to = fn_710027a328(mesh, to_cell);
    UnkNavMeshSideSegment to_segment;
    to_segment.start.x = 0.0f;
    to_segment.start.y = 0.0f;
    to_segment.end.x = 0.0f;
    to_segment.end.y = 0.0f;
    to_segment.field_0x10 = -1.0f;
    fn_71002afea8(to, &to_side, &to_segment);

    // The frame of the side it starts at.
    const UnkPoint_l26f790 direction = forward ? DirectionOf(edge) : -DirectionOf(edge);
    const Vector3 along(direction.x, direction.y, 0.0f);
    Vector3 normal;
    {
        const UnkVec2Result turned = fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(&from_segment));
        normal = Vector3(turned.x, turned.y, 0.0f);
    }
    Vector3 across;
    SetCross(&across, normal, along);
    Matrix44 from_frame;
    fn_71000769f0(&from_frame, &across, &normal, &along, &g_unk_7101647790);
    Vector3 from_position = fn_7100079b18(reinterpret_cast<Transform*>(&from_frame), 0.0f);

    // The frame of the side it ends at, from the shape's last part.
    UnkVisitor_l26f790 visitor(&reverse);
    CVector2D last_first = {0.0f, 0.0f};
    CVector2D last_second = {0.0f, 0.0f};
    visitor.Visit(&self->shape, &last_first, &last_second);
    if (self->mirrored) {
        last_first.x = -last_first.x;
        last_first.y = -last_first.y;
    }
    Vector3 to_along;
    to_along = Vector3(last_first.x, last_first.y, 0.0f);
    Vector3 to_normal;
    to_normal = Vector3(last_second.x, last_second.y, 0.0f);
    Vector3 to_across;
    SetCross(&to_across, to_normal, to_along);
    Matrix44 to_frame;
    fn_71000769f0(&to_frame, &to_across, &to_normal, &to_along, &g_unk_7101647790);
    Vector3 to_position = fn_7100079b18(reinterpret_cast<Transform*>(&to_frame), 0.0f);

    f32 before = 0.0f;
    f32 after = 0.0f;
    if (self->field_0x90) {
        before = self->shape.length - self->end;
        after = self->shape.length - before;
    }

    // One end of these kinds is wherever the motion comes from or leads to.
    if (self->link_kind == 2 || self->link_kind == 3) {
        UnkStruct_71007142e8 motion;
        WholeMotion(timeline, &motion);
        Matrix44 matrix;
        base::math::CopyMatrix(&matrix, motion.xform.GetMatrix());
        switch (self->link_kind) {
        case 2: {
            base::math::CopyMatrix(&matrix, fn_71000127c8(from_frame, matrix));
            {
                Translate(&matrix, from_point);
                const Vector3 position = PositionOf(matrix);
                fn_710007b444(&to_point, reinterpret_cast<const UnkVec3*>(&position));
            }
            to_position = fn_7100079b18(reinterpret_cast<Transform*>(&matrix), 0.0f);
            to_cell = CNavMesh_FindCellIndexAtPoint(mesh, &to_point, flags);
            to_side = 0xff;
            break;
        }
        case 3: {
            fn_710007839c(&matrix);
            base::math::CopyMatrix(&matrix, fn_71000127c8(to_frame, matrix));
            {
                Translate(&matrix, to_point);
                const Vector3 position = PositionOf(matrix);
                fn_710007b444(&from_point, reinterpret_cast<const UnkVec3*>(&position));
            }
            from_position = fn_7100079b18(reinterpret_cast<Transform*>(&matrix), 0.0f);
            from_cell = CNavMesh_FindCellIndexAtPoint(mesh, &from_point, flags);
            from_side = 0xff;
            break;
        }
        }
    }

    const UnkLink_l26f790 link(self, from_cell, from_side, from_point, from_position, to_cell, to_side, to_point,
                               to_position, before, after, cells, sides, side_keys, cell_keys);
    new (links->end()) UnkLink_l26f790(link);
    ++links->count;
}
