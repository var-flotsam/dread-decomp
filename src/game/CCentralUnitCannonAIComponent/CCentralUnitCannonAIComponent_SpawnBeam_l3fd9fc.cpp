// CCentralUnitCannonAIComponent's unit: spawns the cannon's beam actor, places it at the model's muzzle node
// (else at the owner, facing its z axis) and starts its beam movement component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkActorDefFactory;
struct UnkPowerUpLifeEntry_b52;
struct UnkEntity;

struct alignas(8) UnkPowerUpLifeType_b52 {
    u32 id;
};

struct UnkCannonAI_l3fd9fc {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146cc - 0x38];
    u32 area;  // 0x146cc
};

struct UnkCannonBeam_l3fd9fc {
    void** vtable;

    void SetPosition(const base::math::Vector3& position, bool flag) {
        reinterpret_cast<void (*)(UnkCannonBeam_l3fd9fc*, const base::math::Vector3&, bool)>(vtable[0xd0 / 8])(this, position, flag);
    }
    void SetAngle(const base::math::Vector3& angle, bool flag) {
        reinterpret_cast<void (*)(UnkCannonBeam_l3fd9fc*, const base::math::Vector3&, bool)>(vtable[0xd8 / 8])(this, angle, flag);
    }
};

struct UnkBeamMovement_l3fd9fc {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x28];
    base::math::Vector3 direction;  // 0x40

    void vf_0x290(UnkActor* owner) {
        reinterpret_cast<void (*)(UnkBeamMovement_l3fd9fc*, UnkActor*)>(vtable[0x290 / 8])(this, owner);
    }
    void vf_0x2c0() { reinterpret_cast<void (*)(UnkBeamMovement_l3fd9fc*)>(vtable[0x2c0 / 8])(this); }
};

struct UnkRefl_fn_71003fe0f8;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71003fe0f8>(void*);

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726c3108;
extern const u64 g_unk_71016493c8;

void fn_71004005c8(UnkBeamMovement_l3fd9fc* movement, u32 area);

bool fn_71003fd9fc(UnkCannonAI_l3fd9fc* self) {
    UnkPowerUpLifeType_b52 type;
    UnkActorDefFactory* factory = g_unk_71726a0220;
    ++g_unk_71726c3108.data->reads;
    const char* text = reinterpret_cast<const char*>(&g_unk_71726c3108.data->String());
    u32 type_id = g_unk_7172a0ba48;
    type.id = type_id;
    auto* beam = reinterpret_cast<UnkCannonBeam_l3fd9fc*>(
        fn_710119438c(factory, text, &g_unk_71726c3108, type, nullptr));
    if (!beam)
        return false;

    UnkActor* owner = self->owner;
    base::math::Vector3 position(owner->field_0x44, owner->field_0x54, owner->field_0x64);
    const base::math::Matrix44& transform =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
    base::math::Vector3 direction(transform.m[2], transform.m[6], transform.m[10]);
    base::math::Matrix44 muzzle = {};
    muzzle.m[15] = 1.0f;
    muzzle.m[10] = 1.0f;
    muzzle.m[5] = 1.0f;
    muzzle.m[0] = 1.0f;
    if (fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_71016493c8, &muzzle, 0)) {
        position = base::math::Vector3(muzzle.m[3], muzzle.m[7], muzzle.m[11]);
        direction = base::math::Vector3(muzzle.m[0], muzzle.m[4], muzzle.m[8]);
    }
    // fn_710007a7f0 reads the direction in place (UnkTU54.h declares it by value).
    base::math::Vector3 angle =
        reinterpret_cast<base::math::Vector3 (*)(const base::math::Vector3&)>(fn_710007a7f0)(direction);
    beam->SetPosition(position, true);
    beam->SetAngle(angle, true);

    auto* movement = reinterpret_cast<UnkBeamMovement_l3fd9fc*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_71003fe0f8>(beam));
    if (!movement)
        return false;
    ReflectedObject* char_class = movement->char_class;
    if (!char_class || !fn_710009d50c(char_class->refl_GetDynamicClass(), fn_7100400d04()))
        return false;
    movement->direction = direction;
    movement->vf_0x290(self->owner);
    fn_71004005c8(movement, self->area);
    movement->vf_0x2c0();
    return true;
}
