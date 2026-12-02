#include "types.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "reflected/CCharClassAIComponent.h"
#include "base/reflection/CClass.h"

struct Unk0_7100436b7c {
    void** vtable;
    u8 pad_0x8[0x8];
    base::reflection::ReflectedObject* field_0x10;  // 0x10

    // vtable slot 0x670: a distance.
    f32 vf_0x670() {
        return reinterpret_cast<f32 (*)(Unk0_7100436b7c*)>(vtable[0x670 / 8])(this);
    }
};

struct UnkKiStrikeAttack_7100436b7c {
    u8 pad_0x0[0x8];
    UnkActor* field_0x8;  // 0x8
};

// Whether the target is within the AI component's distance (vf_0x670) of the owner; false when the
// owner has no AI component or its object at +0x10 is not a CCharClassAIComponent.
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100436b7c(UnkKiStrikeAttack_7100436b7c* self) {
    Unk0_7100436b7c* ai = static_cast<Unk0_7100436b7c*>(self->field_0x8->field_0x240);
    base::reflection::ReflectedObject* cls = nullptr;
    if (ai) {
        base::reflection::ReflectedObject* obj = ai->field_0x10;
        if (obj)
            cls = fn_710009d50c(obj->refl_GetDynamicClass(), fn_7100408b2c()) ? obj : nullptr;
    }
    UnkActor* owner = self->field_0x8;
    UnkActor* target = owner ? fn_7100d7c990(owner) : nullptr;
    if (!ai || !cls)
        return false;
    f32 range = ai->vf_0x670();
    owner = self->field_0x8;
    f32 tx = target->field_0x44;
    f32 ty = target->field_0x54;
    f32 tz = target->field_0x64;
    f32 ox = owner->field_0x44;
    f32 oy = owner->field_0x54;
    f32 oz = owner->field_0x64;
    f32 dx = tx - ox;
    f32 dy = ty - oy;
    f32 dz = tz - oz;
    return !(dx * dx + dy * dy + dz * dz > range * range);
}
