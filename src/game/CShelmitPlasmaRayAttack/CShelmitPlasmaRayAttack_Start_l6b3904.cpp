// CShelmitPlasmaRayAttack's unit: the attack's start. Listens to the owner's animation, clears the ray's state and
// keeps the owner's pose; then, by the Shelmit AI's mode, picks the first state and plays its action: turning
// towards the target when it is behind, aiming, or firing at once.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CShelmitAIComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkPlasmaRayAttack_ovb0126;
struct UnkPlasmaRayNav_ovb0126;
void fn_71006b430c(UnkPlasmaRayAttack_ovb0126* self);
void CShelmitPlasmaRayAttack_SendNavigationParamsByTargetXDistance(UnkPlasmaRayNav_ovb0126* self, bool flag);
void fn_71006b6db0();

// The directions for an owner looking forward and backward.
struct UnkPlasmaRayKey_ovb0126 {
    u8 bytes[12];
};
extern const UnkPlasmaRayKey_ovb0126 g_unk_710164a6d0 __attribute__((visibility("hidden")));
extern const UnkPlasmaRayKey_ovb0126 g_unk_710164a6dc __attribute__((visibility("hidden")));

// A direction that may be unset: its value and flag.
struct UnkOptVec3Data_l6b3904 {
    Vector3 value;
    bool set;

    void Set(const Vector3& v) {
        value = v;
        set = true;
    }
    void Clear() {
        value = Vector3(0.0f, 0.0f, 0.0f);
        set = false;
    }
};

// The optional wrapper: constructing it clears the value and the flag (up to the flag, 13 bytes).
struct UnkOptVec3_l6b3904 : UnkOptVec3Data_l6b3904 {
    UnkOptVec3_l6b3904() : UnkOptVec3Data_l6b3904() {}
};

// The block handed to the movement (fn_71010c7e6c) to stop it (kind 3).
struct UnkStopParams_l6b3904 {
    void** vtable;
    u32 field_0x8;
    bool field_0xc;
    u8 pad_0xd[7];
    bool field_0x14;
    UnkOptVec3_l6b3904 field_0x18;
    UnkOptVec3_l6b3904 dir;  // 0x28
    u32 kind;                // 0x38
    bool field_0x3c;
    bool field_0x3d;

    UnkStopParams_l6b3904() : field_0xc(false), field_0x14(false), field_0x18(), dir() {
        vtable = g_unk_7101a2e208 + 2;
        field_0x3d = false;
        kind = 3;
    }
};
static_assert(__builtin_offsetof(UnkStopParams_l6b3904, kind) == 0x38, "layout");

// The block handed to the movement to turn it (kind 0).
struct UnkTurnParams_l6b3904 {
    void** vtable;
    u32 field_0x8;
    bool field_0xc;
    u8 pad_0xd[7];
    bool field_0x14;
    UnkOptVec3Data_l6b3904 view;  // 0x18
    UnkOptVec3Data_l6b3904 dir;   // 0x28
    u32 kind;                     // 0x38

    UnkTurnParams_l6b3904() : vtable(g_unk_7101a24b80 + 2), field_0xc(false), field_0x14(false) {
        kind = 0;
        view.Clear();
        dir.Clear();
    }
};

// The block handed to the navigation (fn_71006f4b0c) to turn it.
struct UnkNavTurnParams_l6b3904 {
    void** vtable;
    UnkOptVec3_l6b3904 view;  // 0x8
    u32 field_0x18;
    bool field_0x1c;
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 kind;  // 0x34

    UnkNavTurnParams_l6b3904()
        : vtable(g_unk_7101a24b58 + 2), view(), field_0x1c(false), field_0x20(0), field_0x28(0), field_0x30(false),
          kind(0) {}
};
static_assert(__builtin_offsetof(UnkNavTurnParams_l6b3904, kind) == 0x34, "layout");

struct UnkShelmitAI_l6b3904 {
    u8 pad_0x0[0x14784];
    s32 mode;  // 0x14784
    u8 pad_0x14788[0x10];
    f32 delay;  // 0x14798
};

struct UnkPlasmaRayOwner_l6b3904 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkEffectSink* movement;  // 0x218
    void* animation;          // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* navigation;  // 0x298
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkPlasmaRayListener_l6b3904 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* h = ref.handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        fn_7100316018(animation, &ref);
        fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
    }
};

struct UnkPlasmaRayStart_l6b3904 {
    u8 pad_0x0[0x8];
    UnkPlasmaRayOwner_l6b3904* owner;  // 0x8
    u8 pad_0x10[0x20];
    u32 state;  // 0x30
    u8 pad_0x34[4];
    UnkPlasmaRayListener_l6b3904 listener;  // 0x38
    u64 field_0x58;
    u64 field_0x60;
    u64 field_0x68;
    bool field_0x70;
    bool field_0x71;
    bool field_0x72;
    f32 field_0x74;
    Vector3 pos;    // 0x78
    Vector3 up;     // 0x84
    Vector3 angle;  // 0x90
    u8 pad_0x9c[0xc];
    f32 field_0xa8;
};
static_assert(__builtin_offsetof(UnkPlasmaRayStart_l6b3904, field_0xa8) == 0xa8, "layout");

