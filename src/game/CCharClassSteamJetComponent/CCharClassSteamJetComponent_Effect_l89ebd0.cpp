// CCharClassSteamJetComponent unit (tools/tu_map.py, unit 1350): picks up the owner's effect object, (re)creates
// the steam jet's main effect from the description's path for its strength band, then the two others.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CFXComponent.h"
#include "game/UnkSwitchObject.h"
#include "types.h"

struct UnkObject;
struct UnkSteamJet_ovb0008;
struct UnkSteamJetEffects_A4_b75;

void fn_710089f634(UnkSteamJetEffects_A4_b75* self);
void fn_710089f55c(UnkSteamJetEffects_A4_b75* self);

struct UnkSteamJetFxOwner_l89ebd0 {
    u8 pad_0x0[0x280];
    void* fx;  // 0x280
};

struct UnkSteamJetFxDesc_l89ebd0 {
    u8 pad_0x0[0x70];
    base::global::CStrId path_150;  // 0x70
    base::global::CStrId path_250;  // 0x78
    base::global::CStrId path_350;  // 0x80
    base::global::CStrId path_450;  // 0x88
    base::global::CStrId path_max;  // 0x90
};

struct UnkSteamJetFx_l89ebd0 {
    u8 pad_0x0[0x30];
    UnkSteamJetFxOwner_l89ebd0* owner;  // 0x30
    u8 pad_0x38[0xbac];
    f32 strength;  // 0xbe4
    u8 pad_0xbe8[0x68];
    void* object;  // 0xc50
    char* effect;  // 0xc58
    u8 pad_0xc60[0x18];
    UnkSteamJetFxDesc_l89ebd0* desc;  // 0xc78
};
static_assert(__builtin_offsetof(UnkSteamJetFx_l89ebd0, desc) == 0xc78, "UnkSteamJetFx_l89ebd0 layout");


// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710089ebd0(UnkSteamJet_ovb0008* jet) {
    UnkSteamJetFx_l89ebd0* self = reinterpret_cast<UnkSteamJetFx_l89ebd0*>(jet);
    if (!self->owner) {
        self->object = nullptr;
        return;
    }
    self->object = self->owner->fx;
    if (!self->object)
        return;

    if (self->effect) {
        fn_7101153c6c(self->object, self->effect);
        self->effect = nullptr;
    }

    const f32 strength = self->strength;
    char* effect;
    if (strength > 0.0f && strength <= 150.0f)
        effect = fn_71011520a8(static_cast<char*>(self->object), 0, reinterpret_cast<char*>(&self->desc->path_150), 1);
    else if (strength > 150.0f && strength <= 250.0f)
        effect = fn_71011520a8(static_cast<char*>(self->object), 0, reinterpret_cast<char*>(&self->desc->path_250), 1);
    else if (strength > 250.0f && strength <= 350.0f)
        effect = fn_71011520a8(static_cast<char*>(self->object), 0, reinterpret_cast<char*>(&self->desc->path_350), 1);
    else if (strength > 350.0f && strength <= 450.0f)
        effect = fn_71011520a8(static_cast<char*>(self->object), 0, reinterpret_cast<char*>(&self->desc->path_450), 1);
    else
        effect = fn_71011520a8(static_cast<char*>(self->object), 0, reinterpret_cast<char*>(&self->desc->path_max), 1);
    self->effect = effect;
    if (effect) {
        fn_710115217c(self->object, effect, 0, 1, &base::global::CStrId::Empty(),
                      base::math::CVector3D(g_unk_7101647790), base::math::CVector3D(g_unk_710164779c), nullptr);
        fn_7101152c0c(static_cast<UnkObject*>(self->object), self->effect, 1, 1);
        fn_7100146e60(reinterpret_cast<UnkSwitchObject*>(self->effect), false);
    }
    fn_710089f55c(reinterpret_cast<UnkSteamJetEffects_A4_b75*>(self));
    fn_710089f634(reinterpret_cast<UnkSteamJetEffects_A4_b75*>(self));
}
