// CChozoCommanderAirChargeAttack's unit (tools/tu_map.py unit 643): the attack's start. After the base start
// (fn_7100424b5c), mode 1 (+0x58) hands over to fn_7100425268; mode 2, while the owner's (+0x8) animation (+0x220)
// is in a CCharClassAttackCanBeAbortedTrack and the owner's x (+0x44) is inside the CChozoCommanderAIComponent's
// range (+0x15d1c / +0x15d24) widened by the tunable's margin (+0x2c of g_tunable_char_class_chozo_commander_air_attack; which bound depends on
// fn_7101178e6c(anim, 4)), sends the animation a mode-0 request (as src/game_s2/UnkSpitSend.h) and hooks the
// callback fn_71004263c4 (link at +0x68, handle at +0x80) up to it, as
// src/game/CChozoWarriorXGlaiveSpinAttack/UnkAttackTrackLink_b54.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCommanderAI_l42c1f0.h"
#include "game/UnkTUProperty.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassChozoCommanderAirChargeAttack/CTunableCharClassChozoCommanderAirAttack.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkTakumakuComponent;

extern UnkTunable g_tunable_char_class_chozo_commander_air_attack;

struct UnkAirChargeAttack_A2_b75;
void fn_7100425268(UnkAirChargeAttack_A2_b75* self);
void fn_71004263c4();

struct UnkAirChargeLink_A2_b75 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkAirChargeAttack_A2_b75 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x48];
    s32 mode;  // 0x58
    u8 pad_0x5c[0xc];
    UnkAirChargeLink_A2_b75 link;  // 0x68
    UnkWeakRef handle;         // 0x80
};

// `dt` (s0) reaches the base update untouched in the original (tools/forwarded_args.py).
void fn_7100425b98(UnkAirChargeAttack_A2_b75* self, f32 dt) {
    fn_7100424b5c(reinterpret_cast<UnkChozoCommanderAttack*>(self), dt);
    switch (self->mode) {
    case 1:
        fn_7100425268(self);
        return;
    case 2:
        break;
    default:
        return;
    }
    void* anim = self->owner->field_0x220;
    if (!anim)
        return;
    if (!fn_710117b348(static_cast<UnkAnimationComponent*>(anim), fn_7100c0ccc8()))
        return;
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    ReflectedObject* commander = nullptr;
    if (ai)
        commander = fn_710009d50c(ai->refl_GetDynamicClass(), fn_710044e708()) ? ai : nullptr;
    const f32* range = reinterpret_cast<UnkCommanderAI_l42c1f0*>(commander)->area;
    f32 margin =
        reinterpret_cast<const CCharClassChozoCommanderAirChargeAttack::CTunableCharClassChozoCommanderAirAttack&>(
            g_tunable_char_class_chozo_commander_air_attack)
            .fDistanceToEndCharge;
    bool high = fn_7101178e6c(static_cast<UnkTakumakuComponent*>(anim), 4);
    f32 x = self->owner->field_0x44;
    if (high) {
        if (!(x <= margin + range[0]))
            return;
    } else {
        if (!(x >= range[2] - margin))
            return;
    }
    UnkSpitSend(anim, 0x407fa97ab1c276fb, 0xf4061ff25a2163d6);
    UnkAirChargeLink_A2_b75* link = &self->link;
    link->context = self;
    link->callback = fn_71004263c4;
    UnkWeakTarget* track = static_cast<UnkWeakTarget*>(self->owner->field_0x220);
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        if (WeakHandle* p = self->handle.handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
            self->handle.handle = nullptr;
        }
    }
    if (!track)
        return;
    // &self->handle is computed at the call, not carried in a register from the release above
    asm("" : "+r"(self));
    fn_7100316018(track, &self->handle);
    fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
}
