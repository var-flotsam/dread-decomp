// CChozoWarriorAIComponent unit: steers the movement's velocity during the wall jump: towards the jump
// target at the current speed while two animations play, straight at it once it passes the target, and
// scaled along x at the jump's end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkVec3fOps.h"
#include "types.h"
#include "UnkStatics_710049d630.h"

using base::global::CStrId;
using base::math::Vector3;

// CChozoWarriorAIComponent's class descriptor among the unit's statics, which its getter (fn_7100497f2c) fills and returns.
static inline const base::reflection::CClass* WarriorClass() {
    fn_7100497f2c();
    return reinterpret_cast<const base::reflection::CClass*>(g_unk_71726d1248.field_0xa0);
}

struct UnkChozoWarriorOwner_l49ccc0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    base::reflection::ReflectedObject* component;  // 0x240

    Vector3 GetPosition() const { return Vector3(x, y, z); }
};

struct UnkChozoWarriorWalljump_l49ccc0 {
    f32 scale;
    Vector3 target;
    Vector3 velocity;
};

struct UnkChozoWarriorAI_l49ccc0 {
    u8 pad_0x0[0x30];
    UnkChozoWarriorOwner_l49ccc0* owner;  // 0x30
    u8 pad_0x38[0x149ac - 0x38];
    UnkChozoWarriorWalljump_l49ccc0 walljump;  // 0x149ac
};

struct UnkChozoWarriorMovement_l49ccc0 {
    u8 pad_0x0[0x6c];
    Vector3 velocity;
};

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

void fn_710049ccc0(UnkChozoWarriorAI_l49ccc0* self, UnkChozoWarriorMovement_l49ccc0* movement) {
    UnkChozoWarriorOwner_l49ccc0* owner = self->owner;
    base::reflection::ReflectedObject* component = owner->component;
    if (!component)
        return;
    UnkAnimationComponent* animation = owner->animation;
    bool isWarrior = fn_710009d50c(component->refl_GetDynamicClass(), WarriorClass());
    if (!animation || !isWarrior)
        return;
    Vector3 velocity = movement->velocity;
    UnkChozoWarriorWalljump_l49ccc0& jump = self->walljump;
    if (fn_710117ae38(animation, 0x509577d016e982c2, false) ||
        fn_710117ae38(animation, 0xd8d3b1ea0614633a, false)) {
        const Vector3 direction = Normalized(jump.target - self->owner->GetPosition());
        jump.velocity = Length(velocity) * direction;
        velocity = jump.velocity;
    } else if (fn_710117ae38(animation, 0x318c3cc91bcee66f, false)) {
        velocity = jump.velocity;
        if (Dot(jump.target - (self->owner->GetPosition() + velocity), velocity) < 0.0f)
            velocity = jump.target - self->owner->GetPosition();
    } else {
        bool ending;
        {
            CStrId name("attack_walljump_end", true);
            ending = CAnimationComponent_IsPlayingActionNameContaining(
                         reinterpret_cast<UnkStruct_710117af10*>(animation),
                         reinterpret_cast<UnkCls_710117af10**>(&name), false) ||
                     fn_710117ae38(animation, 0x6dda625e7c0919e0, false);
        }
        if (!ending)
            return;
        const f32 speed = velocity.x;
        velocity.x = jump.scale * speed;
    }
    movement->velocity = velocity;
}
