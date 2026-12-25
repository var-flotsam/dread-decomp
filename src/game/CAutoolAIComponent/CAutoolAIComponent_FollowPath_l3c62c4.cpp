// CAutoolAIComponent's unit (tools/tu_map.py unit 570): sends the robot along a path to the free smart object at
// `pos`: turns it to the side the object is on, writes both positions to the blackboard, starts listening to the
// owner's animation when the object is the one it is working on, and hands the movement its next position and
// time. Returns whether it set off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

extern base::reflection::UnkTunable g_tunable_char_class_autool_ai_component;

struct UnkAutoolPathTunable_l3c62c4 {
    u8 pad_0x0[0x21];
    bool follows_path;  // 0x21
};

struct UnkUnit443Vec3 {
    f32 x;
    f32 y;
    f32 z;
    UnkUnit443Vec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkUnit443Vec3(const UnkUnit443Vec3& o) : x(o.x), y(o.y), z(o.z) {}
    UnkUnit443Vec3 operator*(f32 s) const { return UnkUnit443Vec3(x * s, y * s, z * s); }
    UnkUnit443Vec3 operator+(const UnkUnit443Vec3& o) const { return UnkUnit443Vec3(x + o.x, y + o.y, z + o.z); }
};

struct UnkUnit443Self;
UnkUnit443Vec3 CAISmartObjectComponent_GetUseOffsetPosition(const UnkUnit443Self* self);

// Both bounds tested without short-circuit: with `&&` the compares are emitted the other way round.
static inline bool Near(f32 a, f32 b) {
    f32 lo = a - 0.001f;
    f32 hi = a + 0.001f;
    return (lo <= b) & (hi >= b);
}

static inline bool operator==(const CVector3D& a, const CVector3D& b) {
    return Near(a.x, b.x) && Near(a.y, b.y) && Near(a.z, b.z);
}

struct UnkTimerB56 {
    u8 pad_0x0[0x48];
    u32 start;  // 0x48
    u8 pad_0x4c[0x4];
    u32 value;  // 0x50
};

bool fn_7100360120(UnkTimerB56* self);

// The smart object as this function reads it.
struct UnkSmartObject_l3c62c4 {
    u8 pad_0x0[0x4c];
    f32 wait;  // 0x4c
};

struct UnkPointEntryB56 {
    u8 pad_0x0[0x10];
    UnkTimerB56* timer;  // 0x10
};

// The entries by position: values and keys in two parallel arrays, searched in order.
struct UnkPointMap_l3c62c4 {
    UnkPointEntryB56** values;
    CVector3D* keys;
    u32 count;

    UnkPointEntryB56** Find(const CVector3D& key) {
        for (u64 i = 0; i != count; ++i) {
            if (keys[i] == key) {
                return &values[i];
            }
        }
        return values + count;
    }

    bool Contains(const CVector3D& key) { return Find(key) != values + count; }

    UnkPointEntryB56*& operator[](const CVector3D& key) {
        u64 i = 0;
        for (; i != count; ++i) {
            if (keys[i] == key) {
                break;
            }
        }
        return values[i];
    }
};

// The registration with the owner's animation component: the callback and its context, and the component's weak
// handle.
struct UnkAnimationLink_l3c62c4 {
    u8 pad_0x0[0x8];
    void* context;         // 0x8
    void (*callback)();    // 0x10
    UnkWeakRef component;  // 0x18

    void SetCallback(void* object, void (*function)()) {
        context = object;
        callback = function;
    }

    void Disconnect() {
        if (WeakHandle* handle = component.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&component.handle);
        }
    }

    void Connect(UnkWeakTarget* target) {
        fn_7100316018(target, &component);
        fn_710117b3e8(component.handle ? component.handle->target : nullptr, this);
    }
};

// The direction handed to the navigation.
struct UnkDirectionQuery_l3c62c4 {
    void** vtable;
    Vector3 direction;
    bool has_direction;  // 0x14
    u8 pad_0x15[3];
    u32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    UnkDirectionQuery_l3c62c4() {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = false;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x34 = 0;
        field_0x30 = false;
    }

    void SetDirection(const Vector3& value) {
        direction = value;
        has_direction = true;
    }
};

struct UnkAutoolMovement_l3c62c4 {
    u8 pad_0x0[0x40];
    Vector3 target;  // 0x40
    u8 pad_0x4c[0x30];
    f32 progress;  // 0x7c
};

// The navigation's current step; kind 2 has a time.
struct UnkAutoolStep_l3c62c4 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
    u8 pad_0x14[0x98];
    f32 time;  // 0xac
};

struct UnkAutoolStepRef_l3c62c4 {
    u8 pad_0x0[0x10];
    UnkAutoolStep_l3c62c4* step;  // 0x10
};

struct UnkAutoolNavigation_l3c62c4 {
    u8 pad_0x0[0xb0];
    UnkAutoolStepRef_l3c62c4** steps;  // 0xb0
};

struct UnkAutoolPathState_l3c62c4 {
    u8 pad_0x0[0x14678];
    f32 step_time;     // 0x14678
    Vector3 target;    // 0x1467c

