// build-flags: debug-info
// behaviortree::CPoisonFlyChasePlayerAction's unit: sends the owner's navigation towards the place it keeps beside
// its AI's target. The place is taken from the registry's path: some way along it, up to its first sharp turn, and
// moved a random way aside when that is far enough from the target; close by or without a path, the AI is told
// instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCharClassPoisonFlyAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkOffsetVec_b65a4.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU55.h"
#include "game/UnkTU958.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkPoisonFlyChase_b57a4;

extern void* g_unk_7101a25b60[];

// The two ways the fly can face.
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a374;
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a380;

struct UnkChaseTunable_l634174 : UnkTunable {
    u8 pad_0x8[0x1c];
    f32 reach;       // 0x24: how far along the path the fly goes
    f32 spread;      // 0x28: how far aside at most
    u8 pad_0x2c[0x4];
    f32 speed;  // 0x30
    u8 pad_0x34[0x20];
    f32 near_distance;  // 0x54
};

struct UnkChaseAI_l634174 {
    u8 pad_0x0[0x1500];
    CVector3D target;  // 0x1500
};

struct UnkChaseOwner_l634174 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x218 - 0x68];
    void* movement;  // 0x218
    u8 pad_0x220[0x240 - 0x220];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298

    CVector3D Pos() const { return CVector3D{x, y, z}; }
};

struct UnkChasePathPoint_l634174 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const Vector3* Position();  // 0x18
};

struct UnkChasePath_l634174 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 Count();  // 0x28
    virtual UnkChasePathPoint_l634174* Point(u32 index);  // 0x30
};

// The registry's answer: whether it holds a path, and the path.
struct UnkChaseScratch_l634174 {
    u8 pad_0x0[0x8];
    bool found;  // 0x8
    UnkChasePath_l634174 path;  // 0x10
};

struct UnkChase_l634174 {
    u8 pad_0x0[0x18];
    UnkChaseOwner_l634174* owner;  // 0x18
    u8 pad_0x20[0xc];
    f32 distance;  // 0x2c: how close to the place is close enough
    CVector3D offset;  // 0x30
    CVector3D place;  // 0x3c
    UnkChaseScratch_l634174 scratch;  // 0x48
};
static_assert(__builtin_offsetof(UnkChase_l634174, scratch) == 0x48, "UnkChase_l634174 layout");

// A segment with its direction (end - start).
struct UnkSweep_l634174 {
    UnkVec2Result start;
    UnkVec2Result end;
    UnkVec2Result delta;
    UnkSweep_l634174(const UnkVec2Result& s, const UnkVec2Result& e)
        : start(s), end(e), delta(end.x - start.x, end.y - start.y) {}
};

// fn_7100ebfa7c's result: no cell (0xffff), no side (0xff), everything else cleared.
struct UnkSweepHit_l634174 {
    u16 cell;
    u8 side;
    f32 point[3];  // 0x4
    f32 field_0x10[7];
    f32 distance;
    UnkSweepHit_l634174()
        : cell(0xffff), side(0xff), point{0.0f, 0.0f, 0.0f}, field_0x10{0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
          distance(0.0f) {}
};
static_assert(sizeof(UnkSweepHit_l634174) == 0x30, "UnkSweepHit_l634174 layout");

// CAIGotoPointNavigationState::SPointTarget: a point to go to.
struct UnkPointTarget_l634174 {
    void** vtable;
    CVector3D point;

    explicit UnkPointTarget_l634174(const CVector3D& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

struct UnkGotoPair_l634174 {
    u64 first;
    u64 second;
};

// The goto-point request block handed to fn_71006f4b0c (the vtable-0x7101a25b38 kind).
struct UnkGotoParams_l634174 {
    void** vtable;
    CVector3D dir;       // 0x8
    bool has_direction;  // 0x14
    u8 pad_0x15[3];
    f32 speed;       // 0x18
    bool has_speed;  // 0x1c
    u8 pad_0x1d[3];
    void* context;             // 0x20
    char* (*callback)(char*);  // 0x28
    bool has_callback;         // 0x30
    u8 pad_0x31[3];
    u32 field_0x34;
    f32 distance;       // 0x38
    bool has_distance;  // 0x3c
    bool field_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u8 pad_0x41[7];
    UnkGotoPair_l634174 field_0x48;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[5];
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    UnkGotoParams_l634174() : dir{0.0f, 0.0f, 0.0f} {
        has_direction = false;
        has_speed = false;
        context = nullptr;
        callback = nullptr;
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        has_distance = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        value = base::reflection::refl_EmptyValue();
        field_0x58 = false;
        has_value = false;
        field_0x48 = UnkGotoPair_l634174();
        field_0x34 = 1;
        field_0x3d = true;
        field_0x3e = true;
    }
    ~UnkGotoParams_l634174() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void SetValue(const CType* type, const void* object) {
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, object);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, object, false);
        }
    }
};
static_assert(__builtin_offsetof(UnkGotoParams_l634174, value) == 0x70, "UnkGotoParams_l634174 layout");

static inline UnkManager_71726af468* Manager_l634174() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 3));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

static inline UnkNavMeshManager* NavMeshManager_l634174() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// The object as a poison fly's AI component, or null.
static inline ReflectedObject* AsPoisonFlyAI_l634174(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100638be0()) ? object : nullptr;
}

static inline const CVector3D& TargetOf_l634174(ReflectedObject* ai) {
    return reinterpret_cast<UnkChaseAI_l634174*>(ai)->target;
}

static inline void SetSum_l634174(CVector3D* out, const CVector3D& a, const CVector3D& b) {
    f32 x = a.x + b.x;
    f32 y = a.y + b.y;
    f32 z = a.z + b.z;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline Vector3 To3D_l634174(const CVector2D& v) {
    return Vector3(v.x, v.y, 0.0f);
}

static inline f32 Random_l634174(f32 low, f32 high) {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)) * (high - low) + low;
}

