// Unit 1450: resets the target's matrix, turns its transform a quarter turn towards the side it faces, then
// builds a movement state request and stores it in the caller's reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/reflection/UnkReflValue.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkXformNode.h"
#include "types.h"
#include <algorithm>
#include <cmath>

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkRequestBase_l97f71c {
    void* vtable;
    UnkRequestBase_l97f71c() { vtable = g_unk_7101a22cb8 + 2; }
};

struct UnkStateRequest_l97f71c : UnkRequestBase_l97f71c {
    ActionInsertRequest params;  // 0x8
    u32 mode;                    // 0x38
    base::math::Vector3 speed;   // 0x3c

    explicit UnkStateRequest_l97f71c(void* state_vtable)
        : params(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                 base::global::timeline::AllLayers().bits) {
        mode = 3;
        speed.x = 0.0f;
        speed.y = 0.0f;
        speed.z = 0.0f;
        vtable = state_vtable;
    }
    // The reflected class (the first virtual function).
    const CType* GetClass() { return (*reinterpret_cast<const CType* (**)(UnkStateRequest_l97f71c*)>(vtable))(this); }
};
static_assert(sizeof(UnkStateRequest_l97f71c) == 0x48, "layout");

struct UnkOwnerState_l97f71c {
    u8 pad_0x0[0x360];
    u8 field_0x360;
};

struct UnkOwner_l97f71c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkStruct_710117af10* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkOwnerState_l97f71c* state;  // 0x2b0
};
static_assert(__builtin_offsetof(UnkOwner_l97f71c, state) == 0x2b0, "layout");

struct UnkMovement_l97f71c {
    u8 pad_0x0[0x30];
    UnkOwner_l97f71c* owner;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool moving;  // 0xf9
    u8 pad_0xfa[0x1d8 - 0xfa];
    base::math::Vector3 velocity;  // 0x1d8
};
static_assert(__builtin_offsetof(UnkMovement_l97f71c, velocity) == 0x1d8, "layout");

struct UnkMoveContext_l97f71c {
    u8 pad_0x0[0x38];
    UnkMovement_l97f71c* movement;  // 0x38
};

struct UnkMoveHolder_l97f71c {
    u8 pad_0x0[0x8];
    UnkMoveContext_l97f71c* context;  // 0x8
};

struct UnkMoveStep_l97f71c {
    u8 pad_0x0[0x8];
    UnkMoveHolder_l97f71c* holder;  // 0x8
    s32 mode;                       // 0x10
};

struct UnkMoveTarget_l97f71c {
    u8 pad_0x0[0x78];
    base::math::Matrix44 matrix;  // 0x78
    Transform xform;              // 0xb8
};
static_assert(__builtin_offsetof(UnkMoveTarget_l97f71c, xform) == 0xb8, "layout");

static inline const CStrId& IdAt(u32 offset) {
    return *reinterpret_cast<const CStrId*>(reinterpret_cast<const char*>(&GameManagerIdTable()) + offset);
}

static inline f32 Sign(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

static inline bool IsPlaying(UnkStruct_710117af10* animation, const CStrId& name) {
    return CAnimationComponent_IsPlayingActionNameContaining(
        animation, reinterpret_cast<UnkCls_710117af10**>(const_cast<CStrId*>(&name)), false);
}

// Stores the request with its dynamic type in the reflected value: in place when the value already holds a
// compatible type, else by resetting and rebuilding it.
// CLEANUP(steering): offset-cast: the type's copy-assign slot, read before the value is copied
static inline void Store(UnkReflValue* value, UnkStateRequest_l97f71c* request) {
    const CType* t = request->GetClass();
    const CType* cur = value->type;
    if (cur && value->by_reference == 0 &&
        (cur == t ? *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(t) + 0x48) != nullptr
                  : fn_710009d52c(t, cur))) {
        fn_71000a1cc8(value, t, request);
    } else {
        fn_71000a1c60(value);
        fn_71000a18d4(value, t, request, false);
    }
}

// CLEANUP(steering): offset-cast: through Store, the read of the type's copy-assign slot
void fn_710097f71c(UnkMoveStep_l97f71c* self, UnkMoveTarget_l97f71c* target, UnkReflValue* value) {
    UnkMovement_l97f71c* movement = self->holder->context->movement;
    UnkOwner_l97f71c* owner = movement->owner;
    UnkStruct_710117af10* animation = owner->animation;
    UnkOwnerState_l97f71c* state = owner->state;

    base::math::Matrix44& m = target->matrix;
    for (s32 i = 0; i < 16; i++)
        m.m[i] = 0.0f;
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    f32 yaw = Sign(target->xform.GetMatrix().m[2]) * 1.5707964f;
    target->xform.SetAngle(base::math::Vector3(0.0f, yaw, 0.0f));

    if (movement->moving) {
        UnkStateRequest_l97f71c request(g_unk_7101a22ce8 + 0x10);
        request.params.insertFlags.bits |= 1;
        const base::math::Matrix44& orientation = owner->xform.GetMatrix();
        auto tmp1 = (2 == self->mode);
        if (1 ^ tmp1) {
            request.params.action = GameManagerIdTable().field_0xfd0.data->Key();
            request.params.insertFlags.bits |= 0x80;
            request.params.time = g_action_blend_time_zero;
        } else {
            f32 up = orientation.m[5];
            auto tmp = (0.98f < up);
            switch ((tmp & (0 == state->field_0x360))) {
            case 0:
                request.params.action = GameManagerIdTable().field_0xfd0.data->Key();
                request.params.time = ActionBlendTime{kNoBoneMask, {0.06f, kAnimTimeSeconds}};
                break;
            default:
                request.params.action = IdAt(0x1228).data->Key();
                request.params.insertFlags.bits |= 2;
            }
        }
        request.mode = 1;
        f32 limit = fn_71009e754c(reinterpret_cast<UnkMove_b152*>(movement)) * 2.0f;
        request.speed = movement->velocity;
        request.speed.x = Sign(request.speed.x) * std::min(std::fabs(request.speed.x), limit);
        request.params.insertFlags.bits |= 8;
        Store(value, &request);
    } else if (fn_71009e6f9c(reinterpret_cast<UnkHelper*>(movement))) {
        UnkStateRequest_l97f71c request(g_unk_7101a22d18 + 2);
        bool playing = IsPlaying(animation, IdAt(0x20a0)) || IsPlaying(animation, IdAt(0x2518));
        request.params.action = (playing ? IdAt(0x1d98) : GameManagerIdTable().field_0x1d78).data->Key();
        request.params.insertFlags.bits |= 2;
        request.params.insertFlags.bits |= 8;
        Store(value, &request);
    }
}
