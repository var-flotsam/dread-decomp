// behaviortree::CInPathPatrolAction's unit: sends the navigation on the patrol's next step: along the path when it
// can be followed and the character class is in mode 2, otherwise to a point of the path.
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CEnemyMovement.h"
#include "game/GetPathSegmentEntryOrFallback.h"
#include "game/UnkActor.h"
#include "game/UnkPointTarget.h"
#include "game/UnkPolygonEdges.h"
#include "game/behaviortree/CGoToSideAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkPatrolAI_l388fac;
bool fn_71010fcd04(UnkPatrolAI_l388fac* ai, s32* state, const u32* flags, Vector3* point, f32 radius);

struct UnkPatrolClass_l38b6ec {
    u8 pad_0x0[0xc5];
    bool field_0xc5;
    u8 pad_0xc6[0x26];
    s32 mode;  // 0xec
};

struct UnkPatrolAI_l38b6ec {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x50];
    UnkPolygon2D path;  // 0x68
    u8 pad_0xb0[0x13d2 - 0xb0];
    bool field_0x13d2;
    u8 pad_0x13d3[0x1610 - 0x13d3];
    UnkPatrolClass_l38b6ec* settings;  // 0x1610
};
static_assert(__builtin_offsetof(UnkPatrolAI_l38b6ec, field_0x13d2) == 0x13d2, "layout");
static_assert(__builtin_offsetof(UnkPatrolAI_l38b6ec, settings) == 0x1610, "layout");

struct UnkPatrolMovement_l38b6ec {
    u8 pad_0x0[0x971];
    u8 reversed;  // 0x971
    u8 pad_0x972[0x1c08 - 0x972];
    u8 field_0x1c08;
};

struct UnkPatrolCallback_l38b6ec {
    void* object;
    void* function;
};

// What the patrol waits on: the function it calls, with its object, and where it stands.
struct UnkPatrolStep_l38b6ec {
    UnkPatrolCallback_l38b6ec callback;
    bool started;  // 0x10
    u8 pad_0x11[3];
    u32 state;  // 0x14
};

struct UnkInPathPatrol_l38b6ec {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkPatrolAI_l38b6ec* ai;     // 0x30
    void* navigation;            // 0x38
    UnkPatrolStep_l38b6ec step;  // 0x40
    Vector3 point;               // 0x58
    f32 distance;                // 0x64
    u8 pad_0x68[0x3d];
    bool stopped;  // 0xa5
};
static_assert(__builtin_offsetof(UnkInPathPatrol_l38b6ec, stopped) == 0xa5, "layout");

// The kind-6 parameter block: a side to go to.
struct UnkPatrolSideParams_l38b6ec {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[3];
    f32 speed;       // 0x18
    bool has_speed;  // 0x1c
    u8 pad_0x1d[3];
    u8 field_0x20[16];
    bool field_0x30;
    u8 pad_0x31[3];
    u32 kind;       // 0x34
    u8 side;        // 0x38
    bool has_side;  // 0x39

    UnkPatrolSideParams_l38b6ec() {
        has_speed = false;
        __builtin_memset(field_0x20, 0, 16);
        __builtin_memset(field_0x8, 0, 13);
        field_0x30 = false;
        kind = 6;
        has_side = false;
        vtable = g_unk_7101a25fb0 + 2;
    }
};

// The target of a goto-point request: a point (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPatrolPointTarget_l38b6ec {
    void** vtable;
    f32 x;
    f32 y;
    f32 z;
};

// The goto-point request block handed to fn_71006f4b0c (the vtable-0x7101a25b38 kind).
struct UnkPatrolGotoParams_l38b6ec {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[0x3];
    f32 speed;       // 0x18
    bool has_speed;  // 0x1c
    u8 pad_0x1d[0x3];
    UnkPatrolCallback_l38b6ec callback;  // 0x20
    bool has_callback;                   // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    f32 distance;       // 0x38
    bool has_distance;  // 0x3c
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48;
    u64 field_0x50;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    UnkPatrolGotoParams_l38b6ec() {
        has_speed = false;
        has_distance = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x58 = false;
        value = base::reflection::refl_EmptyValue();
        field_0x48 = 0;
        field_0x50 = 0;
        __builtin_memset(field_0x8, 0, 13);
        has_value = false;
        field_0x34 = 1;
    }
    ~UnkPatrolGotoParams_l38b6ec() {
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

struct UnkPatrol_l38bca4;

bool fn_710038b6ec(UnkPatrol_l38bca4* patrol, s32* state) {
    auto* self = reinterpret_cast<UnkInPathPatrol_l38b6ec*>(patrol);
    if (!self->ai)
        return false;
    ReflectedObject* object = self->ai->char_class;
    if (!object)
        return false;
    UnkPatrolClass_l38b6ec* charClass = fn_710009d50c(object->refl_GetDynamicClass(), fn_7100408b2c())
                                            ? reinterpret_cast<UnkPatrolClass_l38b6ec*>(object)
                                            : nullptr;
    UnkPatrolAI_l38b6ec* ai = self->ai;
    if (!charClass || !ai)
        return false;
    if (!self->navigation)
        return false;

    const bool followable = fn_710035e53c(reinterpret_cast<char*>(&self->ai->path));
    if (charClass->mode == 2 && followable) {
        UnkPatrolSideParams_l38b6ec params;
        UnkPatrolMovement_l38b6ec* movement = static_cast<UnkPatrolMovement_l38b6ec*>(self->owner->field_0x218);
        u8 side = movement->field_0x1c08;
        if (movement && fn_71010cc3a4(movement) == 1)
            side =
                movement->reversed ^ fn_71010cab0c(static_cast<UnkPatrolMovement_l38b6ec*>(self->owner->field_0x218));
        params.side = side;
        params.has_side = true;
        params.speed = self->stopped ? 0.0f : 1.0f;
        params.has_speed = true;
        fn_71006f4b0c(self->navigation, &params, 1);
        self->ai->field_0x13d2 = false;
    } else {
        if (polygon_edges::EdgeCount(&self->ai->path) == 0)
            return false;
        u32 flags = 1;
        bool found = fn_71010fcd04(reinterpret_cast<UnkPatrolAI_l388fac*>(self->ai), state, &flags, &self->point, 0.0f);
        const s32 current = *state;
        if (current != 1 && !found) {
            auto* target_ai = reinterpret_cast<UnkPatrolAI_l388fac*>(self->ai);
            s32 first = 1;
            found = fn_71010fcd04(target_ai, &first, &flags, &self->point, 0.0f);
        }
        if (!found)
            return false;

        UnkPatrolGotoParams_l38b6ec params;
        params.callback = self->step.callback;
        params.has_callback = true;
        UnkPatrolPointTarget_l38b6ec target;
        target.vtable = g_unk_7101a25b60 + 2;
        target.x = self->point.x;
        target.y = self->point.y;
        target.z = self->point.z;
        params.has_value = true;
        params.SetValue(fn_7100701c54(), &target);
        params.field_0x3f = true;
        params.field_0x40 = true;
        params.distance = self->distance;
        params.has_distance = true;
        params.speed = self->stopped ? 0.0f : 1.0f;
        params.has_speed = true;
        if (self->ai && self->ai->settings) {
            params.field_0x3d = self->ai->settings->field_0xc5;
            params.field_0x3e = true;
        }
        fn_71006f4b0c(self->navigation, &params, 1);
        self->ai->field_0x13d2 = flags == 1;
    }
    self->step.started = true;
    self->step.state = 2;
    return true;
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
