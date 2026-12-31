// Unit 688 (behaviortree::CChozoRobotSoldierGotoShootingPositionAction): the action's update. With the
// robot soldier's shooting point near its navigation side, it turns to face the target (and resets the
// soldier when its navigation is not in a kind-5 record); otherwise, while moves are pending, it sends the
// navigation to the target's position; with neither, it only faces the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkTU362.h"
#include "game_s2/UnkParams.h"
#include "reflected/CAIGotoPointNavigationState/SPointTarget.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkAIComponent_CAIComponent;
bool fn_7101109e8c(UnkAIComponent_CAIComponent* self, UnkNavMeshHit* side);

extern void* g_unk_7101a25b60[];

struct UnkOptionVec_l46b37c;

// The two directions the soldier faces in: towards one side or the other.
extern const UnkOptionVec_l46b37c g_unk_71016497b8 __attribute__((visibility("hidden")));
extern const UnkOptionVec_l46b37c g_unk_71016497c4 __attribute__((visibility("hidden")));

struct UnkRobotSoldierAI_l46b37c {
    u8 pad_0x0[0x14b8c];
    u32 pending;  // 0x14b8c
    u8 field_0x14b90[0x8];  // 0x14b90
};

struct UnkPosition_l476618;
struct UnkSoldierAI_l476618;
UnkPosition_l476618* fn_71004739f8(UnkSoldierAI_l476618* soldier);
char* fn_7100474d30(char* p0);

struct UnkNavKind_l46b37c {
    u8 pad_0x0[0x10];
    u32 kind;  // 0x10
};
struct UnkNavEntry_l46b37c {
    u8 pad_0x0[0x10];
    UnkNavKind_l46b37c* kind;  // 0x10
};
struct UnkNavRecords_l46b37c {
    UnkNavEntry_l46b37c* first;
    u8 pad_0x8[0x20];
    void* field_0x28;
};

struct UnkNavClass_l46b37c {
    u8 pad_0x0[0x78];
    f32 reach;  // 0x78
};

// The navigation object as this action reads it.
struct UnkSoldierNav_l46b37c {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x98];
    UnkNavRecords_l46b37c* records;  // 0xb0
};

struct UnkGotoShootingPosition_l46b37c {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0xc];
    bool restart;  // 0x2c
};

// The navigation's parameter blocks: options, each a value and whether it was given.
template <class T>
struct UnkOption_l46b37c {
    T value;
    bool set;

    UnkOption_l46b37c() : set(false) {}
    void Set(const T& v) {
        value = v;
        set = true;
    }
};

struct UnkOptionVec_l46b37c {
    f32 x;
    f32 y;
    f32 z;

    UnkOptionVec_l46b37c() : x(0.0f), y(0.0f), z(0.0f) {}
    UnkOptionVec_l46b37c(const UnkOptionVec_l46b37c& other) : x(other.x), y(other.y), z(other.z) {}
};

struct UnkOptionCallback_l46b37c {
    void* context;
    void (*fn)();
};

// What every kind of block has.
struct UnkParamsBase_l46b37c {
    void** vtable;
    UnkOption_l46b37c<UnkOptionVec_l46b37c> direction;  // 0x8
    UnkOption_l46b37c<f32> speed;                       // 0x18
    UnkOptionCallback_l46b37c on_end;                   // 0x20
    bool has_on_end;                                    // 0x30
    u32 kind;                                           // 0x34

    UnkParamsBase_l46b37c() {
        has_on_end = false;
        on_end.context = nullptr;
        on_end.fn = nullptr;
    }
};

// The kind-5 parameter block: which way to face.
struct UnkFaceParams_l46b37c : UnkParamsBase_l46b37c {
    UnkOption_l46b37c<bool> field_0x38;
    UnkOption_l46b37c<bool> field_0x3a;
    UnkOption_l46b37c<bool> field_0x3c;

    UnkFaceParams_l46b37c() {
        vtable = g_unk_7101a25b10 + 2;
        kind = 5;
    }
};

// The go-to-point parameter block (vtable 0x7101a25b38), with its target in a reflected value.
struct UnkGotoParams_l46b37c : UnkParamsBase_l46b37c {
    f32 field_0x38;
    bool has_field_0x38;
    bool field_0x3d;
    bool has_field_0x3d;
    bool field_0x3f;
    bool has_field_0x3f;
    UnkOptionCallback_l46b37c field_0x48;
    bool has_field_0x48;  // 0x58
    u8 pad_0x59[0x7];
    void* field_0x60;
    bool has_field_0x60;  // 0x68
    bool field_0x69;
    bool has_field_0x69;
    UnkReflValue target;  // 0x70
    bool has_target;      // 0x88

    UnkGotoParams_l46b37c() {
        vtable = g_unk_7101a25b38 + 2;
        has_field_0x38 = false;
        has_field_0x3d = false;
        has_field_0x3f = false;
        has_field_0x60 = false;
        has_field_0x69 = false;
        has_field_0x48 = false;
        target = base::reflection::refl_EmptyValue();
        field_0x48.context = nullptr;
        field_0x48.fn = nullptr;
        has_target = false;
        kind = 1;
    }
    ~UnkGotoParams_l46b37c() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target);
    }
};

static_assert(__builtin_offsetof(UnkGotoParams_l46b37c, target) == 0x70, "layout");
static_assert(__builtin_offsetof(UnkFaceParams_l46b37c, field_0x38) == 0x38, "layout");