static inline f32 Sign_l634174(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

static inline f32 Squared_l634174(f32 v) {
    const f32 squared = v * v;
    return squared;
}

void fn_7100634174(UnkPoisonFlyChase_b57a4* action) {
    auto* self = reinterpret_cast<UnkChase_l634174*>(action);
    if (!fn_710063b1b0(Manager_l634174()->field_0x80, self->owner, 1,
                       reinterpret_cast<UnkOffsetVec_b65a4*>(&self->offset),
                       reinterpret_cast<UnkOffsetScratch_b65a4*>(&self->scratch)) ||
        !self->scratch.found) {
        fn_710111094c(AsPoisonFlyAI_l634174(self->owner->ai), 1);
        return;
    }
    SetSum_l634174(&self->place, TargetOf_l634174(self->owner->ai), self->offset);
    if (DistanceSq(self->place, self->owner->Pos()) < Squared_l634174(self->distance)) {
        fn_710111094c(AsPoisonFlyAI_l634174(self->owner->ai), 1);
        return;
    }

    UnkChasePath_l634174* path = &self->scratch.path;
    u32 count = path->Count();
    if (count < 2)
        return;
    UnkChasePathPoint_l634174* first = path->Point(0);
    UnkChasePathPoint_l634174* second = path->Point(1);
    const auto& tunable = static_cast<const UnkChaseTunable_l634174&>(g_tunable_char_class_poison_fly_ai_component);
    f32 near_sq = tunable.near_distance * tunable.near_distance;
    f32 left = tunable.reach;
    f32 spread = tunable.spread;
    Vector3 goal = *second->Position();
    CVector2D from;
    fn_710007b430(&from, reinterpret_cast<const CVector3D*>(first->Position()));
    CVector2D to;
    fn_710007b430(&to, reinterpret_cast<const CVector3D*>(&goal));
    f32 dir_x = to.x - from.x;
    f32 dir_y = to.y - from.y;
    const UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    f32 side = Normalized(CVector3D{target->field_0x44, target->field_0x54, target->field_0x64} - self->owner->Pos()).x;

    UnkSegment2D segment;
    for (u32 i = 1; i < count && left > 0.0f; ++i) {
        fn_710007b444(&from, reinterpret_cast<const UnkVec3*>(path->Point(i - 1)->Position()));
        fn_710007b444(&to, reinterpret_cast<const UnkVec3*>(path->Point(i)->Position()));
        {
            const f32 l = sqrtf(dir_x * dir_x + dir_y * dir_y);
            if (l != 0.0f) {
                dir_x /= l;
                dir_y /= l;
            }
        }
        new (&segment) UnkSegment2D(from, to);
        CVector2D way = to - from;
        Normalize(way);
        f32 length = fn_7100125fbc(&segment);
        if (!(Dot(CVector2D{dir_x, dir_y}, way) > 0.7f)) {
            goal = Vector3(to.x, to.y, 0.0f);
            break;
        }
        if (left - length < 100.0f && i == count - 1)
            left += 100.0f;
        f32 rest = left - length;
        if (rest < 0.0f) {
            goal = To3D_l634174(CVector2D{dir_x, dir_y} * left + from);
            CVector3D home = TargetOf_l634174(AsPoisonFlyAI_l634174(self->owner->ai));
            if (DistanceSq(reinterpret_cast<const CVector3D&>(goal), home) > near_sq) {
                f32 aside = Random_l634174(-spread, spread);
                f32 sign = Sign_l634174(aside);
                UnkVec2Result normal = fn_7100125e78(&segment);
                CVector2D base;
                fn_710007b430(&base, reinterpret_cast<const CVector3D*>(&goal));
                CVector2D end = CVector2D{aside * normal.x, aside * normal.y} + base;
                UnkSweep_l634174 sweep(reinterpret_cast<const UnkVec2Result&>(base), reinterpret_cast<const UnkVec2Result&>(end));
                UnkSweepHit_l634174 hit;
                f32 clearance = fn_7100977b20(self->owner->movement);
                if (fn_7100ebfa7c(NavMeshManager_l634174(), reinterpret_cast<const UnkSweep2D*>(&sweep),
                                  reinterpret_cast<Result*>(&hit), clearance, 0, -1.0f)) {
                    CVector2D stop;
                    fn_710007b430(&stop, reinterpret_cast<const CVector3D*>(hit.point));
                    f32 room = Length(stop - base) - clearance * 1.5f;
                    f32 wanted = fabsf(aside);
                    aside = (room < wanted ? room : wanted) * sign;
                }
                goal = Vector3(normal.x * aside + base.x, normal.y * aside + base.y, 0.0f);
            }
        }
        left = rest;
    }

    f32 away = Length(reinterpret_cast<const CVector3D&>(goal) - self->owner->Pos());
    f32 factor = away / (spread + tunable.reach);
    factor = !(factor >= 1.5f) ? factor : 1.5f;
    UnkGotoParams_l634174 params;
    UnkPointTarget_l634174 point(reinterpret_cast<const CVector3D&>(goal));
    params.field_0x3d = true;
    params.field_0x3e = true;
    const f32 speed = factor * tunable.speed;
    params.speed = speed;
    params.has_speed = true;
    params.has_value = true;
    params.SetValue(fn_7100701c54(), &point);
    params.distance = self->distance;
    params.has_distance = true;
    params.dir = side > 0.0f ? g_unk_710164a374 : g_unk_710164a380;
    params.has_direction = true;
    fn_71006f4b0c(self->owner->navigation, &params, 1);
}
