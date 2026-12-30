// Translation unit 2702 of data/tu_map.csv (0x71010f41a0-0x71011173fc), named after the
// CAIComponent reflection data it registers: an AI component's path request toward its target
// (fn_7101103080).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>
#include <math.h>
#include <new>

#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAIComponent_CAIComponent.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkAIReach.h"
#include "game/UnkActor.h"
#include "game/UnkNavCallbackCopy.h"
#include "game/UnkNavComponentVtbl.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshHits.h"
#include "game/UnkNavMeshHits16.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkNavQuery.h"
#include "game/UnkTU1130.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU357.h"
#include "game/UnkTU362.h"
#include "game/behaviortree/CGoToPointAction.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

static inline UnkNavMeshManager* UnkNavManager() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

// A side of a cell.
struct UnkCellSide_l103080 {
    u16 cell;
    u8 side;

    UnkCellSide_l103080() {}  // set by whoever makes one
};

// A side of the path and a position with it (0x14 bytes): the request's three candidates.
struct UnkAIPathCandidate {
    UnkCellSide_l103080 at;
    CVector2D point;
    CVector2D pos;

    UnkAIPathCandidate() {
        fn_7100287598(reinterpret_cast<UnkNavMeshHit*>(this));
        pos.x = 0.0f;
        pos.y = 0.0f;
    }
    ~UnkAIPathCandidate() { fn_710028760c(reinterpret_cast<UnkElem_7100286624*>(this)); }
    void Reset() {
        at.cell = 0xffff;
        at.side = 0xff;
        point.x = 0.0f;
        point.y = 0.0f;
        pos.x = 0.0f;
        pos.y = 0.0f;
    }
    bool IsValid() const { return (s16)at.cell != -1 && at.side != 0xff; }
    const UnkNavMeshHit& Hit() const { return *reinterpret_cast<const UnkNavMeshHit*>(this); }
};
static_assert(sizeof(UnkAIPathCandidate) == 0x14, "UnkAIPathCandidate placeholder layout");

struct UnkAIPathCandidates {
    UnkAIPathCandidate c[3];
};

// Where the request ends up, for the caller: the point and whether it is set.
struct UnkAIPathPoint_CAIComponent {
    f32 x, y;
    bool set;
};

struct UnkAIPathFlags {
    u8 pad_0x0[0x22c];
    bool enabled;
};

// The target actor's tracked entry (its +0x1f8): the side it was last on (vf_0x2d8).
struct UnkAITracked;
struct UnkAITrackedVtbl {
    u8 pad_0x0[0x2d8];
    UnkNavMeshHit (*vf_0x2d8)(UnkAITracked* self);
};
struct UnkAITracked {
    UnkAITrackedVtbl* vtable;
};

struct UnkAIComponentVtbl {
    u8 pad_0x0[0x7a8];
    bool (*vf_0x7a8)(UnkAIComponent_CAIComponent* self, UnkAIPathCandidates* candidates);
    s32 (*vf_0x7b0)(UnkAIComponent_CAIComponent* self, UnkAIPathCandidates* candidates, UnkAIPathPoint_CAIComponent* point);
};

struct UnkStruct_7100286798;  // the query as src/game_lo/fn_7100286798.cpp names it
struct UnkActor_7100286798;
struct UnkStruct_7100286624;  // the query as src/game_lo/fn_7100286624.cpp names it

bool fn_7101109e8c(UnkAIComponent_CAIComponent* self, UnkNavMeshHit* side);

struct UnkPathCallbacks_l103080;  // an AI component, as the context of its callbacks

// Points a callback at `function`, called with `context`.
template <class F>
static inline void Bind_l103080(UnkNavCallback& callback, UnkPathCallbacks_l103080* context, F* function) {
    callback.ctx = context;
    reinterpret_cast<F*&>(callback.fn) = function;
}

// The navigation query this function fills (0x1b8 bytes), its callbacks as plain pairs.
struct UnkCallbackQuery_l103080 {
    UnkNavCallback field_0x0;
    UnkNavCallback filter;      // 0x10
    UnkNavCallback field_0x20;
    UnkNavCallback field_0x30;
    UnkNavCallback verdict;     // 0x40
    u8 pad_0x50[0x168];
};
static_assert(sizeof(UnkCallbackQuery_l103080) == sizeof(UnkNavQuery), "UnkCallbackQuery_l103080 layout");

