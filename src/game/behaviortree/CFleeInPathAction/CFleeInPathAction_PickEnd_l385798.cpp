// CFleeInPathAction's unit: picks the end of the AI's path to flee to, the one the movement is not already at or
// else the one farther from the target, and sends the navigation there unless the owner is within the radius.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];

struct UnkRefl_fn_7100385cd8;  // The actor's LOGICPATH component.
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100385cd8>(void*);

// A node of a logic path: a list of nodes, or a point.
struct UnkPathNode_l385798 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const Vector3* Position();  // 0x18
    virtual void vf_0x20();
    virtual s32 Count();                       // 0x28
    virtual UnkPathNode_l385798* Node(s32 i);  // 0x30
};

struct UnkLogicPath_l385798 {
    u8 pad_0x0[0x30];
    UnkPathNode_l385798 path;  // 0x30
};

struct UnkPathLink_l385798 {
    u8 pad_0x0[0x10];
    void* actor;  // 0x10
};

struct UnkFleeCharClass_l385798 {
    u8 pad_0x0[0xc5];
    bool field_0xc5;
};

struct UnkFleeAI_l385798 {
    u8 pad_0x0[0x1350];
    u8 path_link[0x2c0];                   // 0x1350, wpPathToFollow
    UnkFleeCharClass_l385798* char_class;  // 0x1610
};

struct UnkFleePathState_l385798 {
    u8 pad_0x0[0x8c];
    CVector2D position;  // 0x8c
};

struct UnkFleeMovement_l385798 {
    u8 pad_0x0[0x8e8];
    UnkFleePathState_l385798 state;  // 0x8e8, valid for kind 1
};

struct UnkFleeInPathAction_l385798 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x20];
    UnkFleeAI_l385798* ai;  // 0x40
    void* navigation;       // 0x48
    Vector3 point;          // 0x50
    f32 radius;             // 0x5c
    u8 pad_0x60;
    bool reached;  // 0x61
    bool forced;   // 0x62
};

struct UnkFleeAction_l385db4;        // the action, as the side search sees it
struct UnkFleeInPathAction_l385fc8;  // the action, as its update sees it
void fn_7100385db4(UnkFleeAction_l385db4* self, CVector2D* point, const CVector3D* target);

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkFleePointTarget_l385798 {
    void** vtable;
    Vector3 point;

    explicit UnkFleePointTarget_l385798(const Vector3& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

// A request's option: a value and whether it was given.
template <class T>
struct UnkFleeOption_l385798 {
    T value;
    bool set;

    void Clear() { set = false; }
    void Set(const T& v) {
        value = v;
        set = true;
    }
};

struct UnkFleeDirection_l385798 {
    f32 x;
    f32 y;
    f32 z;

    void Clear() { x = y = z = 0.0f; }
};

struct UnkFleeCallback_l385798 {
    void* context;
    void* function;

    UnkFleeCallback_l385798() : context(nullptr), function(nullptr) {}
};

struct UnkFleeTargetValue_l385798 : UnkReflValue {
    UnkFleeTargetValue_l385798() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void Store(const CType* new_type, const void* object) {
        const CType* current = type;
        if (current && by_reference == 0 &&
            (current == new_type ? new_type->m_copyAssign != nullptr : fn_710009d52c(new_type, current))) {
            fn_71000a1cc8(this, new_type, object);
        } else {
            fn_71000a1c60(this);
            fn_71000a18d4(this, new_type, object, false);
        }
    }
};

struct UnkFleeRequestBase_l385798 {
    void** vtable;
    UnkFleeOption_l385798<UnkFleeDirection_l385798> direction;  // 0x8
    UnkFleeOption_l385798<f32> speed;                           // 0x18
    UnkFleeCallback_l385798 callback;                           // 0x20
    bool has_callback;                                          // 0x30
    u32 kind;                                                   // 0x34

    explicit UnkFleeRequestBase_l385798(void** vtable_) {
        speed.Clear();
        direction.value.Clear();
        direction.Clear();
        callback = UnkFleeCallback_l385798();
        has_callback = false;
        vtable = vtable_;
    }
};

// The request to go to a point (kind 1).
struct UnkFleeGotoRequest_l385798 : UnkFleeRequestBase_l385798 {
    f32 radius;
    bool has_radius;  // 0x3c
    bool field_0x3d;
    bool has_field_0x3d;
    bool field_0x3f;
    bool has_field_0x3f;
    UnkFleeCallback_l385798 field_0x48;
    bool has_field_0x48;  // 0x58
    u8 pad_0x59[0xf];
    bool has_field_0x60;  // 0x68
    bool field_0x69;
    bool has_field_0x69;
    UnkFleeOption_l385798<UnkFleeTargetValue_l385798> target;  // 0x70

    UnkFleeGotoRequest_l385798()
        : UnkFleeRequestBase_l385798(g_unk_7101a25b38 + 2), has_radius(false), has_field_0x3d(false),
          has_field_0x3f(false), has_field_0x48(false), has_field_0x60(false), has_field_0x69(false) {
        target.Clear();
        kind = 1;
    }
    ~UnkFleeGotoRequest_l385798() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target.value);
    }
};
static_assert(sizeof(UnkFleeGotoRequest_l385798) == 0x90, "UnkFleeGotoRequest_l385798 layout");

