// UnkTU811 (CEmmyAIComponent's unit): the unit direction of the first path found from one of the sides near a point
// to another point: how it sets out, or how it arrives. Zero without such a path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkNavMeshCallback.h"
#include "game/UnkNavMeshHits.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU356.h"
#include "game/UnkTU357.h"
#include "game/UnkTU54.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CGoToPointAction.h"
#include "game/navmesh/CNavMesh.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkForwardTarget_b54;
struct UnkVirtualThunkObj_A3_b64;
struct UnkNavQueryState_b0202;
struct UnkScratch_ec1710;

const base::reflection::CClass* fn_710053b934();
__attribute__((visibility("hidden"))) extern base::reflection::CClass g_unk_71726e2950;
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_7101649ee4;

// The component's callbacks for a query.
void fn_7100569fd8(UnkForwardTarget_b54* self, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7,
                   u32 a8);
void fn_7100569fec(UnkVirtualThunkObj_A3_b64* self, u64 a, u64 b, u64 c, u64 d, u64 e, u64 f, u64 g);
void fn_7100569ff8(UnkVirtualThunkObj_A3_b64* self, u64 a, u64 b, u64 c, u64 d, u64 e, u64 f);
void fn_710056a004(UnkVirtualThunkObj_A3_b64* self, u64 a, u64 b);

void fn_7100281134(UnkNavQueryState_b0202* self);
bool fn_71002811b4(UnkNavMeshState_0x5ddf0* state, UnkNavQuery* query, UnkScratch_ec1710* scratch);

using UnkNavSideFilter = UnkNavMeshCallback<bool, u16, u8, void*, void*, u64, u32, u32>;
using UnkNavSideVerdict = UnkNavMeshCallback<s32, UnkNavMeshSideSegment*>;

struct UnkOwner_l55657c {
    u8 pad_0x0[0x240];
    base::reflection::ReflectedObject* ai;  // 0x240
};

struct UnkAI_l55657c {
    u8 pad_0x0[0x30];
    UnkOwner_l55657c* owner;  // 0x30
};

// Which sides to take by their direction (src/game/UnkDirectionFilter.cpp): against the up axis.
struct UnkUpFilter_l55657c {
    s32 mode;
    f32 threshold;  // -1 takes every side
    CVector3D direction;

    UnkUpFilter_l55657c() : mode(0) {
        direction.x = 0.0f;
        direction.y = 1.0f;
        direction.z = 0.0f;
    }
};

// A callback bound to the component of an actor.
struct UnkBound_l55657c {
    void* ctx;
    void (*fn)();

    template <class F>
    void Bind(void* object, F function) {
        ctx = object;
        fn = reinterpret_cast<void (*)()>(function);
    }
};

struct UnkQuery_l55657c {
    UnkBound_l55657c field_0x0;
    UnkBound_l55657c filter;      // 0x10
    UnkBound_l55657c field_0x20;
    UnkBound_l55657c field_0x30;
    UnkBound_l55657c verdict;     // 0x40
    u8 pad_0x50[0x1b8 - 0x50];

    UnkQuery_l55657c() { fn_710028659c(Get()); }
    ~UnkQuery_l55657c() { fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(this)); }
    UnkNavQuery* Get() { return reinterpret_cast<UnkNavQuery*>(this); }
};
static_assert(sizeof(UnkQuery_l55657c) == 0x1b8, "layout");

struct UnkState_l55657c {
    UnkNavMesh* mesh;
    u8 pad_0x8[0x5ddf0 - 0x8];

    UnkState_l55657c() { fn_71002810b0(Get()); }
    ~UnkState_l55657c() { fn_7100281134(reinterpret_cast<UnkNavQueryState_b0202*>(this)); }
    UnkNavMeshState_0x5ddf0* Get() { return reinterpret_cast<UnkNavMeshState_0x5ddf0*>(this); }
};
static_assert(sizeof(UnkState_l55657c) == 0x5ddf0, "layout");

// The sides near a point: up to 16.
struct UnkSides_l55657c {
    UnkNavMeshHits hits;
    u8 storage[0xc0];

    UnkSides_l55657c() { hits.count = 0; }
    ~UnkSides_l55657c() { hits.Clear(); }
};

// A step of a path.
struct UnkPathStep_l55657c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* GetPosition();  // vf_0x18

    u8 pad_0x8[0x12];
    s16 field_0x1a;
    u8 pad_0x1c[0x1a];
    s16 field_0x36;
    u8 pad_0x38[0x8];
    Vector3 angles;  // 0x40
    u8 pad_0x4c[0x120 - 0x4c];

    bool HasAngles() const { return field_0x1a != -1 && field_0x36 != -1; }
};
static_assert(__builtin_offsetof(UnkPathStep_l55657c, angles) == 0x40, "layout");
static_assert(sizeof(UnkPathStep_l55657c) == 0x120, "layout");

