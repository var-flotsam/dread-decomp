// behaviortree::CInFuryPatrolAction's unit: sends the patrolling actor on. It picks the next patrol point for the
// wanted state (or for state 1) and walks the navigation there; at the end of a path, or when the patrol's two
// limits lie together, it asks for a turn instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/GetPathSegmentEntryOrFallback.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CGoToSideAction.h"
#include "game_s2/UnkParams.h"
#include "reflected/CAIGotoPointNavigationState/SPointTarget.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];  // CAIGotoPointNavigationState::SPointTarget's vtable

struct UnkPatrolAI_l388fac;
struct UnkPatrolAction_ovb0124;
bool fn_71010fcd04(UnkPatrolAI_l388fac* ai, s32* state, const u32* flags, Vector3* point, f32 radius);

// The navigation's point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l3893dc {
    void** vtable;
    Vector3 point;
    explicit UnkPointTarget_l3893dc(const Vector3& point_) : vtable(g_unk_7101a25b60 + 2), point(point_) {}
};

// The parameter block's options: a value and whether it was given.
template <class T>
struct UnkOption_l3893dc {
    T value;
    bool set;

    UnkOption_l3893dc() : set(false) {}
    void Set(const T& v) {
        value = v;
        set = true;
    }
};

struct UnkOptionCallback_l3893dc {
    void* context;
    void (*fn)();

    UnkOptionCallback_l3893dc() : context(nullptr), fn(nullptr) {}
};

struct UnkOptionValue_l3893dc : UnkReflValue {
    UnkOptionValue_l3893dc() {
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
struct UnkParamsBase_l3893dc {
    void** vtable;
    Vector3 direction;   // 0x8
    bool has_direction;  // 0x14
    UnkOption_l3893dc<f32> field_0x18;
    UnkOptionCallback_l3893dc on_end;  // 0x20
    bool has_on_end;                   // 0x30
    u32 kind;                          // 0x34

    UnkParamsBase_l3893dc()
        : direction(0.0f, 0.0f, 0.0f), has_direction(false), has_on_end(false) {}
    void SetOnEnd(const UnkOptionCallback_l3893dc& callback) {
        on_end = callback;
        has_on_end = true;
    }
};

// The kind that stops at the end of a path: the side to face there.
struct UnkSideParams_l3893dc : UnkParamsBase_l3893dc {
    UnkOption_l3893dc<bool> side;  // 0x38

    UnkSideParams_l3893dc() {
        vtable = g_unk_7101a25fb0 + 2;
        kind = 6;
    }
};

struct UnkGotoParams_l3893dc : UnkParamsBase_l3893dc {
    // The options, each with the flag that says whether it was given.
    f32 field_0x38;
    bool has_field_0x38;
    bool field_0x3d;
    bool has_field_0x3d;
    bool field_0x3f;
    bool has_field_0x3f;
    UnkOptionCallback_l3893dc field_0x48;
    bool has_field_0x48;  // 0x58
    u8 pad_0x59[0xf];
    bool has_field_0x60;  // 0x68
    bool field_0x69;
    bool has_field_0x69;
    UnkOption_l3893dc<UnkOptionValue_l3893dc> target;  // 0x70

    UnkGotoParams_l3893dc()
        : has_field_0x38(false), has_field_0x3d(false),
          has_field_0x3f(false), has_field_0x48(false), has_field_0x60(false), has_field_0x69(false) {
        vtable = g_unk_7101a25b38 + 2;
        kind = 1;
    }
    ~UnkGotoParams_l3893dc() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target.value);
    }
};
static_assert(sizeof(UnkGotoParams_l3893dc) == 0x90, "UnkGotoParams_l3893dc layout");

// The movement's state while it follows a path.
struct UnkPatrolPath_l3893dc {
    u8 pad_0x0[0x89];
    bool side;  // 0x89
};

