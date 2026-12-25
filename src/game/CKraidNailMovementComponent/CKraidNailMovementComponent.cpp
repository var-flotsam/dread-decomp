// CKraidNailMovementComponent: fn_7100606404 runs the base step (fn_7100ac3108), keeps the
// object at +0x10 cast to its CCharClassKraidNailMovementComponent class at +0x5d8, sets up
// the request at +0x248 with the damage tunable's value at +0x290 of g_tunable_char_class_attack_component (fn_71008c1538),
// copies a unit-static id into +0x300 and sets the word at +0x2fc, like fn_71006051ec
// (CKraidBouncingCreaturesMovementComponent_2.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CProjectileMovement.h"
#include "game/UnkTU1370.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkKraidBouncingCreaturesMovement2;
struct UnkKraidCreatureArg;
struct UnkRequest;

struct UnkKraidNailMovement {
    u8 pad_0x0[0x10];
    ReflectedObject* field_0x10;
    u8 pad_0x18[0x230];
    UnkRequest* field_0x248[1];
    u8 pad_0x250[0xac];
    u32 field_0x2fc;
    CStrId field_0x300;
    u8 pad_0x308[0x2d0];
    ReflectedObject* field_0x5d8;
};

extern CStrId g_unk_71726f4338 __attribute__((visibility("hidden")));

struct UnkTunable_7100606404 {
    u8 pad_0x0[0x290];
    f32 field_0x290;  // 0x290
};

bool CKraidNailMovementComponent_CacheCharClassAndSetSpinningNailsDamage(UnkKraidNailMovement* self, UnkKraidCreatureArg* arg) {
    bool result = fn_7100ac3108(reinterpret_cast<UnkKraidBouncingCreaturesMovement2*>(self), arg);
    ReflectedObject* obj = self->field_0x10;
    self->field_0x5d8 = obj && fn_710009d50c(obj->refl_GetDynamicClass(), fn_7100602d44()) ? obj : nullptr;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(self->field_0x248),
                  reinterpret_cast<const UnkTunable_7100606404*>(&g_tunable_char_class_attack_component)->field_0x290);
    self->field_0x300 = g_unk_71726f4338;
    self->field_0x2fc = 0x4000000;
    return result;
}
