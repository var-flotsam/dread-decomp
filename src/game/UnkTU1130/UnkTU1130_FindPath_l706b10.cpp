// Unit 1130: plans a navigation path for an actor to its goal, starting from the cell the actor stands on
// (or the floor found below it), and retries or reports when no path is found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkNavCallback.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshHits.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkPath442.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU1130.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU357.h"
#include "game/UnkTU55.h"
#include "game/behaviortree/CGoToPointAction.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkVec2fR;
void fn_710007b458(UnkVec2fR* v);

// A 2D point that starts at zero and is copied by components.
struct UnkPlanPoint : CVector2D {
    UnkPlanPoint() {
        x = 0.0f;
        y = 0.0f;
    }
    UnkPlanPoint(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    UnkPlanPoint(const UnkPlanPoint& other) {
        x = other.x;
        y = other.y;
    }
};

struct UnkPlanComponent;
struct UnkPlanComponentVtbl {
    void* pad_0x0[0x6d0 / 8];
    bool (*CanRetry)(UnkPlanComponent* self);
};
struct UnkPlanComponent {
    UnkPlanComponentVtbl* vtable;
    u8 pad_0x8[0x60];
    u8 field_0x68[0x8];
};

// Whether the component lets the planner try a second time.
static inline bool MayRetry_l706b10(UnkPlanComponent* component) {
    return component && component->vtable->CanRetry(component);
}

// The navigation query this function fills (0x1b8 bytes).
struct UnkPlanNavQuery {
    UnkNavCallback field_0x0;
    UnkNavCallback filter;
    UnkNavCallback field_0x20;
    UnkNavCallback field_0x30;
    UnkNavCallback verdict;
    u8 pad_0x50[0x10];
    u32 field_0x60;
    u8 pad_0x64[0x14c];
    bool retry;
    u8 pad_0x1b1[0x7];
};
static_assert(__builtin_offsetof(UnkPlanNavQuery, retry) == 0x1b0, "UnkPlanNavQuery placeholder layout");
static_assert(sizeof(UnkPlanNavQuery) == 0x1b8, "UnkPlanNavQuery placeholder layout");

// The sides the query starts from (up to 16).
struct UnkPlanNavHits {
    UnkNavMeshHits hits;
    u8 items[0xc4];

    UnkPlanNavHits() { hits.count = 0; }
    ~UnkPlanNavHits() { hits.Clear(); }
};

// What the floor probe below the actor reports.
struct UnkPlanProbePoint {
    f32 x, y;
    UnkPlanProbePoint(f32 x, f32 y) : x(x), y(y) {}
};

struct UnkPlanProbeResult {
    u16 cell;
    u8 side;
    UnkPlanProbePoint points[5];
    f32 field_0x2c;
    UnkPlanProbeResult()
        : cell(0xffff), side(0xff), points{{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}},
          field_0x2c(0.0f) {}
};

// The entry a path segment names: a cell and a side.
struct UnkPlanSegmentEntry {
    u16 cell;
    u8 side;
};

struct UnkPlanMover;
struct UnkPlanMoverVtbl {
    void* pad_0x0[0x280 / 8];
    base::math::Vector3 (*GetDown)(UnkPlanMover* self);
};
struct UnkPlanMover {
    UnkPlanMoverVtbl* vtable;
    u8 pad_0x8[0x96c];
    f32 field_0x974;
    f32 field_0x978;
    u8 pad_0x97c[0x8];
    u32 field_0x984;
};

struct UnkPlanHitSource;
struct UnkPlanHitSourceVtbl {
    void* pad_0x0[0x88 / 8];
    void (*CollectHits)(UnkPlanHitSource* self, u32 flags, UnkNavMeshHits* hits);
};
struct UnkPlanHitSource {
    UnkPlanHitSourceVtbl* vtable;
};

// The request's state and who to tell when it fails.
struct UnkPlanRequest {
    s32 state;
    u8 pad_0x4[0x14];
    struct {
        void* context;                             // 0x18
        void (*function)(void* ctx, UnkActor* owner);  // 0x20