struct UnkPatrolMovement_l3893dc {
    u8 pad_0x0[0x8e8];
    UnkPatrolPath_l3893dc path;  // 0x8e8
    u8 pad_0x972[0x1c08 - 0x972];
    bool side;  // 0x1c08
};
static_assert(__builtin_offsetof(UnkPatrolMovement_l3893dc, side) == 0x1c08, "layout");

struct UnkPatrolActor_l3893dc {
    u8 pad_0x0[0x218];
    UnkPatrolMovement_l3893dc* movement;  // 0x218

    // The movement's path state, or null when it follows none.
    UnkPatrolPath_l3893dc* Path() const {
        UnkPatrolMovement_l3893dc* m = movement;
        if (!m)
            return nullptr;
        return fn_71010cc3a4(m) == 1 ? &m->path : nullptr;
    }
};

struct UnkPatrolNavAgent_l3893dc {
    u8 pad_0x0[0xc5];
    bool field_0xc5;
};

// The AI component's definition (a CCharClassAIComponent).
struct UnkPatrolAIDef_l3893dc {
    u8 pad_0x0[0xec];
    s32 end_mode;  // 0xec
};

struct UnkPatrolAI_l3893dc {
    u8 pad_0x0[0x10];
    ReflectedObject* definition;  // 0x10
    u8 pad_0x18[0x50];
    char follower[0x8];  // 0x68, the path follower
    u32 mode;            // 0x70
    u8 pad_0x74[0x20];
    u8 field_0x94;
    u8 pad_0x95[0x13d2 - 0x95];
    bool field_0x13d2;
    u8 pad_0x13d3[0x1610 - 0x13d3];
    UnkPatrolNavAgent_l3893dc* agent;  // 0x1610

    // The mode the AI would be in with nothing to chase: 1 while engaged and not held, else 0.
    u32 SettledMode() const { return (field_0x94 == 0) & (mode != 0); }
};
static_assert(__builtin_offsetof(UnkPatrolAI_l3893dc, agent) == 0x1610, "layout");

struct UnkPatrolAction_l3893dc {
    u8 pad_0x0[0x18];
    UnkPatrolActor_l3893dc* actor;  // 0x18
    u8 pad_0x20[0x10];
    UnkPatrolAI_l3893dc* ai;           // 0x30
    void* navigation;                  // 0x38
    UnkOptionCallback_l3893dc on_end;  // 0x40
    bool going;                        // 0x50
    u8 pad_0x51[3];
    s32 state;      // 0x54
    Vector3 point;  // 0x58
    f32 radius;     // 0x64
    u8 pad_0x68[0x3c];
    f32 height;  // 0xa4
};
static_assert(__builtin_offsetof(UnkPatrolAction_l3893dc, height) == 0xa4, "layout");

template <class A>
inline bool IsNull_l3893dc(const A* a) {
    return a == nullptr;
}

static inline UnkPatrolAIDef_l3893dc* DefinitionOf_l3893dc(const UnkPatrolAI_l3893dc* ai) {
    ReflectedObject* object = ai ? ai->definition : nullptr;
    if (object && !fn_710009d50c(object->refl_GetDynamicClass(), fn_7100408b2c()))
        object = nullptr;
    return reinterpret_cast<UnkPatrolAIDef_l3893dc*>(object);
}

// Picks the next patrol point for `state` into `point`; false when there is none.
inline bool PickPoint_l3893dc(UnkPatrolAI_l3893dc* ai, const s32& state, const u32& flags, Vector3& point, f32 height) {
    return fn_71010fcd04(reinterpret_cast<UnkPatrolAI_l388fac*>(ai), const_cast<s32*>(&state), &flags, &point, height);
}

inline bool NearAxis_l3893dc(const f32& a, const f32& b) {
    return a - 1.0f <= b && a + 1.0f >= b;
}

// Whether two points lie within a unit of each other on every axis.
inline bool Near_l3893dc(const Vector3& a, const Vector3& b) {
    return NearAxis_l3893dc(a.x, b.x) && NearAxis_l3893dc(a.y, b.y) && NearAxis_l3893dc(a.z, b.z);
}

