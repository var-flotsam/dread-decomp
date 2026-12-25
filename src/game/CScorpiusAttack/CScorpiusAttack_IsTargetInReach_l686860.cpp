// CScorpiusAttack's unit: whether the target is within the reach the attack's component reports,
// measured from the Scorpius AI's limit, when the owner faces that limit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkScorpiusReach_l686860 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual f32 vf_0x30(UnkActor* actor);
};

struct UnkScorpiusAttack_l686860 {
    u8 pad_0x0[8];
    UnkActor* actor;  // 0x8
    u8 pad_0x10[0x18];
    UnkScorpiusReach_l686860* reach;  // 0x28
};

bool fn_7100686860(UnkScorpiusAttack_l686860* self) {
    using base::reflection::ReflectedObject;
    auto* ai = static_cast<ReflectedObject*>(self->actor->field_0x240);
    if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100690c74()))
        ai = nullptr;
    f32 second = 0.0f;
    f32 first = 0.0f;
    using Get = void (*)(ReflectedObject*, f32*, f32*);
    (*reinterpret_cast<Get**>(ai))[0x5e0 / 8](ai, &second, &first);
    f32 x = self->actor->field_0x44;
    f32 facing = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&self->actor->field_0x38)).m[2];
    bool right = facing > 0.0f;
    if ((!right && first <= x) || (x <= first && right)) {
        f32 d = fn_7100d7c990(self->actor)->field_0x44 - first;
        f32 distance = first < second ? -d : d;
        return distance <= self->reach->vf_0x30(self->actor);
    }
    return false;
}
