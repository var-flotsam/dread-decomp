// CAutsniperShootAttack's unit: sends the owner to a point while it walks its path. When asked to, the point first
// becomes one of the AI's two limits, the other one when the owner already stands at that one.
// Names and layouts are placeholders.
#include <new>

#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAutsniperShootAttack.h"
#include "game/CEnemyMovement.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];

// The attack's callback for the navigation (placeholder signature).
void fn_71003d886c(void* self);

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l3d5450 {
    void** vtable;
    Vector3 point;

    explicit UnkPointTarget_l3d5450(const Vector3& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

// A callback: an object and the function to call on it.
struct UnkCallback_l3d5450 {
    void* object;
    void (*function)(void*);
};

template <class T>
struct UnkOptionData_l3d5450 {
    T value;
    bool has;
};

// An optional value of a request; clearing it zeroes the value and the flag.
template <class T>
struct UnkOption_l3d5450 : UnkOptionData_l3d5450<T> {
    UnkOption_l3d5450() : UnkOptionData_l3d5450<T>() {}
    void Clear() { new (this) UnkOption_l3d5450(); }
};

// A value of any type, empty until one is stored.
struct UnkOptionValue_l3d5450 : UnkReflValue {
    UnkOptionValue_l3d5450() {
        data = nullptr;
        type = nullptr;
        kind = 2;
        by_reference = 1;
    }

    // Stores the object: in place when the value already holds a compatible type.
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

// The go-to-point request handed to the navigation (vtable g_unk_7101a25b38).
struct UnkGotoParams_l3d5450 {
    void** vtable;
    UnkOption_l3d5450<Vector3> direction;  // 0x8
    f32 field_0x18;
    bool has_field_0x18;
    UnkCallback_l3d5450 callback;  // 0x20
    bool has_callback;             // 0x30
    u32 kind;                      // 0x34
    f32 range;                     // 0x38
    bool has_range;
    bool field_0x3d;
    bool has_field_0x3d;
    bool field_0x3f;
    bool has_field_0x3f;
    u64 field_0x48[2];
    bool has_field_0x48;  // 0x58
    u8 pad_0x59[0xf];
    bool has_field_0x60;  // 0x68
    bool field_0x69;
    bool has_field_0x69;
    UnkOptionValue_l3d5450 target;  // 0x70
    bool has_target;                // 0x88

    UnkGotoParams_l3d5450() : callback() {
        has_field_0x18 = false;
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        direction.Clear();
        has_range = false;
        has_field_0x3d = false;
        has_field_0x3f = false;
        has_field_0x60 = false;
        has_field_0x69 = false;
        has_target = false;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
        has_field_0x48 = false;
        kind = 1;
    }
    ~UnkGotoParams_l3d5450() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target);
    }

    void SetTarget(const UnkPointTarget_l3d5450& point) {
        has_target = true;
        target.Store(fn_7100701c54(), &point);
    }
};
static_assert(__builtin_offsetof(UnkGotoParams_l3d5450, has_target) == 0x88, "layout");

struct UnkAutsniperAI_l3d5450 : ReflectedObject {
    u8 pad_0x8[0x27240];
    bool field_0x27248;
};
static_assert(__builtin_offsetof(UnkAutsniperAI_l3d5450, field_0x27248) == 0x27248, "layout");

struct UnkOwner_l3d5450 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44: the transform's translation
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x188];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* navigation;  // 0x298
};
static_assert(__builtin_offsetof(UnkOwner_l3d5450, navigation) == 0x298, "layout");

struct UnkAttack_l3d5450 {
    u8 pad_0x0[0x8];
    UnkOwner_l3d5450* owner;  // 0x8
    u8 pad_0x10[0xa8];
    UnkCallback_l3d5450 on_arrival;  // 0xb8
    u8 pad_0xc8[0x12a90];
    bool use_max;  // 0x12b58
};
static_assert(__builtin_offsetof(UnkAttack_l3d5450, use_max) == 0x12b58, "layout");

static inline bool IsWithin(f32 a, f32 b, f32 range) {
    return a - range <= b && a + range >= b;
}

// Whether the point lies within `range` of the owner on every axis.
static inline bool IsAt(const UnkOwner_l3d5450* owner, const Vector3& point, f32 range) {
    return IsWithin(owner->x, point.x, range) && IsWithin(owner->y, point.y, range) &&
           IsWithin(owner->z, point.z, range);
}

// The first point or the second.
static inline Vector3 Choose(bool first, Vector3 a, Vector3 b) {
    if (first)
        return a;
    return b;
}

// The AI's two limits of a kind; false when it has none.
static inline bool FindLimits(ReflectedObject* ai, u32 kind, Vector3* min, Vector3* max) {
    return fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(ai), reinterpret_cast<UnkBigFistKind_ovb0050*>(&kind),
                         reinterpret_cast<UnkBigFistLimit_ovb0050*>(min),
                         reinterpret_cast<UnkBigFistLimit_ovb0050*>(max));
}

// The object, when it is of the class.
static inline ReflectedObject* CastTo(ReflectedObject* object, const base::reflection::CClass* (*get_class)()) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), get_class()) ? object : nullptr;
}

void fn_71003d5450(UnkSelf_71003d5a14* attack, const UnkVec3_71003d5a14* __attribute__((noescape)) v, u32 to_limit) {
    UnkAttack_l3d5450* self = reinterpret_cast<UnkAttack_l3d5450*>(attack);
    // The point is written back (the declaration's const is not the original's).
    Vector3* point = reinterpret_cast<Vector3*>(const_cast<UnkVec3_71003d5a14*>(v));

    ReflectedObject* movement = CastTo(self->owner->movement, fn_71010c74e0);
    if (!movement || fn_71010cc3a4(movement) != 1)
        return;

    if (to_limit & 1) {
        Vector3 min(0.0f, 0.0f, 0.0f);
        Vector3 max(0.0f, 0.0f, 0.0f);
        if (FindLimits(self->owner->ai, 2, &min, &max)) {
            Vector3 limit = Choose(!self->use_max, min, max);
            if (IsAt(self->owner, limit, 65.0f))
                limit = Choose(!self->use_max, max, min);
            *point = limit;
        }
        if (ReflectedObject* ai = CastTo(self->owner->ai, fn_71003da2e0))
            static_cast<UnkAutsniperAI_l3d5450*>(ai)->field_0x27248 = false;
    }

    if (IsAt(self->owner, *point, 10.0f))
        return;
    if (void* navigation = self->owner->navigation) {
        UnkGotoParams_l3d5450 params;
        self->on_arrival.object = self;
        self->on_arrival.function = fn_71003d886c;
        params.SetTarget(UnkPointTarget_l3d5450(*point));
        params.callback = self->on_arrival;
        params.has_callback = true;
        params.range = 10.0f;
        params.has_range = true;
        params.field_0x3f = true;
        params.has_field_0x3f = true;
        fn_71006f4b0c(navigation, &params, 1);
    }
}
