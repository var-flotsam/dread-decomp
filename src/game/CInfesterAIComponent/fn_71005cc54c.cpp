// CInfesterAIComponent's unit (tools/tu_map.py, unit 892): whether the infester can go from its own place along
// the navigation mesh's sides, one after another to one side, for a distance (or up to a point nearer than
// that) without meeting a side that faces against the way it goes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassAIComponent.h"
#include "game/UnkNavMeshCallback.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHits.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU55.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

// The point the first side's length is measured from (the movement's +0x974).
struct UnkShotLimits_l5c6b28 {
    f32 x;
    f32 y;
    UnkShotLimits_l5c6b28(const UnkShotLimits_l5c6b28& o) : x(o.x), y(o.y) {}
};

// Up to 16 hits, destroyed with the list.
struct UnkInfesterHits_l5cc54c {
    UnkNavMeshHits list;
    u8 storage[16 * sizeof(UnkNavMeshHit)];

    UnkInfesterHits_l5cc54c() { list.count = 0; }
    ~UnkInfesterHits_l5cc54c() { list.Clear(); }
};

// From src/game/UnkDirectionFilter.cpp, with the last word it has on the stack here. It starts out accepting
// every segment.
struct UnkDirectionFilter {
    s32 mode;       // 2: compare with `direction`; otherwise with the up axis
    f32 threshold;  // -1 or below accepts every segment
    Vector3 direction;
    u32 field_0x14;  // not set

    UnkDirectionFilter(s32 mode_, f32 threshold_, const Vector3& direction_)
        : mode(mode_), threshold(threshold_), direction(direction_) {}
    UnkDirectionFilter* Get() { return this; }
};

// A callback passed by value; empty when default built.
template <class Callback>
struct UnkCallbackArg_l5cc54c : Callback {
    UnkCallbackArg_l5cc54c() : Callback{} {}
    UnkCallbackArg_l5cc54c(const UnkCallbackArg_l5cc54c& other) : Callback(other) {}
};
using UnkNavSideFilter = UnkCallbackArg_l5cc54c<UnkNavMeshCallback<bool, u16, u8, void*, void*, u64, u32, u32>>;
using UnkNavSideVerdict = UnkCallbackArg_l5cc54c<UnkNavMeshCallback<s32, UnkNavMeshSideSegment*>>;

// The side nearest `point`, with the two callbacks passed by value.
static inline bool NearestSide(UnkNavMesh* mesh, const CVector2D* point, UnkDirectionFilter* direction,
                               UnkNavMeshHits* out, UnkNavSideFilter filter, UnkNavSideVerdict verdict) {
    return fn_710027b780(mesh, point, 0, 0, 0, 0, direction, out, filter, verdict);
}

struct UnkInfesterAISlot_l5cc54c {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkInfesterOwner_l5cc54c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x240 - 0x78];
    UnkInfesterAISlot_l5cc54c* ai;  // 0x240
};

// The AI component, as this file reads it.
struct UnkInfesterAI_l5c6b28 {
    u8 pad_0x0[0x30];
    UnkInfesterOwner_l5cc54c* owner;  // 0x30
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

// The object when it is of the class, else null.
static inline ReflectedObject* CastTo(ReflectedObject* object, const base::reflection::CClass* (*get_class)()) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), get_class()) ? object : nullptr;
}

static inline const CVector2D& Vertex(UnkNavMesh* mesh, u16 index) {
    return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
}

bool fn_71005cc54c(UnkInfesterAI_l5c6b28* self, bool forward, UnkShotLimits_l5c6b28 from, f32 distance) {
    UnkNavMeshManager* manager = NavMeshManager();
    CVector2D pos = {};
    {
        const base::math::Matrix44& transform = self->owner->transform;
        Vector3 place(transform.m[3], transform.m[7], transform.m[11]);
        fn_710007b444(&pos, reinterpret_cast<const UnkVec3*>(&place));
    }
    // The owner's up axis in the plane, which nothing reads.
    CVector2D up;
    {
        const base::math::Matrix44& rotation = fn_710002614c(&self->owner->transform);
        Vector3 axis(rotation.m[1], rotation.m[5], rotation.m[9]);
        fn_710007b430(&up, reinterpret_cast<const CVector3D*>(&axis));
    }

    // The side nearest the owner.
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    const u16 start_cell = CNavMesh_FindCellIndexAtPoint(mesh, &pos, 0);
    UnkInfesterHits_l5cc54c hits;
    if (!NearestSide(mesh, &pos, UnkDirectionFilter(0, -1.0f, Vector3(0.0f, 1.0f, 0.0f)).Get(), &hits.list,
                     UnkNavSideFilter(), UnkNavSideVerdict()))
        return false;
    u8 side = hits.list.At(0).side;

    f32 x = from.x;
    f32 y = from.y;
    u16 cell = start_cell;
    while (distance > 0.0f) {
        if (start_cell == 0xffff)
            return false;
        UnkNavMeshSidePair ends = fn_71002afe60(fn_710027a33c(manager->navmesh, cell), &side);
        UnkSegment2D edge(Vertex(manager->navmesh, ends.a), Vertex(manager->navmesh, ends.b));
        const CVector2D& far_end = forward ? edge.end : edge.start;
        f32 length = base::math::Length(CVector2D{far_end.x - x, far_end.y - y});
        if (length >= distance)
            break;

        // On to the next side.
        u32 flags = fn_7100413fd0(
            reinterpret_cast<UnkSource_7100286798*>(CastTo(self->owner->ai->component, fn_7100408b2c)));
        u8 next_side;
        u16 next_cell;
        if (fn_710027c460(manager->navmesh, cell, side, forward,
                          &static_cast<const CVector2D&>(CVector2D{100.0f, 100.0f}), flags, &next_cell, &next_side)) {
            side = next_side;
            cell = next_cell;
            UnkNavMeshSidePair next_ends = fn_71002afe60(fn_710027a33c(manager->navmesh, cell), &side);
            UnkSegment2D next(Vertex(manager->navmesh, next_ends.a), Vertex(manager->navmesh, next_ends.b));
            CVector2D along = next.end - next.start;
            const CVector2D& near_end = forward ? next.start : next.end;
            x = near_end.x;
            y = near_end.y;
            f32 along_length = base::math::Length(along);
            if (along_length != 0.0f) {
                f32 inv = 1.0f / along_length;
                along.x *= inv;
                along.y *= inv;
            }
            UnkVec2Result normal = fn_7100125e78(&edge);
            auto tmp = -along.x;
            auto tmp2 = along.y;
            auto tmp3 = -normal.x;
            f32 turn = tmp2 * normal.y - -tmp * tmp3;
            bool faces_back = forward ? turn > 0.0f : turn < 0.0f;
            if (faces_back)
                return false;
        }
        distance -= length;
    }
    return true;
}
