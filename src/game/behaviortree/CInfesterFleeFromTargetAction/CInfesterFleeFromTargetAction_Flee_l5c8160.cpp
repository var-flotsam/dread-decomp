// behaviortree::CInfesterFleeFromTargetAction's unit (tools/tu_map.py unit 888): the flee itself. On a closed path
// the actor is sent round it, on the side away from its target; else it is sent to the end of the path to flee
// to, unless it stands there already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CEnemyMovement.h"
#include "game/CInfesterAIComponent.h"
#include "game/GetPathSegmentEntryOrFallback.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game/UnkVec2f_A5.h"
#include "game/behaviortree/CGoToSideAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkInfesterSelf_l5cc96c;
struct UnkInfesterAI_ovb0130;
extern void* g_unk_7101a25b60[];

// The movement's path state (kind 1).
struct UnkFleePath_l5c8160 {
    u8 pad_0x0[0x89];
    u8 backwards;  // 0x89
    u8 pad_0x8a[0x2];
    CVector2D position;  // 0x8c
    u8 pad_0x94[0xf4 - 0x94];
    CVector2D direction;  // 0xf4
    u8 pad_0xfc[0x124 - 0xfc];
    u8 reversed;  // 0x124
};

struct UnkFleeMovement_l5c8160 : ReflectedObject {
    u8 pad_0x8[0x8e8 - 0x8];
    UnkFleePath_l5c8160 path;  // 0x8e8

    // The path it follows, or null.
    UnkFleePath_l5c8160* Path() { return fn_71010cc3a4(this) == 1 ? &path : nullptr; }
};
static_assert(__builtin_offsetof(UnkFleeMovement_l5c8160, path) == 0x8e8, "UnkFleeMovement_l5c8160 layout");

struct UnkFleeAI_l5c8160 {
    u8 pad_0x0[0x68];
    char path[0x1220 - 0x68];  // 0x68
    bool holding;              // 0x1220
};

struct UnkFleeAction_l5c8160 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x30 - 0x20];
    UnkFleeAI_l5c8160* ai;     // 0x30
    void* navigation;          // 0x38
    UnkFleePath_l5c8160* path;  // 0x40
    Vector3 target;            // 0x48
    f32 reach;                 // 0x54
    u8 pad_0x58;
    bool reached;        // 0x59
    bool at_target;      // 0x5a
    u8 pad_0x5b[0x2];
    bool bInFury;        // 0x5d
    bool field_0x5e;     // going round a closed path
};
static_assert(__builtin_offsetof(UnkFleeAction_l5c8160, field_0x5e) == 0x5e, "UnkFleeAction_l5c8160 layout");

struct UnkPathLimitKind_l5c8160 {
    u32 value;
};

// A direction and whether it is set.
struct UnkGotoDirection_l5c8160 {
    f32 x;
    f32 y;
    f32 z;
    bool set;

    void Clear() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        set = false;
    }
};

// What the kinds of parameter block for the navigation share.
struct UnkGotoParams_l5c8160 {
    void** vtable;
    UnkGotoDirection_l5c8160 direction;  // 0x8
    f32 speed;                           // 0x18
    bool has_speed;                      // 0x1c
    void* context;                       // 0x20
    void (*callback)(void*);             // 0x28
    bool has_callback;                   // 0x30
    u32 kind;                            // 0x34

    void SetSpeed(f32 value) {
        speed = value;
        has_speed = true;
    }
};

// Kind 6: go to one side.
struct UnkGotoSideParams_l5c8160 : UnkGotoParams_l5c8160 {
    bool side;      // 0x38
    bool has_side;  // 0x39

    UnkGotoSideParams_l5c8160() {
        direction.Clear();
        has_speed = false;
        has_callback = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25fb0 + 2;
        kind = 6;
    }
};

// A point to go to (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l5c8160 {
    void** vtable;
    Vector3 point;

    explicit UnkPointTarget_l5c8160(const Vector3& point) : vtable(g_unk_7101a25b60 + 2), point(point) {}
};

// Kind 1: go to a target.
struct UnkGotoPointParams_l5c8160 : UnkGotoParams_l5c8160 {
    f32 reach;  // 0x38
    bool has_reach;  // 0x3c
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue target;  // 0x70
    bool has_target;      // 0x88

