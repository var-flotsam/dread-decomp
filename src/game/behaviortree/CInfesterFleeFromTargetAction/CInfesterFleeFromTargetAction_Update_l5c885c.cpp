// behaviortree::CInfesterFleeFromTargetAction's unit (tools/tu_map.py unit 888): the update. Waits for the
// actor's movement, flees from the target and, after a delay or once the target is inside its reach, makes
// the actor turn (a kind 5 parameter block and an animation action).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/GetPathSegmentEntryOrFallback.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/behaviortree/CInfesterFleeFromTargetAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkPolyline108_b67a1;
struct UnkSelf_if41;
bool IsPolylineClockwiseXY(const UnkPolyline108_b67a1* self);

struct UnkInfesterActor_l5c885c {
    u8 pad_0x0[0x1f0];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x20];
    void* field_0x218;
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkInfesterAI_l5c885c : ReflectedObject {
    u8 pad_0x8[0x60];
    char path[0x11b8];  // 0x68
    bool field_0x1220;
    u8 pad_0x1221[0x134bc];
    bool field_0x146dd;
};
static_assert(__builtin_offsetof(UnkInfesterAI_l5c885c, field_0x146dd) == 0x146dd, "layout");

struct UnkInfesterStateLeaf_l5c885c {
    u8 pad_0x0[0x10];
    u32 kind;  // 0x10
};

struct UnkInfesterStateNode_l5c885c {
    u8 pad_0x0[0x10];
    UnkInfesterStateLeaf_l5c885c* leaf;  // 0x10
};

struct UnkInfesterState_l5c885c {
    UnkInfesterStateNode_l5c885c* node;
    u8 pad_0x8[0x20];
    void* field_0x28;
};

struct UnkInfesterNavigation_l5c885c {
    u8 pad_0x0[0xb0];
    UnkInfesterState_l5c885c* state;  // 0xb0
};

struct UnkInfesterBounds_l5c885c {
    u8 pad_0x0[0x8c];
    f32 x;  // 0x8c
    f32 y;  // 0x90
};

struct UnkInfesterMovement_l5c885c : ReflectedObject {
    u8 pad_0x8[0x8e0];
    UnkInfesterBounds_l5c885c bounds;  // 0x8e8
};

struct UnkInfesterFlee_l5c885c {
    u8 pad_0x0[0x18];
    UnkInfesterActor_l5c885c* actor;  // 0x18
    u8 pad_0x20[0x10];
    UnkInfesterAI_l5c885c* ai;                  // 0x30
    UnkInfesterNavigation_l5c885c* navigation;  // 0x38
    UnkInfesterBounds_l5c885c* bounds;          // 0x40
    CVector3D target;                           // 0x48
    f32 reach;                                  // 0x54
    u8 pad_0x58;
    bool reached;  // 0x59
    bool field_0x5a;
    bool waiting;  // 0x5b
    bool field_0x5c;
    u8 pad_0x5d;
    bool field_0x5e;
    u8 pad_0x5f;
    f32 timer;       // 0x60
    f32 delay;       // 0x64
    bool clockwise;  // 0x68
};
static_assert(__builtin_offsetof(UnkInfesterFlee_l5c885c, clockwise) == 0x68, "layout");

static inline void Flee_l5c885c(UnkInfesterFlee_l5c885c* self, u32 arg) {
    fn_71005c8160(reinterpret_cast<UnkSelf_if41*>(self), arg);
}

// The actor's movement as a CEnemyMovement, or null.
static inline UnkInfesterMovement_l5c885c* Movement_l5c885c(UnkInfesterActor_l5c885c* actor) {
    ReflectedObject* movement = actor->movement;
    if (movement && !fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()))
        movement = nullptr;
    return static_cast<UnkInfesterMovement_l5c885c*>(movement);
}

// Whether the navigation's current state is a kind 5 one with something set.
static inline bool IsReacting_l5c885c(UnkInfesterNavigation_l5c885c* navigation) {
    UnkInfesterState_l5c885c* state = navigation->state;
    return state->node && state->node->leaf && state->node->leaf->kind == 5 && state->field_0x28;
}

