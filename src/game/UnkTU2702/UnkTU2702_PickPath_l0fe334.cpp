// Unit 2702: picks, among the component's candidate routes, the one whose nav mesh path from the owner to
// the route's nearest point is the shortest, and makes it the current one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>

#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshHits.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU357.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A route's geometry: a tree of parts that ends in points.
struct UnkRouteShape_l0fe334 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* GetPoint();  // vf_0x18
    virtual void vf_0x20();
    virtual u32 GetCount();                          // vf_0x28
    virtual UnkRouteShape_l0fe334* GetChild(u32 i);  // vf_0x30
};

struct UnkRouteHolder_l0fe334 {
    u8 pad_0x0[0x30];
    UnkRouteShape_l0fe334 shape;  // 0x30
};

struct UnkRouteLink_l0fe334 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkRoute_l0fe334 {
    u8 pad_0x0[0x8];
    ErasedValueVector values;  // 0x8
    s32 state;                 // 0x30
    base::CountedRef ref;      // 0x38
    u32 field_0x40;
};
static_assert(sizeof(UnkRoute_l0fe334) == 0x48, "layout");

struct UnkRouteAI_l0fe334 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1358 - 0x38];
    ErasedValueVector values;  // 0x1358
    s32 state;                 // 0x1380
    base::CountedRef ref;      // 0x1388
    UnkRoute_l0fe334* routes;  // 0x1390
    u32 route_count;           // 0x1398
    u8 pad_0x139c[0x13b8 - 0x139c];
    u32 field_0x13b8;
};
static_assert(__builtin_offsetof(UnkRouteAI_l0fe334, field_0x13b8) == 0x13b8, "layout");

struct alignas(8) UnkRoutePath_l0fe334 {
    u8 data[0x12a88];

    UnkRoutePath_l0fe334() { fn_71002acfe4(this); }
    ~UnkRoutePath_l0fe334() { fn_71002ad0dc(reinterpret_cast<UnkObject_71002ad0dc*>(this)); }
};

struct alignas(8) UnkRouteQuery_l0fe334 {
    u8 data[0x1b8];

    UnkRouteQuery_l0fe334() { fn_710028659c(reinterpret_cast<UnkNavQuery*>(this)); }
    ~UnkRouteQuery_l0fe334() { fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(this)); }
};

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

// The geometry of the actor the route refers to, when there is one.
static inline UnkRouteShape_l0fe334* Shape(const UnkRoute_l0fe334& route) {
    UnkRouteLink_l0fe334* link = reinterpret_cast<UnkRouteLink_l0fe334*>(route.ref.ptr);
    if (!link || !link->actor)
        return nullptr;
    UnkRouteHolder_l0fe334* holder = reinterpret_cast<UnkRouteHolder_l0fe334*>(fn_7100382150(link->actor));
    return holder ? &holder->shape : nullptr;
}

void fn_71010fe334(UnkRouteAI_l0fe334* self) {
    if (self->route_count < 2)
        return;
    f32 shortest = FLT_MAX;
    UnkRoute_l0fe334* picked = nullptr;
    UnkRoute_l0fe334* end = self->routes + self->route_count;
    for (UnkRoute_l0fe334* route = self->routes; route != end; ++route) {
        if (route->state == 1) {
            {
                UnkRefPtr found = fn_710023b580(&route->values);
                fn_7100234f78(&route->ref, reinterpret_cast<const base::CountedRef*>(&found));
            }
            route->state = 2;
        }
        UnkRouteShape_l0fe334* shape = Shape(*route);
        CVector2D from;
        fn_710007b430(&from, &static_cast<const CVector3D&>(Translation(self->owner)));
        if (!shape)
            continue;
        CVector2D nearest;
        fn_710007b430(&nearest, shape->GetChild(0)->GetChild(0)->GetPoint());
        f32 nearest_sq = FLT_MAX;
        for (u32 i = 0; i < shape->GetChild(0)->GetCount(); ++i) {
            CVector2D point;
            fn_710007b430(&point, shape->GetChild(0)->GetChild(i)->GetPoint());
            const f32 dx = from.x - point.x;
            const f32 dy = from.y - point.y;
            const f32 distance_sq = dx * dx + dy * dy;
            if (distance_sq < nearest_sq) {
                nearest_sq = distance_sq;
                nearest.x = point.x;
                nearest.y = point.y;
            }
        }
        UnkRoutePath_l0fe334 path;
        UnkRouteQuery_l0fe334 query;
        UnkNavQuery* q = reinterpret_cast<UnkNavQuery*>(&query);
        fn_7100286920(q, &from, 0xffff, 0xff);
        fn_7100286964(q, &nearest, 0xffff, nullptr);
        InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                              reinterpret_cast<UnkActor_7100286798*>(self->owner));
        if (fn_7100ebfa6c(UnkNavManager(), q, &path)) {
            const f32 length = fn_71002aca24(path.data + 0x10);
            if (length < shortest) {
                shortest = length;
                picked = route;
            }
        }
    }
    if (picked) {
        const base::CountedRef& source = picked->ref;
        fn_7100234f78(&self->ref, &source);
        self->state = picked->state;
        fn_710023b29c(&self->values, &picked->values);
        self->field_0x13b8 = picked->field_0x40;
    }
}
