// CSluggerSpitAttack unit: the attack's start. Listens to the owner's animation, picks the facing from the
// owner's matrix, hands it to the owner's facing and effect sink, then aims.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CSluggerSpitAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game/nn/time.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

using base::math::CVector3D;
extern const CVector3D g_unk_710164a740 __attribute__((visibility("hidden")));  // facing right
extern const CVector3D g_unk_710164a74c __attribute__((visibility("hidden")));  // facing left

struct UnkSluggerOwner_l6c0b98 {
    u8 pad_0x0[0x38];
    u8 pad_0x38[0x218 - 0x38];
    UnkEffectSink* sink;       // 0x218
    UnkWeakTarget* animation;  // 0x220
    u8 pad_0x228[0x298 - 0x228];
    void* facing;  // 0x298
};
static_assert(__builtin_offsetof(UnkSluggerOwner_l6c0b98, facing) == 0x298, "facing");

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkSluggerLink_l6c0b98 {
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

struct UnkSluggerStart_l6c0b98 {
    void** vtable;
    UnkSluggerOwner_l6c0b98* owner;  // 0x8
    u8 pad_0x10[0x20];
    u32 state;  // 0x30
    u8 pad_0x34[4];
    UnkSluggerLink_l6c0b98 link;  // 0x38
    f32 field_0x58;
    u8 pad_0x5c[0xe0 - 0x5c];
    UnkRefObject* field_0xe0;

    // vtable slot 0xb0: the name of the attack's animation.
    const CStrId* AnimationName() {
        return reinterpret_cast<const CStrId* (*)(UnkSluggerStart_l6c0b98*)>(vtable[0xb0 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkSluggerStart_l6c0b98, field_0xe0) == 0xe0, "field_0xe0");

template <class T>
struct UnkOpt_l6c0b98 {
    T value;
    bool has;
};

// The kind-5 facing block for the owner's +0x298 (fn_71006f4b0c).
struct UnkFacingParams_l6c0b98 {
    void** vtable;
    UnkOpt_l6c0b98<base::math::Vector3> dir;  // 0x8
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20[2];
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 field_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

// The block sent to the effect sink (vtable g_unk_7101a24b80, kind 0).
struct UnkSinkParams_l6c0b98 {
    void** vtable;
    UnkOpt_l6c0b98<u32> field_0x8;
    UnkOpt_l6c0b98<f32> field_0x10;
    UnkOpt_l6c0b98<base::math::Vector3> field_0x18;
    UnkOpt_l6c0b98<base::math::Vector3> field_0x28;
    u32 kind;  // 0x38
};

// The part of the string data read here: a 64-bit key at 0x30.
struct UnkStringKey_l6c0b98 {
    u8 pad_0x0[0x30];
    void* key;
};

struct UnkSluggerSpitAttackReset;
u32 fn_71006c4214(char* p0, char* p1);
void fn_71006c0930(UnkSluggerSpitAttackReset* self);

// The owner as the attack base holds it, and its transform.
static inline UnkActor* OwnerActor_l6c0b98(UnkSluggerStart_l6c0b98* self) {
    return reinterpret_cast<UnkAttackBase*>(self)->field_0x8;
}
static inline Transform* OwnerTransform_l6c0b98(UnkSluggerStart_l6c0b98* self) {
    return reinterpret_cast<Transform*>(OwnerActor_l6c0b98(self)->field_0x38);
}

void fn_71006c0b98(UnkSluggerStart_l6c0b98* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    UnkSluggerOwner_l6c0b98* owner = self->owner;
    self->state = 1;
    UnkWeakTarget* animation = owner ? owner->animation : nullptr;
    if (animation) {
        self->link.context = self;
        self->link.callback = reinterpret_cast<void (*)()>(fn_71006c4214);
        self->link.Attach(animation);
    }
    base::math::Vector3 angles = OwnerTransform_l6c0b98(self)->GetAngle();

    const CVector3D& side = OwnerTransform_l6c0b98(self)->GetMatrix().m[2] >= 0.0f ? g_unk_710164a740 : g_unk_710164a74c;
    base::math::Vector3 dir = reinterpret_cast<const base::math::Vector3&>(side);
    const CStrId* name = self->AnimationName();
    void* entry = fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                reinterpret_cast<const UnkStringKey_l6c0b98*>(name->data)->key);
    if (entry) {
        const base::reflection::CClass* turn_track = fn_7100d2b3a8();
        if (fn_710006ba58(static_cast<u8*>(entry) + 0x170, turn_track)) {
            dir.x = -dir.x;
            dir.y = -dir.y;
            dir.z = -dir.z;
            angles.y = -angles.y;
        }
    }

    if (void* facing = self->owner ? self->owner->facing : nullptr) {
        UnkFacingParams_l6c0b98 params;
        params.field_0x1c = 0;
        params.field_0x20[0] = 0;
        params.field_0x20[1] = 0;
        params.field_0x30 = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        params.dir.value = dir;
        params.dir.has = true;
        params.field_0x38 = 1;
        params.field_0x39 = 1;
        fn_71006f4b0c(facing, &params, 1);
    }
    if (UnkEffectSink* sink = self->owner ? self->owner->sink : nullptr) {
        UnkSinkParams_l6c0b98 params;
        params.vtable = g_unk_7101a24b80 + 2;
        params.field_0x8.has = false;
        params.field_0x10.has = false;
        params.kind = 0;
        __builtin_memset(&params.field_0x18, 0, 13);
        __builtin_memset(&params.field_0x28, 0, 13);
        params.field_0x18.value = dir;
        params.field_0x18.has = true;
        fn_71010c7e6c(sink, &params, 0);
    }

    self->field_0x58 = -1.0f;
    ResetRef(&self->field_0xe0);
    fn_71006c0930(reinterpret_cast<UnkSluggerSpitAttackReset*>(self));
    fn_71006c0e38(reinterpret_cast<UnkSluggerSpitAttack_b46a2*>(self), true, &angles);
}
