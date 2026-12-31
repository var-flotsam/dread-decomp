// UnkTU2568 unit: one step of a walker along the sides of the navigation mesh, from the state its caller holds
// by reference. First skips the sides that go on straight for less than the walker's shortest length; then,
// when the walker has a distance to go and stands on a side, walks along that side (fn_7100ec2b34). In mode 1
// it only does so round a corner that opens upwards.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/malloc.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

struct Vec2_lec2b34;
struct UnkSideWalker_lec2b34;
void fn_7100ec2b34(f32 step, UnkNavMesh* mesh, UnkSideWalker_lec2b34* self, u16 cell, u8 side, UnkSegment2D* edge,
                   const Vec2_lec2b34* dir, const CVector2D* point);

struct Vec2_lec0884 {
    f32 x;
    f32 y;

    Vec2_lec0884(f32 x_, f32 y_) : x(x_), y(y_) {}
    Vec2_lec0884(const Vec2_lec0884& o) : x(o.x), y(o.y) {}
    Vec2_lec0884& operator=(const Vec2_lec0884& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
    Vec2_lec0884 operator-() const { return Vec2_lec0884(-x, -y); }
};

// A side of a cell: its length and its unit direction.
struct UnkSide_lec0884 {
    u8 pad_0x0[0x8];
    f32 length;             // 0x8
    Vec2_lec0884 direction;  // 0xc
};

struct UnkWalker_lec0884 {
    u16 start_cell;  // 0x0
    u8 start_side;   // 0x2
    u8 pad_0x3[0x15];
    bool reverse;  // 0x18, walks the sides backwards when set
    u8 pad_0x19[0x7];
    u32 flags;  // 0x20
    u8 pad_0x24[0x4];
    Vec2_lec0884* pos;  // 0x28
    u8 pad_0x30[0x10];
    CVector2D widths;  // 0x40
    f32 distance;      // 0x48
    u8 pad_0x4c[0x8];
    f32 min_length;  // 0x54, shorter runs of sides are skipped
    u8 pad_0x58[0x4];
    s32 mode;  // 0x5c
    u8 pad_0x60[0x30];
    u16* cell;  // 0x90
    u8* side;   // 0x98
};
static_assert(__builtin_offsetof(UnkWalker_lec0884, side) == 0x98, "layout");

// The caller's state, by reference.
struct UnkWalkState_lec0884 {
    UnkWalker_lec0884* walker;
    UnkNavMesh* mesh;
    u16* cell;
    u8* side;
    u16* prev_cell;
    u8* prev_side;
};

struct UnkEmptySegment_lec0884 : UnkSegment2D {
    UnkEmptySegment_lec0884() {
        start.x = 0.0f;
        start.y = 0.0f;
        end.x = 0.0f;
        end.y = 0.0f;
        field_0x10 = -1.0f;
    }
};

static inline const UnkSide_lec0884* SideOf_lec0884(UnkNavMeshCell* cell, const u8* side) {
    return reinterpret_cast<const UnkSide_lec0884*>(fn_71002afbe4(cell, side));
}

static inline bool Overlap_lec0884(UnkSegment2D* a, UnkSegment2D* b) {
    return fn_71001263bc(reinterpret_cast<char*>(a), reinterpret_cast<char*>(b), 0.001f);
}

static inline bool FacesUp_lec0884(UnkVec2Result normal) {
    return normal.y > 0.0f;
}

static inline void GetSegment_lec0884(UnkNavMeshCell* cell, const u8* side, UnkSegment2D* out) {
    fn_71002afea8(cell, side, reinterpret_cast<UnkNavMeshSideSegment*>(out));
}

// The segment's unit direction, or zero for a degenerate segment.
static inline Vec2_lec0884 Direction_lec0884(const UnkSegment2D& segment) {
    f32 x = segment.end.x - segment.start.x;
    f32 y = segment.end.y - segment.start.y;
    f32 length = sqrtf(x * x + y * y);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        x *= inv;
        y *= inv;
    }
    return Vec2_lec0884(x, y);
}

