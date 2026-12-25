// CChozoCommanderUltimateGrabAttack's unit (tools/tu_map.py, unit 658): where the grab happens. From the
// grabbed actor's position, facing away from the target, `distance` ahead; then, when the navigation mesh
// finds the ground below the position, lifts both holds above it by the heights of the owner's and the
// player's bodies.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::Vector3;

f32 fn_7100977c88(void*, char* owner);

// A body: its vtable slot 0x2a8 gives what its height is measured from.
struct UnkGrabBody_l43f9cc {
    void** vtable;
    char* vf_0x2a8() { return reinterpret_cast<char* (*)(UnkGrabBody_l43f9cc*)>(vtable[0x2a8 / 8])(this); }
};

struct UnkGrabPlayer_l43f9cc {
    u8 pad_0x0[0x208];
    UnkGrabBody_l43f9cc* body;  // 0x208
};

// What the commander's breakable part holds: the actor it grabbed, at +0x10.
struct UnkGrabTarget_l43f9cc {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

// The commander's AI component.
struct UnkGrabAI_l43f9cc {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x15d30 - 0x38];
    u8 part[8];  // 0x15d30, a breakable part

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkGrabAI_l43f9cc*)>(vtable[0])(this);
    }
    UnkGrabTarget_l43f9cc* Target() {
        return reinterpret_cast<UnkGrabTarget_l43f9cc*>(*fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(part)));
    }
};

struct UnkUltimateGrab_l43f9cc {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

// Where the grab happens.
struct UnkGrabPoints_l43f9cc {
    bool valid;
    bool snap;
    Vector3 origin;       // 0x4
    Vector3 start;        // 0x10
    Vector3 ground;       // 0x1c
    Vector3 base;         // 0x28
    Vector3 target_hold;  // 0x34
    Vector3 back;         // 0x40
    Vector3 owner_hold;   // 0x4c
    Vector3 forward;      // 0x58
};
static_assert(__builtin_offsetof(UnkGrabPoints_l43f9cc, forward) == 0x58, "layout");

// A sweep over the navigation mesh's plane: its ends and the step from one to the other.
struct UnkGrabSweepPoint_l43f9cc {
    f32 x;
    f32 y;
};

struct UnkGrabSweep_l43f9cc {
    UnkGrabSweepPoint_l43f9cc from;
    UnkGrabSweepPoint_l43f9cc to;
    UnkGrabSweepPoint_l43f9cc step;

    // Straight down from `start`, `depth` long.
    UnkGrabSweep_l43f9cc(const Vector3& start, f32 depth)
        : from{start.x, start.y}, to{start.x, start.y - depth}, step{to.x - from.x, to.y - from.y} {}
};

// Where a sweep meets the mesh: the cell and side crossed and the points.
struct UnkGrabSweepHit_l43f9cc {
    u16 cell;
    u8 side;
    Vector3 point;  // 0x4
    f32 field_0x10[8];

    UnkGrabSweepHit_l43f9cc() : cell(0xffff), side(0xff), point(0.0f, 0.0f, 0.0f), field_0x10{} {}
};
static_assert(sizeof(UnkGrabSweepHit_l43f9cc) == 0x30, "hit");

inline Vector3 Add(Vector3 a, Vector3 b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vector3 Scale(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

static inline Vector3 Negate(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// The actor's position (the translation of its transform).
inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// The attack and the points as the caller (CChozoCommanderUltimateGrabAttack_Begin_l43f048.cpp) lays them out.
struct UnkUltimateGrab_l43f048;
struct UnkGrabPoints_l43f048;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710043f9cc(UnkUltimateGrab_l43f048* attack, UnkGrabPoints_l43f048* points, UnkNoArg, f32 distance, UnkNoArg,
                   bool) {
    UnkUltimateGrab_l43f9cc* self = reinterpret_cast<UnkUltimateGrab_l43f9cc*>(attack);
    UnkGrabPoints_l43f9cc* out = reinterpret_cast<UnkGrabPoints_l43f9cc*>(points);
    UnkGrabAI_l43f9cc* ai = static_cast<UnkGrabAI_l43f9cc*>(self->owner->field_0x240);
    if (ai && !fn_710009d50c(ai->vf_0x0(), fn_710044e708()))
        ai = nullptr;
    UnkGrabBody_l43f9cc* body = static_cast<UnkGrabBody_l43f9cc*>(self->owner->field_0x1f8);
    char* own_base = body ? body->vf_0x2a8() : nullptr;
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkGrabPlayer_l43f9cc* player = reinterpret_cast<UnkGrabPlayer_l43f9cc*>(fn_7100defcd4(g_unk_7101d47310));
    UnkGrabBody_l43f9cc* player_body = player ? player->body : nullptr;
    char* player_base = player_body ? player_body->vf_0x2a8() : nullptr;
    if (!ai || !own_base || !target || !player_base)
        return;

    f32 dir = self->owner->field_0x44 - target->field_0x44 >= 0.0f ? -1.0f : 1.0f;
    UnkGrabTarget_l43f9cc* grab = ai->Target();
    UnkActor* grabbed = grab && grab->actor ? ai->Target()->actor : ai->actor;
    const Vector3 position = Position(grabbed);
    const Vector3 forward(dir, 0.0f, 0.0f);
    const Vector3 offset = Scale(forward, distance);
    out->origin = position;
    out->start = position;
    out->base = position;
    out->target_hold = Add(offset, position);
    out->owner_hold = position;
    out->back = Negate(forward);
    out->valid = true;
    out->forward = forward;

    UnkGrabSweep_l43f9cc down(position, 10000.0f);
    UnkGrabSweepHit_l43f9cc hit;
    if (!fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&down), reinterpret_cast<Result*>(&hit),
                       60.0f, 0, -1.0f))
        return;
    out->ground = hit.point;
    out->base = hit.point;
    const Vector3 side(Sign(out->back.x) * 300.0f, 0.0f, 0.0f);
    const Vector3 own_lift = Add(side, Vector3(0.0f, fn_7100977c88(body, own_base), 0.0f));
    const Vector3 player_lift = Add(side, Vector3(0.0f, fn_7100977c88(player_body, player_base), 0.0f));
    out->owner_hold = Add(out->base, own_lift);
    out->target_hold = Add(offset, Add(out->base, player_lift));
}