// Filters the query through the AI component; without one the query has no callbacks.
static inline void BindFilters_l103080(UnkCallbackQuery_l103080& query, UnkPathCallbacks_l103080* component) {
    void* visit;
    void* accept;
    if (component) {
        Bind_l103080(query.field_0x0, component, &fn_7100708034);
        Bind_l103080(query.filter, component, &fn_71003809ec);
        Bind_l103080(query.verdict, component, &fn_71003809f8);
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

static inline CVector3D UnkTranslation(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

// The matrix's third axis.
static inline CVector3D AxisZ_l103080(const base::math::Matrix44& m) {
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

// Whether the path has a segment: its points less the one that starts none, unless it is closed.
static inline bool HasSegments_l103080(const UnkAIPathFollower& path) {
    const bool open = path.flag == 0;
    return path.count != (u32)((path.count != 0) & open);
}

// Plans a path from the owner to its target into `path`: the target's side (or the last side
// remembered when the flags at +0x1610 ask for it and the target is tracked), the three candidate
// sides the component picks (vf_0x7a8, vf_0x7b0; one is moved onto the target's tracked side when
// the second side search reaches it within half its reach), copied to `candidates` when given, and
// the chosen one's position to `point`. False without a target or a side for it.
bool fn_7101103080(UnkAIComponent_CAIComponent* self, void* path, UnkAIPathPoint_CAIComponent* point, UnkAIPathCandidates* candidates) {
    if (candidates)
        for (UnkAIPathCandidate& c : candidates->c)
            c.Reset();
    UnkActor* target = fn_7100d7c990(self->field_0x30);
    if (!target)
        return false;
    UnkNavMeshHits16 hits;
    CVector3D pos = UnkTranslation(target);
    UnkNavMeshHit side;
    bool result = false;
    if (fn_7101109e8c(self, &side)) {
        UnkCallbackQuery_l103080 query;
        UnkNavQuery* q = reinterpret_cast<UnkNavQuery*>(&query);
        fn_710028659c(q);
        InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                      reinterpret_cast<UnkActor_7100286798*>(self->field_0x30));
        fn_7100286920(q, &side.point, side.cell, side.side);
        BindFilters_l103080(query, static_cast<UnkPathCallbacks_l103080*>(self->field_0x30->field_0x240));
        u16 cell;
        UnkAIPathFlags* flags = self->field_0x1610;
        if (flags && flags->enabled && fn_7100979ef0(target->field_0x1f8)) {
            const UnkNavMeshHit& last = self->field_0x1600;
            hits.hits.Push(last);
            cell = last.cell;
            pos.x = last.point.x;
            pos.y = last.point.y;
            pos.z = 0.0f;
        } else {
            UnkAIPathCandidates c;
            if (self->vtable->vf_0x7a8(self, &c)) {
                CVector2D from;
                fn_710007b430(&from, &static_cast<const CVector3D&>(UnkTranslation(self->field_0x30)));
                CVector2D dir;
                fn_710007b430(&dir, &static_cast<const CVector3D&>(AxisZ_l103080(
                                        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->field_0x30->field_0x38)))));
                if (c.c[0].IsValid() && c.c[2].IsValid() && HasSegments_l103080(self->field_0x68) &&
                    self->field_0x30->field_0x1f8) {
                    CVector2D point_b, point_a;
                    u32 out7_b, out7_a;
                    bool blocked_b, blocked_a;
                    f32 a_b, b_b, a_a, b_a;
                    u32 c_b, c_a;
                    point_a.x = point_a.y = 0.0f;
                    point_b.x = point_b.y = 0.0f;
                    UnkAIPathSearchOut out_b, out_a;
                    fn_710035e8d8(&self->field_0x68, &from, &c.c[2].point, &dir, &dir, false, &point_b, &out7_b,
                                  0.0f, &blocked_b, &a_b, &b_b, &c_b, &out_b, std::function<void()>());
                    fn_710035e8d8(&self->field_0x68, &from, &c.c[0].point, &dir, &dir, false, &point_a, &out7_a,
                                  0.0f, &blocked_a, &a_a, &b_a, &c_a, &out_a, std::function<void()>());
                    if (!blocked_b && blocked_a) {
                        UnkAIReach reach =
                            self->field_0x30->field_0x1f8 ? fn_7100977b90(target->field_0x1f8) : UnkAIReach();
                        f32 dx = c.c[0].point.x - point_a.x;
                        f32 dy = c.c[0].point.y - point_a.y;
                        if (sqrtf(dx * dx + dy * dy) <= reach.radius * 0.5f) {
                            {
                                UnkAITracked* tracked = static_cast<UnkAITracked*>(self->field_0x30->field_0x1f8);
                                UnkNavMeshHit h = tracked->vtable->vf_0x2d8(tracked);
                                c.c[0].at.cell = h.cell;
                                c.c[0].at.side = h.side;
                                c.c[0].point.x = h.point.x;
                                c.c[0].point.y = h.point.y;
                            }
                            CVector2D p;
                            fn_710007b430(&p, &static_cast<const CVector3D&>(UnkTranslation(self->field_0x30)));
                            c.c[0].pos.x = p.x;
                            c.c[0].pos.y = p.y;
                        }
                    }
                }
                s32 which = self->vtable->vf_0x7b0(self, &c, point);
                if (candidates) {
                    for (u32 i = 0; i < 3; ++i) {
                        candidates->c[i].at = c.c[i].at;
                        candidates->c[i].point.x = c.c[i].point.x;
                        candidates->c[i].point.y = c.c[i].point.y;
                        candidates->c[i].pos.x = c.c[i].pos.x;
                        candidates->c[i].pos.y = c.c[i].pos.y;
                    }
                }
                switch (which) {
                case 0:
                    hits.hits.Push(c.c[0].Hit());
                    cell = c.c[0].at.cell;
                    pos.x = c.c[0].pos.x;
                    pos.y = c.c[0].pos.y;
                    pos.z = 0.0f;
                    break;
                case 1:
                    hits.hits.Push(c.c[1].Hit());
                    cell = c.c[1].at.cell;
                    pos.x = c.c[1].pos.x;
                    pos.y = c.c[1].pos.y;
                    pos.z = 0.0f;
                    break;
                case 2:
                    hits.hits.Push(c.c[2].Hit());
                    cell = c.c[2].at.cell;
                    pos.x = c.c[2].pos.x;
                    pos.y = c.c[2].pos.y;
                    pos.z = 0.0f;
                    break;
                default:
                    cell = 0xffff;
                    break;
                }
            } else {
                cell = 0xffff;
            }
        }
        if (point) {
            CVector2D p;
            fn_710007b430(&p, &pos);
            point->x = p.x;
            point->y = p.y;
            point->set = true;
        }
        CVector2D start;
        fn_710007b430(&start, &pos);
        fn_7100286964(q, &start, cell, &hits.hits);
        result = fn_7100ebfa6c(UnkNavManager(), q, path);
        fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(&query));
    }
    return result;
}