// The steps of a path, stored in place.
struct UnkPathSteps_l55657c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 GetCount();  // vf_0x28

    u32 field_0x8;
    u8 storage[1];  // 0xc

    UnkPathStep_l55657c* At(u32 index) { return reinterpret_cast<UnkPathStep_l55657c*>(storage) + index; }
};

struct alignas(8) UnkPath_l55657c {
    u8 pad_0x0[0x10];
    u8 field_0x10[0x12a88 - 0x10];

    UnkPath_l55657c() { fn_71002acfe4(this); }
    ~UnkPath_l55657c() { fn_71002ad0dc(reinterpret_cast<UnkObject_71002ad0dc*>(this)); }
    UnkPathSteps_l55657c* Steps() { return reinterpret_cast<UnkPathSteps_l55657c*>(field_0x10); }
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// The AI component `ai` of an actor, when it is an E.M.M.I.'s.
static inline void* EmmyAI(base::reflection::ReflectedObject* ai) {
    if (!ai)
        return nullptr;
    const base::reflection::CType* type = ai->refl_GetDynamicClass();
    // Faithful to the original: the getter is in this unit, so its result (the class) is known and
    // the call stays only for building the class on first use.
    fn_710053b934();
    return fn_710009d50c(type, &g_unk_71726e2950) ? ai : nullptr;
}

static inline bool IsNear(f32 a, f32 b) {
    return a - 0.00001f <= b && a + 0.00001f >= b;
}

static inline CVector3D Between(UnkPathStep_l55657c* from, UnkPathStep_l55657c* to) {
    return *to->GetPosition() - *from->GetPosition();
}

static inline void Project(UnkHeading2D* out, const CVector3D& v) { fn_710007b430(out, &v); }
static inline void Project(UnkHeading2D* out, const Vector3& v) {
    fn_710007b430(out, &reinterpret_cast<const CVector3D&>(v));
}

static inline Vector3 Turned(const Vector3& v, const Vector3& angles) {
    return fn_710007a450(const_cast<Vector3*>(&v), &angles);
}

UnkHeading2D fn_710055657c(UnkEmmyAI_l51aaec* self, const CVector2D* from, const CVector2D* to, bool arriving) {
    UnkAI_l55657c* ai = reinterpret_cast<UnkAI_l55657c*>(self);
    UnkPath_l55657c path;
    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    UnkSides_l55657c sides;
    UnkNavSideFilter filter = {nullptr, nullptr};
    UnkNavSideVerdict verdict = {nullptr, nullptr};
    {
        UnkUpFilter_l55657c any;
        any.threshold = -1.0f;
        fn_710027b780(mesh, from, 0, 0, 0, 0, reinterpret_cast<UnkDirectionFilter*>(&any), &sides.hits, filter,
                      verdict);
    }
    for (UnkNavMeshHit *it = sides.hits.items(), *end = it + sides.hits.count; it != end; ++it) {
        UnkNavMeshHit side = *it;
        UnkQuery_l55657c query;
        InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                              reinterpret_cast<UnkActor_7100286798*>(ai->owner));
        fn_7100286920(query.Get(), &side.point, side.cell, side.side);
        query.field_0x0.Bind(EmmyAI(ai->owner->ai), &fn_7100569fd8);
        query.filter.Bind(EmmyAI(ai->owner->ai), &fn_7100569fec);
        query.verdict.Bind(EmmyAI(ai->owner->ai), &fn_71003809f8);
        query.field_0x20.Bind(EmmyAI(ai->owner->ai), &fn_7100569ff8);
        query.field_0x30.Bind(EmmyAI(ai->owner->ai), &fn_710056a004);
        fn_7100286964(query.Get(), to, 0xffff, nullptr);

        UnkState_l55657c state;
        state.mesh = NavMeshManager()->navmesh;
        if (!fn_71002811b4(state.Get(), query.Get(), reinterpret_cast<UnkScratch_ec1710*>(&path)))
            continue;
        const u32 count = path.Steps()->GetCount();
        if (count < 2)
            continue;

        UnkPathStep_l55657c* second = path.Steps()->At(arriving ? count - 1 : 1);
        UnkPathStep_l55657c* first = path.Steps()->At(arriving ? count - 2 : 0);
        UnkHeading2D heading;
        if (first->HasAngles()) {
            Project(&heading, Turned(g_unk_7101649ee4, Vector3(first->angles)));
            return heading;
        }
        Project(&heading, Between(first, second));
        // Two steps at the same place: one step further.
        if (IsNear(heading.x, g_unk_7101647780.x) && IsNear(heading.y, g_unk_7101647780.y) && count >= 3) {
            if (arriving) {
                second = first;
                first = path.Steps()->At(count - 3);
            } else {
                first = second;
                second = path.Steps()->At(2);
            }
            heading = UnkHeading2D(Between(first, second));
        }
        base::math::Normalize(heading);
        return heading;
    }
    return UnkHeading2D(g_unk_7101647780);
}