// Moves the state on past the sides, end to end in one line, that are shorter together than the walker's
// shortest length. Stops at the walker's first side and where the mesh has no next one.
static inline void SkipShortSides_lec0884(UnkWalkState_lec0884* state) {
    if (!(state->walker->min_length > 0.0f))
        return;
    while (true) {
        u16 prev_cell = *state->prev_cell;
        u8 prev_side = *state->prev_side;
        u16 cell = *state->cell;
        u8 side = *state->side;
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        const UnkSide_lec0884* first = SideOf_lec0884(&fn_710027a328(state->mesh, cell), &side);
        f32 length = first->length;
        f32 min_length = state->walker->min_length;
        while (length < min_length) {
            fn_710027c460(state->mesh, cell, side, !state->walker->reverse, &state->walker->widths,
                          state->walker->flags, &next_cell, &next_side);
            if ((next_cell == state->walker->start_cell && next_side == state->walker->start_side) || next_cell == 0xffff ||
                next_side == 0xff)
                return;
            prev_cell = cell;
            prev_side = side;
            cell = next_cell;
            side = next_side;
            const UnkSide_lec0884* next = SideOf_lec0884(&fn_710027a328(state->mesh, cell), &side);
            f32 dot = first->direction.x * next->direction.x + first->direction.y * next->direction.y;
            bool straight = IsNear(dot, 1.0f);
            min_length = state->walker->min_length;
            if (!straight)
                break;
            length += next->length;
        }
        if (!(length < min_length))
            return;
        *state->prev_cell = prev_cell;
        *state->prev_side = prev_side;
        *state->cell = cell;
        *state->side = side;
        *state->walker->cell = *state->cell;
        *state->walker->side = *state->side;
        UnkNavMeshCell* mesh_cell = &fn_710027a328(state->mesh, *state->cell);
        UnkEmptySegment_lec0884 segment;
        GetSegment_lec0884(mesh_cell, state->side, &segment);
        *state->walker->pos = reinterpret_cast<const Vec2_lec0884&>(state->walker->reverse ? segment.end : segment.start);
    }
}

struct UnkSettle_lebff90;
void fn_7100ec0884(UnkSettle_lebff90* self) {
    auto* state = reinterpret_cast<UnkWalkState_lec0884*>(self);
    SkipShortSides_lec0884(state);
    if (!(state->walker->distance > 0.0f) || *state->cell == 0xffff || *state->side == 0xff)
        return;

    UnkNavMeshCell* cell = &fn_710027a328(state->mesh, *state->cell);
    UnkEmptySegment_lec0884 segment;
    GetSegment_lec0884(cell, state->side, &segment);
    const UnkSide_lec0884* side = SideOf_lec0884(cell, state->side);
    Vec2_lec0884 along = state->walker->reverse ? -side->direction : side->direction;
    f32 length = side->length;

    UnkEmptySegment_lec0884 prev_segment;
    if (*state->prev_cell != 0xffff && *state->prev_side != 0xff)
        GetSegment_lec0884(&fn_710027a328(state->mesh, *state->prev_cell), state->prev_side, &prev_segment);
    Vec2_lec0884 prev_along =
        state->walker->reverse ? Direction_lec0884(prev_segment) : -Direction_lec0884(prev_segment);

    if (state->walker->mode == 1) {
        if (*state->prev_cell == 0xffff || *state->prev_side == 0xff)
            return;
        // Past a corner that opens upwards.
        if (state->walker->reverse) {
            if (Overlap_lec0884(&prev_segment, &segment) || !(fn_7100125e78(&prev_segment).x < 0.0f))
                return;
        } else {
            if (Overlap_lec0884(&prev_segment, &segment) || !(fn_7100125e78(&prev_segment).x > 0.0f))
                return;
        }
        if (!FacesUp_lec0884(fn_7100125e78(&segment)))
            return;
    }
    fn_7100ec2b34(length, state->mesh, reinterpret_cast<UnkSideWalker_lec2b34*>(state->walker), *state->cell,
                  *state->side, &segment, reinterpret_cast<const Vec2_lec2b34*>(&along),
                  reinterpret_cast<const CVector2D*>(&prev_along));
}