    void SetStepTime(f32 value) { step_time = value; }
};

struct UnkAutoolOwner_l3c62c4 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1f0 - 0x68];
    UnkAutoolMovement_l3c62c4* movement;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkWeakTarget* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkAutoolPathState_l3c62c4* path;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    UnkAutoolNavigation_l3c62c4* navigation;  // 0x298
};

struct UnkAutoolAI_l3c62c4 {
    u8 pad_0x0[0x30];
    UnkAutoolOwner_l3c62c4* owner;  // 0x30
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x14708 - 0x1260 - sizeof(CBlackboard)];
    UnkPointMap_l3c62c4 points;  // 0x14708
    u8 pad_0x14720[0x14758 - 0x14708 - sizeof(UnkPointMap_l3c62c4)];
    UnkPointEntryB56* current;  // 0x14758
    u8 pad_0x14760[0x11];
    bool field_0x14771;
    u8 pad_0x14772[0x2];
    f32 wait;  // 0x14774
    u8 pad_0x14778[0x20];
    UnkAnimationLink_l3c62c4 animation_link;  // 0x14798
};
static_assert(__builtin_offsetof(UnkAutoolAI_l3c62c4, points) == 0x14708, "layout");
static_assert(__builtin_offsetof(UnkAutoolAI_l3c62c4, current) == 0x14758, "layout");
static_assert(__builtin_offsetof(UnkAutoolAI_l3c62c4, animation_link) == 0x14798, "layout");

struct UnkSelf_71003c716c;
struct UnkEvent_3c716c;
bool fn_71003c716c(UnkSelf_71003c716c* self, UnkEvent_3c716c* event);

static inline f32 Sign(f32 value) {
    return static_cast<f32>(static_cast<s32>(value > 0.0f) - static_cast<s32>(value < 0.0f));
}

// Stores `*value` under `name` in the blackboard section `section` names, unless the blackboard is locked.
template <class T>
inline void SetSectionValue_l3c62c4(CBlackboard* blackboard, const CStrId& section, const CStrId& name,
                                    const T* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = const_cast<T*>(value);
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name)), &v);
        }
    }
}

bool fn_71003c62c4(UnkAutoolAI_l3c62c4* self, const CVector3D& pos) {
    if (!reinterpret_cast<const UnkAutoolPathTunable_l3c62c4*>(&g_tunable_char_class_autool_ai_component)->follows_path)
        return false;
    if (self->owner->movement->progress >= 0.5f)
        return false;
    if (!self->points.Contains(pos))
        return false;
    UnkPointEntryB56* entry = self->points[pos];
    if (!entry)
        return false;
    UnkTimerB56* timer = entry->timer;
    if (!timer || !fn_7100360120(timer))
        return false;

    Vector3 origin(self->owner->x, self->owner->y, self->owner->z);
    UnkUnit443Vec3 goal =
        CAISmartObjectComponent_GetUseOffsetPosition(reinterpret_cast<const UnkUnit443Self*>(timer));
    if (fabsf(goal.x - origin.x) > fabsf(goal.y - origin.y)) {
        f32 dx = goal.x - origin.x;
        f32 dy = goal.y - origin.y;
        f32 dz = goal.z - origin.z;
        f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
        UnkAutoolNavigation_l3c62c4* navigation = self->owner->navigation;
        UnkDirectionQuery_l3c62c4 query;
        query.SetDirection(Vector3(Sign(dx * inv), 0.0f, 0.0f));
        fn_71006f4b0c(navigation, &query, 0);
    }

    CBlackboard* blackboard = &self->blackboard;
    {
        CStrId name("bIsFollowingPath", true);
        bool following = false;
        SetSectionValue_l3c62c4(blackboard, g_unk_71726b7cb8, name, &following);
    }
    {
        CStrId name("v3SmartObjectPos", true);
        SetSectionValue_l3c62c4(blackboard, g_unk_71726b7cb8, name, reinterpret_cast<const CVector3D*>(&goal));
    }
    {
        CStrId name("v3WaypointPos", true);
        SetSectionValue_l3c62c4(blackboard, g_unk_71726b7cb8, name, &pos);
    }

    self->wait = reinterpret_cast<const UnkSmartObject_l3c62c4*>(timer)->wait;
    if (self->current && timer == self->current->timer) {
        self->field_0x14771 = true;
        self->animation_link.SetCallback(self, reinterpret_cast<void (*)()>(fn_71003c716c));
        UnkWeakTarget* animation = self->owner->animation;
        self->animation_link.Disconnect();
        if (animation)
            self->animation_link.Connect(animation);
    }

    Vector3 target = self->owner->movement->target;
    self->owner->path->target = target;
    if (UnkAutoolNavigation_l3c62c4* navigation = self->owner->navigation) {
        if (UnkAutoolStepRef_l3c62c4* ref = *navigation->steps) {
            UnkAutoolStep_l3c62c4* step = ref->step;
            if (step && step->kind == 2)
                self->owner->path->SetStepTime(step->time);
        }
    }
    return true;
}
