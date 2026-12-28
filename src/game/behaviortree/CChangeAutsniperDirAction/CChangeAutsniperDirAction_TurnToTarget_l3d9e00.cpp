// behaviortree::CChangeAutsniperDirAction's unit (tools/tu_map.py 578): fn_71003d9e00 starts the turn. After
// the base start, when the owner's AI is a CAutsniperAIComponent and its CEnemyMovement is in state 1, the AI's
// limits of kind 2 are read; the owner's navigation is sent to the far limit (the near one when the movement
// is flipped), facing along the movement's direction (reversed when flipped).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/UnkParams.h"
#include "reflected/CAIGotoPointNavigationState/SPointTarget.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];  // CAIGotoPointNavigationState::SPointTarget's vtable

// The owner's CEnemyMovement as the turn reads it.
struct UnkAutsniperMovement_l3d9e00 {
    u8 pad_0x0[0x971];
    u8 field_0x971;
    u8 pad_0x972[0x9a0 - 0x972];
    f32 start_x;  // 0x9a0
    f32 start_y;  // 0x9a4
    f32 end_x;    // 0x9a8
    f32 end_y;    // 0x9ac
    u8 pad_0x9b0[0xa0c - 0x9b0];
    u8 field_0xa0c;
};
static_assert(__builtin_offsetof(UnkAutsniperMovement_l3d9e00, field_0xa0c) == 0xa0c, "layout");

struct UnkAutsniperOwner_l3d9e00 {
    u8 pad_0x0[0x1f0];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* navigation;  // 0x298
};

struct UnkChangeAutsniperDir_l3d9e00 {
    u8 pad_0x0[0x18];
    UnkAutsniperOwner_l3d9e00* owner;  // 0x18
};

// The navigation's point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l3d9e00 {
    void** vtable;
    Vector3 point;
    explicit UnkPointTarget_l3d9e00(const Vector3& point_) : vtable(g_unk_7101a25b60 + 2), point(point_) {}
};

// The parameter block's options: a value and whether it was given.
template <class T>
struct UnkOption_l3d9e00 {
    T value;
    bool set;

    UnkOption_l3d9e00() : set(false) {}
    void Set(const T& v) {
        value = v;
        set = true;
    }
};

struct UnkOptionCallback_l3d9e00 {
    void* context;
    void (*fn)();

    UnkOptionCallback_l3d9e00() : context(nullptr), fn(nullptr) {}
};

struct UnkOptionValue_l3d9e00 : UnkReflValue {
    UnkOptionValue_l3d9e00() {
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

// What every kind of block has.
struct UnkParamsBase_l3d9e00 {
    void** vtable;
    Vector3 direction;   // 0x8
    bool has_direction;  // 0x14
    UnkOption_l3d9e00<f32> field_0x18;
    UnkOptionCallback_l3d9e00 on_end;  // 0x20
    bool has_on_end;                   // 0x30
    u32 kind;

    UnkParamsBase_l3d9e00()
        : direction(0.0f, 0.0f, 0.0f), has_direction(false), has_on_end(false) {}
    void SetDirection(const Vector3& v) {
        direction = v;
        has_direction = true;
    }
};

struct UnkGotoParams_l3d9e00 : UnkParamsBase_l3d9e00 {
    // The options, each with the flag that says whether it was given.
    f32 field_0x38;
    bool has_field_0x38;
    bool field_0x3d;
    bool has_field_0x3d;
    bool field_0x3f;
    bool has_field_0x3f;
    UnkOptionCallback_l3d9e00 field_0x48;
    bool has_field_0x48;  // 0x58
    u8 pad_0x59[0xf];
    bool has_field_0x60;  // 0x68
    bool field_0x69;
    bool has_field_0x69;
    UnkOption_l3d9e00<UnkOptionValue_l3d9e00> target;  // 0x70

    UnkGotoParams_l3d9e00()
        : has_field_0x38(false), has_field_0x3d(false),
          has_field_0x3f(false), has_field_0x48(false), has_field_0x60(false), has_field_0x69(false) {
        vtable = g_unk_7101a25b38 + 2;
        kind = 1;
    }
    ~UnkGotoParams_l3d9e00() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target.value);
    }
};
static_assert(sizeof(UnkGotoParams_l3d9e00) == 0x90, "UnkGotoParams_l3d9e00 layout");

// Whether the object is of the class the getter describes (its own class read first).
template <const base::reflection::CClass* (*GetClass)()>
static inline bool IsA_l3d9e00(ReflectedObject* object) {
    const CType* type = object->refl_GetDynamicClass();
    return fn_710009d50c(type, GetClass());
}

// The movement's direction in the plane, of unit length (zero stays zero).
static inline Vector3 Direction_l3d9e00(const UnkAutsniperMovement_l3d9e00* movement) {
    f32 x = movement->end_x - movement->start_x;
    f32 y = movement->end_y - movement->start_y;
    f32 length = sqrtf(x * x + y * y);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        x *= inv;
        y *= inv;
    }
    return Vector3(x, y, 0.0f);
}

static inline Vector3 Reversed_l3d9e00(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}


// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71003d9e00(UnkChangeAutsniperDir_l3d9e00* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    ReflectedObject* ai = self->owner->ai;
    if (!ai || !IsA_l3d9e00<fn_71003da2e0>(ai))
        return;
    ReflectedObject* object = self->owner->movement;
    if (object && !IsA_l3d9e00<fn_71010c74e0>(object))
        object = nullptr;
    if (fn_71010cc3a4(object) != 1)
        return;
    auto* movement = reinterpret_cast<UnkAutsniperMovement_l3d9e00*>(object);

    Vector3 near_limit;
    near_limit = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 far_limit;
    far_limit = Vector3(0.0f, 0.0f, 0.0f);
    bool found;
    {
        u32 kind = 2;
        found = fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(ai), reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                              reinterpret_cast<UnkBigFistLimit_ovb0050*>(&near_limit),
                              reinterpret_cast<UnkBigFistLimit_ovb0050*>(&far_limit));
    }
    if (!found)
        return;
    bool flipped = (movement->field_0xa0c != 0) ^ (movement->field_0x971 != 0);

    Vector3 to;
    if (flipped)
        to = near_limit;
    else
        to = far_limit;

    UnkGotoParams_l3d9e00 params;
    UnkPointTarget_l3d9e00 target(to);
    params.target.set = true;
    params.target.value.Store(CAIGotoPointNavigationState::SPointTarget::refl_GetClass(), &target);
    params.field_0x18.Set(1.0f);
    Vector3 facing = Direction_l3d9e00(movement);
    if (flipped)
        facing = Reversed_l3d9e00(Direction_l3d9e00(movement));
    params.SetDirection(facing);
    if (void* navigation = self->owner->navigation)
        fn_71006f4b0c(navigation, &params, 1);
}