static inline bool CanTurn_l5c885c(UnkInfesterActor_l5c885c* actor) {
    return actor && actor->animation && !fn_710117b348(actor->animation, fn_7100d2b3a8());
}

static inline bool IsReady_l5c885c(UnkInfesterAI_l5c885c* ai) {
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005ca678()) && !ai->field_0x146dd;
}

// Whether `value` is within `reach` of `center`.
static inline bool IsInReach_l5c885c(f32 value, f32 center, f32 reach) {
    return center - reach <= value && center + reach >= value;
}

// A kind 5 parameter block.
static inline void InitKind5_l5c885c(UnkParams* params) {
    __builtin_memset(params->field_0x8, 0, 13);
    params->field_0x30 = 0;
    __builtin_memset(params->field_0x20, 0, 16);
    params->vtable = g_unk_7101a25b10 + 2;
    params->field_0x39 = 0;
    params->field_0x3b = 0;
    params->field_0x3d = 0;
    params->field_0x34 = 5;
    params->field_0x18 = 0;
    params->field_0x1c = 1;
}

// CLEANUP(steering): fixed-store: the parameter block built inline, its first members zeroed in one run
u32 fn_71005c885c(UnkInfesterFlee_l5c885c* self, f32 dt) {
    if (self->waiting) {
        void* movement = self->actor->field_0x218;
        if (movement && fn_71010cc3a4(movement) == 4)
            return 2;
        self->waiting = false;
    }

    char* path = self->ai->path;
    if (fn_710035e53c(path)) {
        bool clockwise = IsPolylineClockwiseXY(reinterpret_cast<const UnkPolyline108_b67a1*>(path));
        bool fleeing = self->field_0x5e;
        self->clockwise = clockwise;
        if (fleeing) {
            if (!self->ai->field_0x1220) {
                self->timer += dt;
                if (!(self->timer >= self->delay))
                    return 2;
                if (IsReacting_l5c885c(self->navigation) || !CanTurn_l5c885c(self->actor))
                    return 2;
                if (fn_71010cc3a4(Movement_l5c885c(self->actor)) == 4)
                    return 2;
                if (IsReady_l5c885c(self->ai)) {
                    UnkParams params;
                    InitKind5_l5c885c(&params);
                    fn_71006f4b0c(self->navigation, &params, 1);
                    UnkSendAction(self->actor->animation, 0xe2ea001660c8ac66, 0xf4061ff25a2163d6, 2,
                                  base::global::timeline::AllLayers().bits);
                }
                return 2;
            }
            if (fn_71010cc3a4(Movement_l5c885c(self->actor)) != 4 && self->clockwise)
                Flee_l5c885c(self, 0);
            self->timer = 0.0f;
            return 2;
        }
    } else {
        self->field_0x5e = false;
        self->clockwise = true;
    }

    self->reached = false;
    UnkInfesterMovement_l5c885c* movement = Movement_l5c885c(self->actor);
    if (fn_71010cc3a4(movement) != 4)
        Flee_l5c885c(self, 1);
    if (self->field_0x5a)
        self->reached = true;
    self->bounds = fn_71010cc3a4(movement) == 1 ? &movement->bounds : nullptr;
    if (self->bounds == nullptr)
        return 2;

    {
        CVector2D at;
        fn_710007b430(&at, &self->target);
        f32 reach = self->reach;
        if (IsInReach_l5c885c(self->bounds->x, at.x, reach) && IsInReach_l5c885c(self->bounds->y, at.y, reach))
            self->reached = true;
    }
    if (self->reached && !IsReacting_l5c885c(self->navigation) && IsReady_l5c885c(self->ai) &&
        CanTurn_l5c885c(self->actor)) {
        UnkParams params;
        InitKind5_l5c885c(&params);
        fn_71006f4b0c(self->navigation, &params, 1);
        UnkSendAction(self->actor->animation, 0xe2ea001660c8ac66, 0xf4061ff25a2163d6, 2,
                      base::global::timeline::AllLayers().bits);
    }
    if (self->field_0x5c && self->reached)
        return 5;
    return 2;
}