bool fn_71003893dc(UnkPatrolAction_ovb0124* action, s32* state) {
    auto* self = reinterpret_cast<UnkPatrolAction_l3893dc*>(action);
    UnkPatrolPath_l3893dc* path = self->actor->Path();
    UnkPatrolAIDef_l3893dc* definition = DefinitionOf_l3893dc(self->ai);
    u32 flags = 1;
    bool sent = false;
    if (path) {
        if (IsNull_l3893dc(self->ai) || IsNull_l3893dc(definition) || IsNull_l3893dc(self->navigation))
            return false;
        bool at_end = fn_710035e53c(self->ai->follower);
        if (definition->end_mode == 2 && at_end) {
            UnkSideParams_l3893dc params;
            UnkPatrolPath_l3893dc* current = self->actor->Path();
            if (current) {
                params.side.Set(current->side);
                params.field_0x18.Set(1.0f);
                fn_71006f4b0c(self->navigation, &params, 1);
                self->ai->field_0x13d2 = false;
                sent = true;
            }
        } else {
            if (self->ai->mode == self->ai->SettledMode())
                return false;
            bool found = PickPoint_l3893dc(self->ai, *state, flags, self->point, self->height);
            const s32 current = *state;
            if (current != 1 && !found)
                found = PickPoint_l3893dc(self->ai, 1, flags, self->point, self->height);
            if (!found)
                return false;
            UnkGotoParams_l3893dc params;
            params.SetOnEnd(self->on_end);
            UnkPointTarget_l3893dc target(self->point);
            params.target.set = true;
            params.target.value.Store(CAIGotoPointNavigationState::SPointTarget::refl_GetClass(), &target);
            params.field_0x3f = true;
            params.has_field_0x3f = true;
            params.field_0x38 = self->radius;
            params.has_field_0x38 = true;
            params.field_0x18.Set(1.0f);
            if (self->ai && self->ai->agent) {
                params.field_0x3d = self->ai->agent->field_0xc5;
                params.has_field_0x3d = true;
            }
            fn_71006f4b0c(self->navigation, &params, 1);
            self->ai->field_0x13d2 = flags == 1;
            sent = true;
        }
    } else {
        bool found = PickPoint_l3893dc(self->ai, *state, flags, self->point, 0.0f);
        const s32 current = *state;
        if (current != 1 && !found)
            found = PickPoint_l3893dc(self->ai, 1, flags, self->point, 0.0f);
        if (!found)
            return false;
        Vector3 first(0.0f, 0.0f, 0.0f);
        Vector3 second(0.0f, 0.0f, 0.0f);
        if (fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(self->ai),
                          reinterpret_cast<UnkBigFistKind_ovb0050*>(&flags),
                          reinterpret_cast<UnkBigFistLimit_ovb0050*>(&first),
                          reinterpret_cast<UnkBigFistLimit_ovb0050*>(&second)) &&
            Near_l3893dc(first, second)) {
            UnkSideParams_l3893dc params;
            params.side.Set(self->actor->movement->side);
            params.field_0x18.Set(1.0f);
            fn_71006f4b0c(self->navigation, &params, 1);
            self->ai->field_0x13d2 = false;
            sent = true;
        } else {
            UnkGotoParams_l3893dc params;
            params.SetOnEnd(self->on_end);
            UnkPointTarget_l3893dc target(self->point);
            params.target.set = true;
            params.target.value.Store(CAIGotoPointNavigationState::SPointTarget::refl_GetClass(), &target);
            params.field_0x3f = true;
            params.has_field_0x3f = true;
            params.field_0x38 = self->radius;
            params.has_field_0x38 = true;
            params.field_0x18.Set(1.0f);
            if (self->ai && self->ai->agent) {
                params.field_0x3d = self->ai->agent->field_0xc5;
                params.has_field_0x3d = true;
            }
            fn_71006f4b0c(self->navigation, &params, 1);
            self->ai->field_0x13d2 = flags == 1;
            sent = true;
        }
    }
    if (sent) {
        self->going = true;
        self->state = 2;
    }
    return sent;
}
