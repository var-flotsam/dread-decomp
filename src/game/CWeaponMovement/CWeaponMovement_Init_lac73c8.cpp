// CWeaponMovement unit: the movement's set-up. After the base set-up it caches its character class,
// fills the damage description from it and copies it into the last-damage description.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCentralUnitCannonBeamMovementComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/UnkTU1370.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

bool fn_71010d0b00(char* s);

struct UnkWeaponCharClass_lac73c8 : ReflectedObject {
    u8 pad_0x8[0x60];
    CRntString damage_name;  // 0x68
    u8 pad_0x98[0x30];
    u32 field_0xc8;
    u32 field_0xcc;
    u32 field_0xd0;
    u8 pad_0xd4[0x14];
    u32 field_0xe8;
};
static_assert(__builtin_offsetof(UnkWeaponCharClass_lac73c8, field_0xe8) == 0xe8, "layout");

struct UnkWeaponDamage_lac73c8 {
    u8 pad_0x0[0x1c];
    u32 field_0x1c;
    u8 pad_0x20[0x90];
    u32 field_0xb0;
    u32 field_0xb4;
    CStrId name;  // 0xb8
    u8 pad_0xc0[0x8];
    u32 field_0xc8;
    u8 pad_0xcc[0x34];
};
static_assert(sizeof(UnkWeaponDamage_lac73c8) == 0x100, "layout");

struct UnkWeaponMovement_lac73c8 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class_object;  // 0x10
    u8 pad_0x18[0x230];
    UnkWeaponDamage_lac73c8 damage;       // 0x248
    UnkWeaponDamage_lac73c8 last_damage;  // 0x348
    u8 pad_0x448[0x30];
    UnkWeaponCharClass_lac73c8* char_class;  // 0x478
};
static_assert(__builtin_offsetof(UnkWeaponMovement_lac73c8, char_class) == 0x478, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100ac73c8(UnkWeaponMovement_lac73c8* self) {
    bool result = fn_71010d0b00(reinterpret_cast<char*>(self));

    ReflectedObject* obj = self->char_class_object;
    self->char_class = static_cast<UnkWeaponCharClass_lac73c8*>(
        obj && fn_710009d50c(obj->refl_GetDynamicClass(), fn_7100ab25ec()) ? obj : nullptr);

    const CRntString& name = self->char_class->damage_name;
    if (name.data && name.data[0]) {
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&self->damage),
                      fn_7100789f5c(&static_cast<const CStrId&>(CStrId(name, true))));
        self->damage.name.ReleaseAndTake(CStrId(self->char_class->damage_name, true));
    }

    UnkWeaponCharClass_lac73c8* char_class = self->char_class;
    self->damage.field_0xb4 = char_class->field_0xc8;
    self->damage.field_0xb0 = char_class->field_0xcc;
    self->damage.field_0xc8 = char_class->field_0xd0;
    self->damage.field_0x1c = char_class->field_0xe8;
    fn_7100400364(reinterpret_cast<UnkWeaponDamage_ovb0054*>(&self->last_damage),
                  reinterpret_cast<const UnkWeaponDamage_ovb0054*>(&self->damage));
    return result;
}