    UnkGotoPointParams_l5c8160() {
        has_speed = false;
        direction.Clear();
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        has_callback = false;
        has_reach = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        target = base::reflection::refl_EmptyValue();
        field_0x58 = false;
        has_target = false;
        kind = 1;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
    }
    ~UnkGotoPointParams_l5c8160() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target);
    }

    // Stores the point as the target: in place when the target already holds a compatible type.
    void SetTarget(const UnkPointTarget_l5c8160& point) {
        has_target = true;
        const CType* type = fn_7100701c54();
        const void* object = &point;
        const CType* current = target.type;
        if (current && target.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&target, type, object);
        } else {
            fn_71000a1c60(&target);
            fn_71000a18d4(&target, type, object, false);
        }
    }
    void SetReach(f32 value) {
        reach = value;
        has_reach = true;
    }
};
static_assert(__builtin_offsetof(UnkGotoPointParams_l5c8160, target) == 0x70, "UnkGotoPointParams_l5c8160 layout");
static_assert(__builtin_offsetof(UnkGotoPointParams_l5c8160, has_target) == 0x88, "UnkGotoPointParams_l5c8160 layout");

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// A 3D vector's x and y, as a temporary.
struct UnkProjected_l5c8160 : CVector2D {
    explicit UnkProjected_l5c8160(const CVector3D& v) { fn_710007b430(this, &v); }
    explicit UnkProjected_l5c8160(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

static inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

// Whether `p` lies within one unit of `c` on both axes.
static inline bool Near(const CVector2D& c, const CVector2D& p) {
    return IsNear(c.x, p.x, 1.0f) && IsNear(c.y, p.y, 1.0f);
}

// Whether both the search's point and the path position lie within one unit of `v`.
static inline bool Reaches(const CVector2D& point, const UnkFleeAction_l5c8160* self, const Vector3& v) {
    return Near(point, UnkProjected_l5c8160(v)) && Near(self->path->position, UnkProjected_l5c8160(v));
}

// Whether the path's position lies within the action's reach of its target.
static inline bool IsAtTarget(const UnkFleeAction_l5c8160* self) {
    CVector2D at;
    fn_710007b430(&at, reinterpret_cast<const CVector3D*>(&self->target));
    const f32 reach = self->reach;
    return IsNear(at.x, self->path->position.x, reach) && IsNear(at.y, self->path->position.y, reach);
}

// Whether `value` is within `reach` of `center`.
static inline bool IsInReach(f32 value, f32 center, f32 reach) {
    return center - reach <= value && center + reach >= value;
}

// The action, named as the callers have it.
struct UnkSelf_if41;
bool fn_71005c8160(UnkSelf_if41* action, u32 arg) {
    auto* self = reinterpret_cast<UnkFleeAction_l5c8160*>(action);
    Vector3 low(0.0f, 0.0f, 0.0f);
    Vector3 high(0.0f, 0.0f, 0.0f);
    UnkFleeAI_l5c8160* ai = self->ai;
    if ((arg & 1) && !ai->holding) {
        if (self->path) {
            if (IsAtTarget(self))
                self->at_target = true;
            else
                self->at_target = false;
        } else {
            self->at_target = false;
        }
        return true;
    }

    bool found;
    {
        UnkPathLimitKind_l5c8160 kind;
        kind.value = 2;
        found = fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(ai),
                              reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                              reinterpret_cast<UnkBigFistLimit_ovb0050*>(&low),
                              reinterpret_cast<UnkBigFistLimit_ovb0050*>(&high));
    }
    if (!found) {
        self->reached = true;
        return true;
    }

    ReflectedObject* object = static_cast<ReflectedObject*>(self->actor->field_0x1f0);
    if (object)
        object = fn_710009d50c(object->refl_GetDynamicClass(), fn_71010c74e0()) ? object : nullptr;
    UnkFleeMovement_l5c8160* movement = static_cast<UnkFleeMovement_l5c8160*>(object);
    self->path = movement->Path();
    if (!self->path)
        return true;

    const bool flag = (self->path->reversed != 0) ^ (self->path->backwards != 0);
    if (fn_710035e53c(self->ai->path)) {
        bool side;
        {
            const UnkProjected_l5c8160 dir(Position(fn_7100d7c990(self->actor)) - Position(self->actor));
            if (self->bInFury) {
                u32 forward;
                fn_71005cc96c(reinterpret_cast<UnkInfesterSelf_l5cc96c*>(self->ai), &forward);
                side = reinterpret_cast<const bool&>(forward);
            } else {
                side = flag;
                if (Dot(dir, self->path->direction) > 0.0f)
                    side = !side;
            }
        }
        UnkGotoSideParams_l5c8160 params;
        params.SetSpeed(1.0f);
        params.side = side;
        params.has_side = true;
        fn_71006f4b0c(self->navigation, &params, 1);
        self->field_0x5e = true;
        return true;
    }

    u32 forward;
    const UnkVec2f_A5 point = fn_71005cc96c(reinterpret_cast<UnkInfesterSelf_l5cc96c*>(self->ai), &forward);
    const bool fighting = fn_71005cbcb4(reinterpret_cast<UnkInfesterAI_ovb0130*>(self->ai));
    const CVector2D& start = reinterpret_cast<const CVector2D&>(point);
    if (Reaches(start, self, high)) {
        if (!fighting && self->bInFury)
            self->target = high;
        else
            self->target = low;
    } else if (Reaches(start, self, low)) {
        if (!fighting && self->bInFury)
            self->target = low;
        else
            self->target = high;
    } else if (!fighting && self->bInFury) {
        if (reinterpret_cast<const bool&>(forward))
            self->target = high;
        else
            self->target = low;
    } else {
        if (reinterpret_cast<const bool&>(forward))
            self->target = low;
        else
            self->target = high;
    }

    {
        CVector2D at;
        fn_710007b430(&at, reinterpret_cast<const CVector3D*>(&self->target));
        const f32 reach = self->reach;
        if (IsInReach(self->path->position.x, at.x, reach) && IsInReach(self->path->position.y, at.y, reach)) {
            self->at_target = true;
            return true;
        }
    }
    self->at_target = false;
    if (self->reached)
        return true;

    UnkGotoPointParams_l5c8160 params;
    params.SetTarget(UnkPointTarget_l5c8160(self->target));
    params.field_0x3f = true;
    params.field_0x40 = true;
    params.SetReach(self->reach);
    params.SetSpeed(1.0f);
    fn_71006f4b0c(self->navigation, &params, 1);
    return true;
}
