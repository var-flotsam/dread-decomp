// UnkTU811 (CEmmyAIComponent's unit): looks for a place to go to along the paths from the first of the component's
// points to each of the others: the end of a floor of at least 400 units below a point of the path. Records the
// first one it finds, when the E.M.M.I. can get there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU357.h"
#include "game/malloc.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkCachedSegment2D;
extern CStrId g_unk_71726e2000 __attribute__((visibility("hidden")));

// A path's shape: a tree of parts that ends in points.
struct UnkPathShape_l544198 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* GetPoint();  // vf_0x18
    virtual bool IsPoint();               // vf_0x20
    virtual u32 GetCount();               // vf_0x28
    virtual UnkPathShape_l544198* GetChild(u32 i);  // vf_0x30
};

struct alignas(8) UnkPath_l544198 {
    u8 pad_0x0[0x8];
    bool complete;  // 0x8
    u8 pad_0x9[0x7];
    u8 shape[0x12a78];  // 0x10

    UnkPath_l544198() { fn_71002acfe4(this); }
    ~UnkPath_l544198() { fn_71002ad0dc(reinterpret_cast<UnkObject_71002ad0dc*>(this)); }
    UnkPathShape_l544198* Shape() { return reinterpret_cast<UnkPathShape_l544198*>(shape); }
};
static_assert(sizeof(UnkPath_l544198) == 0x12a88, "UnkPath_l544198 layout");

struct alignas(8) UnkQuery_l544198 {
    u8 data[0x1b8];

    UnkQuery_l544198() { fn_710028659c(Query()); }
    ~UnkQuery_l544198() { fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(this)); }
    UnkNavQuery* Query() { return reinterpret_cast<UnkNavQuery*>(this); }
};