// The point seen from above.
struct UnkFlat_l385798 : CVector2D {
    explicit UnkFlat_l385798(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

static inline bool InRange_l385798(f32 value, f32 center, f32 radius) {
    return center - radius <= value && center + radius >= value;
}

static inline bool IsNear_l385798(const CVector2D& p, const CVector2D& center, f32 radius) {
    return InRange_l385798(p.x, center.x, radius) && InRange_l385798(p.y, center.y, radius);
}

// The actor the AI's path link names, if any.
static inline void* PathActor_l385798(UnkFleeAI_l385798* ai) {
    if (!ai)
        return nullptr;
    auto* link = reinterpret_cast<UnkPathLink_l385798*>(
        *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(ai->path_link)));
    return link ? link->actor : nullptr;
}

static inline Vector3 Position_l385798(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

bool fn_7100385798(UnkFleeInPathAction_l385fc8* action) {
    auto* self = reinterpret_cast<UnkFleeInPathAction_l385798*>(action);
    void* path_actor = PathActor_l385798(self->ai);
    bool has_path = path_actor != nullptr;
    auto* logic_path = has_path ? reinterpret_cast<UnkLogicPath_l385798*>(
                                      base::reflection::refl_FindTyped<UnkRefl_fn_7100385cd8>(path_actor))
                                : nullptr;

    auto* movement = reinterpret_cast<UnkFleeMovement_l385798*>(self->owner->field_0x218);
    if (!movement)
        return false;
    u32 kind = fn_71010cc3a4(movement);
    UnkFleePathState_l385798* state = kind == 1 ? &movement->state : nullptr;
    if (!(has_path & ((kind == 1) & (self->navigation != nullptr))))
        return false;

    UnkPathNode_l385798* path = &logic_path->path;
    UnkPathNode_l385798* points = path->Node(0);
    Vector3 last = *points->Node(points->Count() - 1)->Position();
    Vector3 first = *points->Node(0)->Position();

    CVector2D side = {0.0f, 0.0f};
    Vector3 target = Position_l385798(fn_7100d7c990(self->owner));
    fn_7100385db4(reinterpret_cast<UnkFleeAction_l385db4*>(self), &side, reinterpret_cast<const CVector3D*>(&target));

    if (IsNear_l385798(UnkFlat_l385798(last), side, 1.0f) &&
        IsNear_l385798(UnkFlat_l385798(last), state->position, 1.0f)) {
        self->point = first;
    } else if (IsNear_l385798(UnkFlat_l385798(first), side, 1.0f) &&
               IsNear_l385798(UnkFlat_l385798(first), state->position, 1.0f)) {
        self->point = last;
    } else {
        f32 first_distance = LengthSq(first - Position_l385798(fn_7100d7c990(self->owner)));
        f32 last_distance = LengthSq(last - Position_l385798(fn_7100d7c990(self->owner)));
        if (last_distance > first_distance)
            self->point = last;
        else
            self->point = first;
    }

    if (IsNear_l385798(state->position, UnkFlat_l385798(self->point), self->radius)) {
        self->forced = true;
        return true;
    }
    self->forced = false;
    if (!self->reached) {
        UnkFleeGotoRequest_l385798 request;
        UnkFleePointTarget_l385798 point(self->point);
        request.target.set = true;
        request.target.value.Store(fn_7100701c54(), &point);
        request.field_0x3f = true;
        request.has_field_0x3f = true;
        request.radius = self->radius;
        request.has_radius = true;
        request.speed.Set(1.0f);
        if (self->ai && self->ai->char_class) {
            request.field_0x3d = self->ai->char_class->field_0xc5;
            request.has_field_0x3d = true;
        }
        fn_71006f4b0c(self->navigation, &request, 1);
    }
    return true;
}
