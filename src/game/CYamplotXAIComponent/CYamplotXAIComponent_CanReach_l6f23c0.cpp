// CYamplotXAIComponent's unit: the base check (fn_71011074b8) narrowed by a probe: when a segment from the target
// down 800 units hits something, the owner's enemy movement must follow a path (kind 1) and a side search from it
// toward the hit must hold.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/behaviortree/UnkSabotoruSearchOut_l675d54.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkChozoRobotSoldierAI_b66a2;
bool fn_71011074b8(UnkChozoRobotSoldierAI_b66a2* self);

// A counted reference released through the object's slot 0x10.
struct UnkProbeRef_l6f23c0 {
    UnkRefObject* p;

    UnkProbeRef_l6f23c0() : p(nullptr) {}
    ~UnkProbeRef_l6f23c0() {
        if (UnkRefObject* object = p) {
            if (--object->ref_count == 0)
                object->vf_0x10();
        }
    }
};

// A collision hit (0x48 bytes): two references, an id, the point, two vectors and flags.
struct UnkProbeHit_l6f23c0 {
    UnkProbeRef_l6f23c0 object;
    UnkProbeRef_l6f23c0 field_0x8;
    s32 id;
    CVector3D point;
    CVector3D field_0x20;
    CVector3D normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkProbeHit_l6f23c0()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkProbeHit_l6f23c0) == 0x48, "layout");

// The segment query's callback object: the closest hit so far and the segment's origin. The vtables
// (reached through the GOT) are the callback's and its base's.
struct UnkProbeQuery_l6f23c0 {
    void** vtable;
    UnkProbeHit_l6f23c0 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkProbeQuery_l6f23c0(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkProbeQuery_l6f23c0() { vtable = g_unk_7101a20ed8 + 2; }
};

static inline CVector2D operator*(const CVector2D& v, f32 s) { return CVector2D{v.x * s, v.y * s}; }
static inline CVector2D operator-(const CVector2D& a, const CVector2D& b) { return CVector2D{a.x - b.x, a.y - b.y}; }

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkProbeSegment_l6f23c0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkProbeSegment_l6f23c0(const CVector2D& s, const CVector2D& e) : start(s), end(e), delta(e - s) {}
};

// The movement's path state (at +0x8e8 of the movement, kind 1).
struct UnkProbePathState_l6f23c0 {
    u8 pad_0x0[0x89];
    u8 field_0x89;
    u8 pad_0x8a[2];
    CVector2D pos;  // 0x8c
    u8 pad_0x94[0x124 - 0x94];
    u8 field_0x124;
};

struct UnkProbeMovement_l6f23c0 {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x8e8 - 0x64];
    UnkProbePathState_l6f23c0 state;  // 0x8e8
};
static_assert(__builtin_offsetof(UnkProbeMovement_l6f23c0, state) == 0x8e8, "layout");

struct UnkProbeAI_l6f23c0 {
    u8 pad_0x0[0x68];
    u8 follower[0x8];  // 0x68, the path follower
};

struct UnkProbeActor_l6f23c0 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    UnkProbeAI_l6f23c0* ai;  // 0x240
};

struct UnkProbeState_l6f23c0 {
    u8 pad_0x0[0x6fc];
    u32 field_0x6fc;
};

struct UnkYamplotXAI_l6f23c0 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkProbeActor_l6f23c0* actor;  // 0x30
    u8 pad_0x38[0x14728 - 0x38];
    UnkProbeState_l6f23c0* field_0x14728;
};
static_assert(__builtin_offsetof(UnkYamplotXAI_l6f23c0, field_0x14728) == 0x14728, "layout");

// The third column of a transform: the direction it faces.
static inline CVector3D UnkAxisZ(const base::math::Matrix44& m) {
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

// The fourth column of a transform: where it is.
static inline CVector3D Translation(const base::math::Matrix44& m) { return CVector3D{m.m[3], m.m[7], m.m[11]}; }

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71006f23c0(UnkYamplotXAI_l6f23c0* self) {
    bool ok = fn_71011074b8(reinterpret_cast<UnkChozoRobotSoldierAI_b66a2*>(self));
    if (self->field_0x14728->field_0x6fc == 0 && ok) {
        UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->actor));
        const CVector2D up{0.0f, 1.0f};
        const CVector2D start{target->field_0x44, target->field_0x54};
        UnkProbeSegment_l6f23c0 segment(start, start - up * 800.0f);
        UnkProbeQuery_l6f23c0 query(Translation(self->actor->transform));
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        if (fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
            ReflectedObject* object = self->actor->movement;
            object = object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71010c74e0()) ? object : nullptr;
            UnkProbeMovement_l6f23c0* movement = reinterpret_cast<UnkProbeMovement_l6f23c0*>(object);
            if (fn_71010cc3a4(movement) != 1)
                return false;
            const UnkProbePathState_l6f23c0* state = &movement->state;
            UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(self->actor->ai->follower);
            bool flag = (state->field_0x124 != 0) ^ (state->field_0x89 != 0);
            CVector2D point = {0.0f, 0.0f};
            u32 forward;
            bool blocked;
            s32 edge_from = -1;
            s32 edge_to = -1;
            f32 distance = -1.0f;
            const CVector2D* from = &state->pos;
            UnkSabotoruSearchOut_l675d54 out;

            CVector2D to;
            fn_710007b430(&to, &query.hit.point);
            CVector2D dir;
            fn_710007b430(&dir, &movement->dir);
            const base::math::Matrix44& m = fn_710002614c(&self->actor->transform);
            CVector2D facing;
            CVector3D axis = UnkAxisZ(m);
            fn_710007b430(&facing, &axis);

            const bool found = fn_710035e8d8(
                follower, from, &to, &dir, &facing, flag, &point, &forward, 0.0f, &blocked,
                reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to), reinterpret_cast<u32*>(&distance),
                reinterpret_cast<UnkAIPathSearchOut*>(&out), std::function<void()>());
            ok &= found;
        }
    }
    return ok;
}