struct UnkNavPoint_l544198 {
    f32 x;
    f32 y;
    UnkNavPoint_l544198() : x(0.0f), y(0.0f) {}
    UnkNavPoint_l544198(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkNavPoint_l544198(const UnkNavPoint_l544198& o) : x(o.x), y(o.y) {}
};

// A probe's result: the cell and side reached (none at first), points on the way and the filter.
struct UnkNavResult_l544198 {
    u16 cell;
    u8 side;
    UnkNavPoint_l544198 points[5];
    f32 field_0x2c;
    UnkNavResult_l544198() : cell(0xffff), side(0xff), field_0x2c(0.0f) {}
};

struct UnkSegment_l544198 {
    UnkNavPoint_l544198 start;
    UnkNavPoint_l544198 end;
    UnkNavPoint_l544198 delta;
    UnkSegment_l544198(const UnkNavPoint_l544198& s, const UnkNavPoint_l544198& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

// A list of points.
struct UnkPointNode_l544198 {
    CVector2D point;
    UnkPointNode_l544198* next;  // 0x8
};

struct UnkPointList_l544198 {
    u32 count;
    UnkPointNode_l544198* first;  // 0x8

    // The point at `index`, or null.
    const CVector2D* At(u32 index) const {
        if (index < count) {
            UnkPointNode_l544198* const* link = &first;
            for (u32 i = 0; i < count; ++i) {
                UnkPointNode_l544198* node = *link;
                if (i == index)
                    return &node->point;
                link = &node->next;
            }
        }
        return nullptr;
    }
};

struct UnkEmmyAI_l544198 {
    u8 pad_0x0[0x30];
    UnkActor* entity;  // 0x30
    u8 pad_0x38[0x2a048 - 0x38];
    UnkPointList_l544198 points;  // 0x2a048
    u8 pad_0x2a058[0x2a1c4 - 0x2a058];
    CVector2D vantage;  // 0x2a1c4
};
static_assert(__builtin_offsetof(UnkEmmyAI_l544198, points) == 0x2a048, "UnkEmmyAI_l544198 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l544198, vantage) == 0x2a1c4, "UnkEmmyAI_l544198 layout");

static inline UnkNavMeshManager* NavMeshManager_l544198() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline UnkManager_71726af468* AIManager_l544198() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

inline f32 DistanceSquared_l544198(const CVector2D& a, const CVector2D& b) {
    const f32 dx = a.x - b.x;
    const f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

static inline f32 LengthSquared(UnkNavMeshSideSegment& segment) {
    return fn_7100126238(reinterpret_cast<UnkCachedSegment2D*>(&segment));
}

static inline void Clear(UnkNavMeshSideSegment& segment) {
    segment.start.x = 0.0f;
    segment.start.y = 0.0f;
    segment.end.x = 0.0f;
    segment.end.y = 0.0f;
    segment.field_0x10 = -1.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100544198(UnkEmmyAI_l544198* self) {
    const CVector2D* first = self->points.At(0);
    for (u32 i = 1; i < self->points.count; ++i) {
        UnkQuery_l544198 query;
        UnkPath_l544198 path;
        fn_7100286920(query.Query(), first, 0xffff, 0xff);
        fn_7100286964(query.Query(), self->points.At(i), 0xffff, nullptr);
        if (fn_7100ebfa6c(NavMeshManager_l544198(), query.Query(), &path)) {
            for (u32 j = 0; j < path.Shape()->GetCount(); ++j) {
                UnkPathShape_l544198* part = path.Shape()->GetChild(j);
                if (!part->IsPoint())
                    continue;
                CVector2D point;
                fn_710007b430(&point, part->GetPoint());

                // The floor below the point.
                UnkSegment_l544198 down(UnkNavPoint_l544198(point.x, point.y),
                                        UnkNavPoint_l544198(point.x, point.y - 1000.0f));
                UnkNavResult_l544198 result;
                if (!fn_7100ebfa7c(NavMeshManager_l544198(), reinterpret_cast<const UnkSweep2D*>(&down),
                                   reinterpret_cast<Result*>(&result), 60.0f, 0, -1.0f))
                    continue;
                UnkNavMesh* mesh = NavMeshManager_l544198()->navmesh;
                UnkNavMeshSideSegment floor;
                Clear(floor);
                const UnkNavMeshCell* cell = fn_710027a328(mesh, result.cell);
                u8 side = result.side;
                if (!fn_71002afea8(cell, &side, &floor))
                    continue;

                // Its length, with the level sides that follow it.
                const f32 to_start = DistanceSquared_l544198(point, floor.start);
                const f32 to_end = DistanceSquared_l544198(point, floor.end);
                f32 length = LengthSquared(floor);
                while (length < 160000.0f) {
                    const u32 sides = cell->field_0x10;
                    UnkNavMeshSideSegment next;
                    Clear(next);
                    side = sides - 1 == side ? 0 : side + 1;
                    if (!fn_71002afea8(cell, &side, &next))
                        break;
                    if (fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(&next)).y > 0.9f)
                        length += LengthSquared(next);
                }
                if (length >= 160000.0f) {
                    // The place is 50 units off the nearer end.
                    const bool at_start = to_start < to_end;
                    const CVector2D& corner = at_start ? floor.start : floor.end;
                    CVector3D place = {corner.x, corner.y, 0.0f};
                    place.x -= at_start ? 50.0f : -50.0f;
                    UnkPath_l544198 way;
                    UnkQuery_l544198 way_query;
                    const CVector2D from = {self->entity->field_0x44, self->entity->field_0x54};
                    const CVector2D to = {place.x, place.y};
                    fn_7100286920(way_query.Query(), &from, 0xffff, 0xff);
                    fn_7100286964(way_query.Query(), &to, 0xffff, nullptr);
                    const bool found = fn_7100ebfa6c(NavMeshManager_l544198(), way_query.Query(), &way);
                    if (way.complete && found) {
                        self->vantage.x = to.x;
                        self->vantage.y = to.y;
                        fn_7100daa638(AIManager_l544198(), CStrId(g_unk_71726e2000), 0, place);
                        return true;
                    }
                    return false;
                }
            }
        }
    }
    return false;
}
