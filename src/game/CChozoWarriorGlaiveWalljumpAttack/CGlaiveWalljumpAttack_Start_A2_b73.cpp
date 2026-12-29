// CChozoWarriorGlaiveWalljumpAttack's unit (tools/tu_map.py): the attack's start. After the base start
// (fn_71003608ac), when the owner's (+0x8) AI (+0x240) is a CChozoWarriorAIComponent and the owner has an
// effect sink (+0x218), hands the sink a kind-3 parameter block and has the AI pick a string id for the
// negated facing x (fn_710049c2f4; the id is dropped). Then hooks the callback fn_7100496570 (link at +0x48,
// handle at +0x60) up to the object the owner tracks (+0x220), as
// src/game/CChozoWarriorXGlaiveSpinAttack/UnkAttackTrackLink_b54.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkAttackBase;
struct UnkEffectSink;
void fn_7100496570();

struct UnkWalljumpParams_A2_b73 {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    base::math::CVector3D field_0x18;
    bool field_0x24;
    u8 pad_0x25[3];
    base::math::CVector3D field_0x28;
    bool field_0x34;
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkWalljumpLink_A2_b73 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkWalljumpStart_A2_b73 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x38];
    UnkWalljumpLink_A2_b73 link;  // 0x48
    UnkWeakRef handle;        // 0x60
};

// Takes `link` off the object the attack's handle refers to, then drops the handle.
static inline void WalljumpDetachLink(UnkWalljumpStart_A2_b73* self, UnkWalljumpLink_A2_b73* link) {
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        ResetRef(&self->handle.handle);
    }
}

void fn_71004954d4(UnkWalljumpStart_A2_b73* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (ai) {
        UnkEffectSink* sink = static_cast<UnkEffectSink*>(self->owner->field_0x218);
        if (fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100497f2c()) && sink) {
            UnkWalljumpParams_A2_b73 params;
            params.field_0xc = 0;
            params.field_0x14 = 0;
            params.field_0x18 = base::math::CVector3D{};
            params.field_0x24 = false;
            params.field_0x28 = base::math::CVector3D{};
            params.field_0x34 = false;
            params.vtable = g_unk_7101a2e208 + 2;
            params.field_0x3d = 0;
            params.field_0x38 = 3;
            fn_71010c7e6c(sink, &params, 1);
            const base::math::Matrix44& m =
                fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
            fn_710049c2f4(ai, -m.m[2]);
        }
    }
    UnkWalljumpLink_A2_b73* link = &self->link;
    link->context = self;
    link->callback = fn_7100496570;
    UnkWeakTarget* track = static_cast<UnkWeakTarget*>(self->owner->field_0x220);
    WalljumpDetachLink(self, link);
    if (!track)
        return;
    fn_7100316018(track, &self->handle);
    fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
}