        void Call(UnkActor* owner) const { function(context, owner); }
    } on_fail;
};

struct UnkPathPlanner {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    UnkPlanHitSource* source;
    CVector3D goal;
    u8 pad_0x24[0xc];
    u8 field_0x30[0x8];
    bool field_0x38;
    u8 pad_0x39[0x12a7f];
    u8 path[0x8];
    bool field_0x12ac0;
    u8 pad_0x12ac1[0x12a7f];
    u8 previousPath[0x8];
    u8 pad_0x25548[0x12a80];
    UnkPlanRequest request;  // 0x37fc8
};
static_assert(__builtin_offsetof(UnkPathPlanner, path) == 0x12ab8, "UnkPathPlanner placeholder layout");
static_assert(__builtin_offsetof(UnkPathPlanner, previousPath) == 0x25540, "UnkPathPlanner placeholder layout");
static_assert(__builtin_offsetof(UnkPathPlanner, request) == 0x37fc8, "UnkPathPlanner placeholder layout");

static inline UnkNavMeshManager* UnkNavManager() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

static inline CVector3D Translation(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

// Points a callback at `function`, called with `context`.
template <class T, class F>
static inline void Bind_l706b10(UnkNavCallback& callback, T* context, F* function) {
    callback.ctx = context;
    reinterpret_cast<F*&>(callback.fn) = function;
}

// Filters the query through the owner's AI component; without one the query has no callbacks.
static inline void BindFilters(UnkPlanNavQuery& query, UnkPlanComponent* component) {
    void* visit;
    void* accept;
    if (component) {
        Bind_l706b10(query.field_0x0, component, &fn_7100708034);
        Bind_l706b10(query.filter, component, &fn_71003809ec);
        Bind_l706b10(query.verdict, component, &fn_71003809f8);
        query.field_0x20.ctx = component;
        visit = reinterpret_cast<void*>(&fn_7100380a04);
        accept = reinterpret_cast<void*>(&fn_7100380a10);
    } else {
        query.field_0x0.ctx = nullptr;
        query.field_0x0.fn = nullptr;
        query.filter.ctx = nullptr;
        query.filter.fn = nullptr;
        query.verdict.ctx = nullptr;
        query.verdict.fn = nullptr;
        query.field_0x20.ctx = nullptr;
        visit = nullptr;
        accept = nullptr;
    }
    query.field_0x20.fn = visit;
    query.field_0x30.ctx = component;
    query.field_0x30.fn = accept;
}

// Plans once more, using up the query's second try.
static inline bool PlanAgain_l706b10(UnkPlanNavQuery& query, u8* path) {
    query.retry = false;
    return fn_7100ebfa6c(UnkNavManager(), reinterpret_cast<UnkNavQuery*>(&query), path);
}

void fn_7100706b10(UnkPathPlanner* self, bool snap) {
    UnkPlanNavQuery query;
    UnkNavQuery* q = reinterpret_cast<UnkNavQuery*>(&query);
    UnkPlanRequest& request = self->request;
    request.state = -1;
    u8* path = self->path;
    if (self->field_0x12ac0)
        fn_71002ad420(self->previousPath, path);
    fn_71002adc8c(path);
    if (self->field_0x38) {
        fn_71002ad420(path, self->field_0x30);
        return;
    }

    UnkPlanMover* mover = static_cast<UnkPlanMover*>(self->owner->field_0x218);
    fn_710028659c(q);
    UnkPlanPoint point;
    UnkPlanComponent* component = static_cast<UnkPlanComponent*>(self->owner->field_0x240);
    query.retry = MayRetry_l706b10(component);

    const bool on_segment = mover && fn_71010cc3a4(mover) == 1;
    const bool in_place = mover && fn_71010cc3a4(mover) == 3;
    if (on_segment) {
        UnkPlanComponent* ai = static_cast<UnkPlanComponent*>(self->owner->field_0x240);
        const UnkPlanSegmentEntry* entry = reinterpret_cast<const UnkPlanSegmentEntry*>(
            GetPathSegmentEntryOrFallback(reinterpret_cast<const UnkPath442*>(ai->field_0x68), mover->field_0x984));
        const u16 cell = entry->cell;
        const u8 side = entry->side;
        point.x = mover->field_0x974;
        point.y = mover->field_0x978;
        if (snap)
            fn_710007b458(reinterpret_cast<UnkVec2fR*>(&point));
        InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                              reinterpret_cast<UnkActor_7100286798*>(self->owner));
        fn_7100286920(q, &static_cast<const CVector2D&>(UnkPlanPoint(point)), cell, side);
        BindFilters(query, static_cast<UnkPlanComponent*>(self->owner->field_0x240));
        UnkPlanNavHits hits;
        self->source->vtable->CollectHits(self->source, query.field_0x60, &hits.hits);
        CVector2D start;
        fn_710007b430(&start, &self->goal);
        fn_7100286964(q, &start, 0xffff, &hits.hits);
    } else if (in_place) {
        fn_710007b444(&point, reinterpret_cast<const UnkVec3*>(&static_cast<const CVector3D&>(Translation(self->owner))));
        if (snap)
            fn_710007b458(reinterpret_cast<UnkVec2fR*>(&point));
        CVector2D from;
        fn_710007b430(&from, &static_cast<const CVector3D&>(Translation(self->owner)));
        CVector2D start;
        fn_710007b430(&start, &self->goal);
        fn_7100286920(q, &from, 0xffff, 0xff);
        fn_7100286964(q, &start, 0xffff, nullptr);
        InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                              reinterpret_cast<UnkActor_7100286798*>(self->owner));
    } else {
        UnkNavMeshManager* manager = UnkNavManager();
        CVector2D pos;
        fn_710007b430(&pos, &static_cast<const CVector3D&>(Translation(self->owner)));
        f32 dx, dy;
        if (UnkPlanMover* down = static_cast<UnkPlanMover*>(self->owner->field_0x218)) {
            base::math::Vector3 v = down->vtable->GetDown(down);
            CVector2D dir;
            fn_710007b430(&dir, reinterpret_cast<const CVector3D*>(&v));
            dx = dir.x * 10000.0f;
            dy = dir.y * 10000.0f;
        } else {
            dx = 0.0f;
            dy = -10000.0f;
        }
        UnkSweep2D sweep;
        const f32 x = pos.x;
        const f32 y = pos.y;
        sweep.start.x = x;
        sweep.start.y = y;
        sweep.end.x = x - dx;
        sweep.end.y = y - dy;
        sweep.delta.x = sweep.end.x - x;
        sweep.delta.y = sweep.end.y - y;
        const f32 width = self->owner->field_0x218 && fn_7100979ef0(self->owner->field_0x218) ? 45.0f : 60.0f;
        UnkPlanProbeResult result;
        fn_7100ebfa7c(manager, &sweep, reinterpret_cast<Result*>(&result), width, 0, -1.0f);
        u16 cell = result.cell;
        u8 side = result.side;
        fn_710007b444(&point, reinterpret_cast<const UnkVec3*>(&result.points[0]));
        if (snap)
            fn_710007b458(reinterpret_cast<UnkVec2fR*>(&point));
        InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                              reinterpret_cast<UnkActor_7100286798*>(self->owner));
        fn_7100286920(q, &static_cast<const CVector2D&>(UnkPlanPoint(point)), cell, side);
        BindFilters(query, static_cast<UnkPlanComponent*>(self->owner->field_0x240));
        UnkPlanNavHits hits;
        self->source->vtable->CollectHits(self->source, query.field_0x60, &hits.hits);
        CVector2D start;
        fn_710007b430(&start, &self->goal);
        fn_7100286964(q, &start, 0xffff, &hits.hits);
    }

    if (!fn_7100ebfa6c(UnkNavManager(), q, path) && !(query.retry && PlanAgain_l706b10(query, path))) {
        if (request.on_fail.function)
            request.on_fail.Call(self->owner);
        else
            UnkNavManager();
    }
    fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(&query));
}
