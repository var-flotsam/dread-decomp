// CChozoRobotSoldierAIComponent unit: asks the navigation manager for a path from an actor's
// position to a side of the nav mesh, filtered through the owner's AI component callbacks.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "game/UnkNavCallback.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshHits.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU357.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNavPathCandidate;

bool fn_7100ebfa6c(UnkNavMeshManager* self, UnkNavQuery* query, void* path);
bool fn_71003809ec(void* ctx, u16 cell, u8 side, void* a3, void* a4, u64 a5, u32 a6, u32 a7);
void fn_7100380a04();
bool fn_7100380a10(void* ctx, UnkNavPathCandidate* candidate, u16 cell);
void fn_71003809f8();

// The navigation query this function fills (0x1b8 bytes).
struct UnkSoldierNavQuery {
    UnkNavCallback field_0x0;
    UnkNavCallback filter;
    UnkNavCallback field_0x20;
    UnkNavCallback field_0x30;
    UnkNavCallback verdict;
    u8 pad_0x50[0x168];
};
static_assert(sizeof(UnkSoldierNavQuery) == 0x1b8, "UnkSoldierNavQuery placeholder layout");

// The sides the query starts from (up to 16).
struct UnkSoldierNavHits {
    UnkNavMeshHits hits;
    u8 items[0xc4];

    UnkSoldierNavHits() { hits.count = 0; }
    ~UnkSoldierNavHits() { hits.Clear(); }
};

struct UnkSoldierAI {
    u8 pad_0x0[0x30];
    UnkActor* owner;
};

struct UnkSoldierAIRef {
    UnkSoldierAI* ai;
};

static inline void UnkBind(UnkNavCallback* cb, void* obj, void (*fn)()) {
    cb->ctx = obj;
    cb->fn = obj ? reinterpret_cast<void*>(fn) : nullptr;
}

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

bool fn_710047494c(UnkSoldierAIRef* self, UnkActor* from, const UnkNavMeshHit* goal, u32* found, void* path) {
    UnkSoldierAI* ai = self->ai;
    *found = 0;
    if (!from)
        return false;
    CVector2D start;
    fn_710007b430(&start, &static_cast<const CVector3D&>(Translation(from)));
    UnkSoldierNavQuery query;
    UnkNavQuery* q = reinterpret_cast<UnkNavQuery*>(&query);
    fn_710028659c(q);
    InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                          reinterpret_cast<UnkActor_7100286798*>(ai->owner));
    fn_7100286920(q, &goal->point, goal->cell, goal->side);
    {
        void* component = ai->owner->field_0x240;
        UnkBind(&query.filter, component, reinterpret_cast<void (*)()>(&fn_71003809ec));
        UnkBind(&query.verdict, component, &fn_71003809f8);
    }
    {
        void* component = ai->owner->field_0x240;
        UnkBind(&query.field_0x20, component, &fn_7100380a04);
        UnkBind(&query.field_0x30, component, reinterpret_cast<void (*)()>(&fn_7100380a10));
    }
    {
        UnkSoldierNavHits hits;
        fn_7100286964(q, &start, 0xffff, &hits.hits);
        if (fn_7100ebfa6c(UnkNavManager(), q, path))
            *found = 1;
    }
    fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(&query));
    return *found != 0;
}