// CAIGotoPointNavigationState::SPointTarget: a position to go to.
struct UnkPointTarget_l46b37c {
    void** vtable;
    CVector3D position;

    explicit UnkPointTarget_l46b37c(const CVector3D& at) : vtable(g_unk_7101a25b60 + 2), position(at) {}
};

static inline CVector3D Translation_l46b37c(const UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

// The object when it is of the class `Class` gives, else null.
template <const base::reflection::CClass* (*Class)()>
static inline bool IsKindOf_l46b37c(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), Class());
}

// Turns the owner towards the side of it the target is on.
static inline void FaceTarget(UnkGotoShootingPosition_l46b37c* self, UnkSoldierNav_l46b37c* nav, UnkActor* target) {
    const UnkOptionVec_l46b37c direction =
        self->owner->field_0x44 > target->field_0x44 ? g_unk_71016497b8 : g_unk_71016497c4;
    UnkFaceParams_l46b37c params;
    params.direction.Set(direction);
    fn_71006f4b0c(nav, &params, 1);
}

// Stores the point in the value: in place when it already holds a compatible type, else rebuilt.
static inline void SetTarget_l46b37c(UnkReflValue* value, const UnkPointTarget_l46b37c* point) {
    const CType* type = CAIGotoPointNavigationState::SPointTarget::refl_GetClass();
    const CType* current = reinterpret_cast<const CType*>(value->type);
    if (current && value->by_reference == 0 &&
        (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
        fn_71000a1cc8(value, type, point);
    } else {
        fn_71000a1c60(value);
        fn_71000a18d4(value, type, point, false);
    }
}

// Whether the navigation is not in a kind-5 record with something active.
static inline bool IsIdle_l46b37c(UnkSoldierNav_l46b37c* nav) {
    UnkNavRecords_l46b37c* records = nav->records;
    return !records->first || !records->first->kind || records->first->kind->kind != 5 || !records->field_0x28;
}

// Whether `value` is within `reach` of `center`.
static inline bool IsNear_l46b37c(f32 value, f32 center, f32 reach) {
    return center - reach <= value && reach + center >= value;
}

enum UnkPlacement_l46b37c { kStay, kNear, kMove };

// Whether the soldier's shooting point is within its navigation reach of the soldier's side; if not,
// whether it still has moves pending.
static inline UnkPlacement_l46b37c Placement_l46b37c(UnkAIComponent* ai, UnkRobotSoldierAI_l46b37c* soldier,
                                                     UnkSoldierNav_l46b37c* nav, UnkActor* point) {
    UnkNavMeshHit side;
    fn_7101109e8c(reinterpret_cast<UnkAIComponent_CAIComponent*>(ai), &side);
    f32 reach = 10.0f;
    if (ReflectedObject* object = nav->char_class) {
        if (IsKindOf_l46b37c<fn_71006f5fbc>(object))
            reach = reinterpret_cast<UnkNavClass_l46b37c*>(object)->reach;
    }
    CVector2D at;
    CVector3D pos = Translation_l46b37c(point);
    fn_710007b430(&at, &pos);
    if (IsNear_l46b37c(at.x, side.point.x, reach) && IsNear_l46b37c(at.y, side.point.y, reach))
        return kNear;
    return soldier->pending ? kMove : kStay;
}

u32 fn_710046b37c(UnkGotoShootingPosition_l46b37c* self) {
    UnkSoldierNav_l46b37c* nav = nullptr;
    UnkRobotSoldierAI_l46b37c* soldier = nullptr;
    UnkAIComponent* ai = nullptr;
    if (self->owner) {
        ReflectedObject* object = static_cast<ReflectedObject*>(self->owner->field_0x240);
        ai = reinterpret_cast<UnkAIComponent*>(object);
        if (object) {
            if (IsKindOf_l46b37c<fn_710046ea2c>(object)) {
                nav = reinterpret_cast<UnkSoldierNav_l46b37c*>(fn_71010fccf8(ai));
                soldier = reinterpret_cast<UnkRobotSoldierAI_l46b37c*>(object);
            } else {
                ai = nullptr;
            }
        }
    }
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!nav || !target)
        return 6;

    if (auto* point = reinterpret_cast<UnkActor*>(fn_71004739f8(reinterpret_cast<UnkSoldierAI_l476618*>(soldier)))) {
        switch (Placement_l46b37c(ai, soldier, nav, point)) {
        case kNear: {
            // The soldier is reset unless its navigation is in a kind-5 record that has something active.
            bool reset = IsIdle_l46b37c(nav);
            FaceTarget(self, nav, target);
            if (reset)
                fn_7100474d30(reinterpret_cast<char*>(soldier));
            return 2;
        }
        case kMove: {
            UnkGotoParams_l46b37c params;
            params.speed.Set(1.0f);
            params.field_0x3f = true;
            params.has_field_0x3f = true;
            bool restart = true;
            if (self->restart || soldier->pending == 1) {
                self->restart = false;
                params.field_0x60 = soldier->field_0x14b90;
                params.has_field_0x60 = true;
            } else {
                restart = false;
            }
            params.field_0x3d = true;
            params.has_field_0x3d = true;
            UnkPointTarget_l46b37c goal(Translation_l46b37c(target));
            params.has_target = true;
            SetTarget_l46b37c(&params.target, &goal);
            fn_71006f4b0c(nav, &params, restart);
            return 2;
        }
        case kStay:
            break;
        }
    }
    FaceTarget(self, nav, target);
    return 2;
}
