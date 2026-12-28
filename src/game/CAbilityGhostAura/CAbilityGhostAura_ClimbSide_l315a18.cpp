// CAbilityGhostAura unit: one step of a climb along navigation-mesh cell sides, a callback over a side: stops at
// sides that turn down, turn too sharply or rise too far, probes the headroom at the top of a wall and records
// the points to land on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU367.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;

// The sweep handed to the probe, with its direction (end - start).
struct UnkClimbSweep_l315a18 {
    UnkVec2Result start;
    UnkVec2Result end;
    UnkVec2Result delta;
    UnkClimbSweep_l315a18(const UnkVec2Result& s, const UnkVec2Result& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

// The probe's result: no cell (0xffff), no side (0xff), points cleared.
struct UnkClimbProbeResult_l315a18 {
    u16 cell;
    u8 side;
    UnkVec2Result points[5];
    f32 distance;
    UnkClimbProbeResult_l315a18()
        : cell(0xffff), side(0xff),
          points{{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}}, distance(0.0f) {}
};

// A recorded point of the climb, and whether it is on top of a wall.
struct UnkClimbPoint_l315a18 {
    bool after_wall;
    UnkVec2Result pos;
    UnkClimbPoint_l315a18(bool after_wall_, const UnkVec2Result& pos_) : after_wall(after_wall_), pos(pos_) {}
};

// The callback's captures, all by reference.
struct UnkClimbStep_l315a18 {
    const bool* forward;  // the climb goes from the sides' start points to their end points
    bool* done;
    bool* blocked;  // whether the cell past the last side is blocked
    bool* on_wall;
    bool* landed;
    f32* rise;  // the height climbed on the current wall
    const f32* height;
    const u32* flags;
    bool* falling;
    const CVector2D* direction;
    CRntVector<UnkClimbPoint_l315a18>* points;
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

// Appends a copy of `value`, growing the array when it is full.
inline void Append(CRntVector<UnkClimbPoint_l315a18>* points, const UnkClimbPoint_l315a18& value) {
    u32 n = points->count;
    u32 new_capacity = points->capacity;
    if (new_capacity <= n && points->step != 0)
        new_capacity = points->GrownCapacity(n);
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    points->Reserve(new_capacity);
    new (&points->data[points->count]) UnkClimbPoint_l315a18(value);
    ++points->count;
}

// Scales `v` to unit length, leaving a zero vector as it is.
static inline void NormalizeByReciprocal(CVector2D& v) {
    f32 length = Length(v);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        v.x *= inv;
        v.y *= inv;
    }
}

static inline f32 AngleBetween(const CVector2D& a, const CVector2D& b) {
    return acosf(Dot(a, b) / (Length(a) * Length(b)));
}

// The end of the side the climb comes from, and the one it goes to.
static inline const UnkVec2Result& NearPoint(const UnkNavMeshSideSegment& segment, bool forward) {
    return reinterpret_cast<const UnkVec2Result&>(forward ? segment.start : segment.end);
}
static inline const UnkVec2Result& FarPoint(const UnkNavMeshSideSegment& segment, bool forward) {
    return reinterpret_cast<const UnkVec2Result&>(forward ? segment.end : segment.start);
}

// Records whether the cell on the other side of `edge` is blocked, when there is one.
static inline void CheckNeighbour(const UnkClimbStep_l315a18* self, const UnkNavMeshCell* cell,
                                  const UnkNavMeshEdge* edge) {
    UnkNavMesh* mesh = reinterpret_cast<UnkNavMesh*>(cell->owner);
    if (mesh != nullptr && edge->field_0x2 != 0xffff)
        *self->blocked = fn_71002b007c(fn_710027a328(mesh, edge->field_0x2));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100315a18(const UnkClimbStep_l315a18* self, const UnkNavMeshCell* cell, const UnkNavMeshEdge* edge) {
    UnkNavMeshSideSegment segment = {};
    segment.field_0x10 = -1.0f;
    if (!fn_71002afea8(cell, &edge->index, &segment))
        return false;

    const CVector2D delta = *self->forward ? segment.end - segment.start : segment.start - segment.end;
    CVector2D along = delta;
    NormalizeByReciprocal(along);
    if (!(along.y >= 0.0f)) {
        *self->falling = true;
    } else if (AngleBetween(along, *self->direction) >= 0.7843982f) {  // 45 degrees, less 0.001
        *self->done = true;
        CheckNeighbour(self, cell, edge);
    } else if (fabsf(Dot(along, *self->direction)) < 0.6f) {
        *self->rise = fabsf(delta.y) + *self->rise;
        if (*self->rise > 110.0f) {
            *self->done = true;
            *self->on_wall = false;
            CheckNeighbour(self, cell, edge);
        } else if (self->points->count != 0) {
            *self->on_wall = true;
        }
    } else if (*self->on_wall) {
        // Past the top of a wall: land there when there is headroom above the side's middle.
        const CVector2D sum = *self->forward ? segment.start + segment.end : segment.end + segment.start;
        f32 reach = *self->rise * 2.0f + *self->height * 2.0f;
        const UnkVec2Result middle(sum.x * 0.5f, sum.y * 0.5f);
        const CVector2D up = {0.0f, 1.0f};
        UnkClimbSweep_l315a18 sweep(middle, UnkVec2Result(middle.x + reach * up.x, middle.y + reach * up.y));
        UnkClimbProbeResult_l315a18 result;
        if (fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&sweep),
                          reinterpret_cast<Result*>(&result), 0.0f, *self->flags, -1.0f))
            return false;
        *self->rise = 0.0f;
        const bool forward = *self->forward;
        Append(self->points, UnkClimbPoint_l315a18(*self->on_wall, NearPoint(segment, forward)));
        *self->landed = true;
        return false;
    }

    if (!*self->done && !*self->falling && !*self->on_wall)
        Append(self->points, UnkClimbPoint_l315a18(false, FarPoint(segment, *self->forward)));
    return !*self->done && !*self->falling;
}