static inline void* Animation(UnkPlasmaRayOwner_l6b3904* owner) {
    return owner ? owner->animation : nullptr;
}

// The owner's AI component when it is a Shelmit's.
static inline UnkShelmitAI_l6b3904* ShelmitAI(UnkPlasmaRayOwner_l6b3904* owner) {
    ReflectedObject* ai = owner ? owner->ai : nullptr;
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71006b98c0())
               ? reinterpret_cast<UnkShelmitAI_l6b3904*>(ai)
               : nullptr;
}

inline CVector3D Position(const Transform& xform) {
    CVector3D pos = {xform.m[0][3], xform.m[1][3], xform.m[2][3]};
    return pos;
}

inline CVector3D Forward(Transform& xform) {
    const base::math::Matrix44& m = xform.GetMatrix();
    CVector3D forward = {m.m[2], m.m[6], m.m[10]};
    return forward;
}

using base::global::timeline::AllLayers;

// The animation's main track.
static const u64 kMainTrack = 0xf4061ff25a2163d6;

void fn_71006b3904(UnkPlasmaRayStart_l6b3904* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    void* animation = Animation(self->owner);
    UnkShelmitAI_l6b3904* ai = ShelmitAI(self->owner);
    UnkEffectSink* movement = self->owner ? self->owner->movement : nullptr;
    void* navigation = self->owner ? self->owner->navigation : nullptr;
    UnkActor* target = self->owner ? fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner)) : nullptr;

    self->state = 0;
    if (animation) {
        self->listener.context = self;
        self->listener.callback = fn_71006b6db0;
        self->listener.Attach(static_cast<UnkWeakTarget*>(animation));
    }
    self->field_0x60 = 0;
    self->field_0x68 = 0;
    self->field_0x74 = -1.0f;
    self->field_0x58 = 0;
    self->field_0xa8 = -1.0f;
    self->field_0x70 = false;
    self->field_0x71 = false;
    self->field_0x72 = false;
    const base::math::Matrix44& matrix = self->owner->xform.GetMatrix();
    self->up = Vector3(matrix.m[1], matrix.m[5], matrix.m[9]);
    self->angle = self->owner->xform.GetAngle();
    self->pos = self->owner->xform.GetTranslation();
    if (!animation || !ai)
        return;

    switch (fn_71006bc178(reinterpret_cast<UnkShelmitAI_sis*>(ai))) {
    case 0:
        if (ai->delay > 0.001f) {
            self->state = 1;
        } else {
            bool behind = false;
            if (target)
                behind = base::math::Dot(Position(*reinterpret_cast<Transform*>(target->field_0x38)) -
                                             Position(self->owner->xform),
                                         Forward(self->owner->xform)) < 0.0f;
            bool turned = fn_7101178e6c(static_cast<UnkTakumakuComponent*>(animation), 0xc);
            if (behind) {
                bool played;
                if (turned)
                    played = UnkSendAction(animation, 0xc090e2f0ad5a2b0b, kMainTrack, 1, AllLayers().bits);
                else
                    played = UnkSendAction(animation, 0xa1f5d7a15920f615, kMainTrack, 1, AllLayers().bits);
                if (played) {
                    Vector3 view = reinterpret_cast<const Vector3&>(
                        self->owner->xform.GetMatrix().m[2] >= 0.0f ? g_unk_710164a6d0 : g_unk_710164a6dc);
                    if (navigation) {
                        UnkNavTurnParams_l6b3904 params;
                        params.view.Set(view);
                        fn_71006f4b0c(navigation, &params, 0);
                    }
                    if (movement) {
                        UnkTurnParams_l6b3904 params;
                        params.view.Set(view);
                        fn_71010c7e6c(movement, &params, 0);
                    }
                }
            } else if (turned) {
                UnkSendAction(animation, 0x1e8ad946c277aa2d, kMainTrack, 1, AllLayers().bits);
            } else {
                UnkSendAction(animation, 0xdabca2e24e94e2c3, kMainTrack, 1, AllLayers().bits);
            }
            self->state = 2;
        }
        CShelmitPlasmaRayAttack_SendNavigationParamsByTargetXDistance(reinterpret_cast<UnkPlasmaRayNav_ovb0126*>(self), true);
        fn_710117662c(static_cast<UnkActorTarget*>(animation), 8, 1, true, false, -1.0f);
        break;
    case 1:
        fn_71006b430c(reinterpret_cast<UnkPlasmaRayAttack_ovb0126*>(self));
        if (ai->mode == 1) {
            UnkSendAction(animation, 0x058e983ee43b033a, kMainTrack, 1, AllLayers().bits);
            self->state = 7;
        } else {
            self->state = 8;
        }
        if (movement) {
            UnkStopParams_l6b3904 params;
            fn_71010c7e6c(movement, &params, 1);
        }
        break;
    }
}
