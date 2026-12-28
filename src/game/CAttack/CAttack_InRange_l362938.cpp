// CAttack unit: whether the target is within the AI component's range of the owner, given
// a minimum value on the owner's object at +0x218.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "reflected/CCharClassAIComponent.h"
#include "base/reflection/CClass.h"

struct Unk0_7100362938 {
    void** vtable;
    u8 pad_0x8[0x8];
    base::reflection::ReflectedObject* field_0x10;  // 0x10

    // vtable slot 0x670: a distance.
    f32 vf_0x670() {
        return reinterpret_cast<f32 (*)(Unk0_7100362938*)>(vtable[0x670 / 8])(this);
    }
};

struct UnkAttackLimit_7100362938 {
    u8 pad_0x0[0x118];
    f32 field_0x118;  // 0x118
};

struct UnkAttack_7100362938 {
    u8 pad_0x0[0x8];
    UnkActor* field_0x8;  // 0x8
};

bool fn_7100362938(UnkAttack_7100362938* self) {
    Unk0_7100362938* ai = static_cast<Unk0_7100362938*>(self->field_0x8->field_0x240);
    base::reflection::ReflectedObject* cls = nullptr;
    if (ai) {
        base::reflection::ReflectedObject* obj = ai->field_0x10;
        if (obj)
            cls = fn_710009d50c(obj->refl_GetDynamicClass(), fn_7100408b2c()) ? obj : nullptr;
    }
    UnkActor* owner = self->field_0x8;
    if (!owner)
        return false;
    UnkAttackLimit_7100362938* limit = static_cast<UnkAttackLimit_7100362938*>(owner->field_0x218);
    UnkActor* target = fn_7100d7c990(owner);
    if (!ai || !cls || !limit)
        return false;
    f32 range = ai->vf_0x670();
    if (!(limit->field_0x118 < 0.001f)) {
        f32 rangeSq = range * range;
        owner = self->field_0x8;
        f32 oz = owner->field_0x64;
        f32 oy = owner->field_0x54;
        f32 ox = owner->field_0x44;
        f32 tz = target->field_0x64;
        f32 ty = target->field_0x54;
        f32 tx = target->field_0x44;
        f32 dx = tx - ox;
        f32 dy = ty - oy;
        f32 dz = tz - oz;
        if (!(dx * dx + dy * dy + dz * dz > rangeSq))
            return true;
    }
    return false;
}
