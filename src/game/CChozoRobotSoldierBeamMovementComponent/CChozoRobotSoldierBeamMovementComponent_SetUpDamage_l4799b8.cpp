// CChozoRobotSoldierBeamMovementComponent's unit (703): fills the beam's damage request (strength, damage from
// one of four tunables and the matching id) and, when the beam has a side, the push.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/IsNear.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCharClassAttackComponent.h"
#include "game/DamageRequest.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU55.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71726cd568 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726cd570 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726cd578 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726cd580 __attribute__((visibility("hidden")));
extern const UnkVec3 g_unk_7101649838 __attribute__((visibility("hidden")));  // pointing right
extern const UnkVec3 g_unk_7101649844 __attribute__((visibility("hidden")));  // pointing left

struct UnkBeamMovement_l4799b8 {
    u8 pad_0x0[0x40];
    f32 field_0x40;
    u8 pad_0x44[0x594];
    bool field_0x5d8;
    bool field_0x5d9;
};
static_assert(__builtin_offsetof(UnkBeamMovement_l4799b8, field_0x5d8) == 0x5d8, "");

inline f32 TunableValue_l4799b8(u32 offset) {
    return *reinterpret_cast<const f32*>(reinterpret_cast<const char*>(&g_tunable_char_class_attack_component) + offset);
}

inline void SetDamage_l4799b8(DamageRequest* request, f32 value, const CStrId& id) {
    fn_71008c1538(reinterpret_cast<UnkRequest*>(request), value);
    request->damage_id = id;
}

// CLEANUP(steering): barrier: keeps the bl to fn_710007b444 instead of a tail call
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71004799b8(UnkBeamMovement_l4799b8* self, DamageRequest* request) {
    request->damage_strength = static_cast<EDamageStrength>(1);
    request->field_0xb4 |= 0x4000000;
    if (self->field_0x5d9) {
        if (self->field_0x5d8)
            SetDamage_l4799b8(request, TunableValue_l4799b8(0xec), g_unk_71726cd580);
        else
            SetDamage_l4799b8(request, TunableValue_l4799b8(0xe8), g_unk_71726cd578);
    } else {
        if (self->field_0x5d8)
            SetDamage_l4799b8(request, TunableValue_l4799b8(0xd0), g_unk_71726cd570);
        else
            SetDamage_l4799b8(request, TunableValue_l4799b8(0xcc), g_unk_71726cd568);
    }

    if (IsNear(self->field_0x40, 0.0f))
        return;
    request->field_0x49 = true;
    fn_710007b444(&request->field_0x4c, self->field_0x40 > 0.0f ? &g_unk_7101649838 : &g_unk_7101649844);
    // keeps the last call an ordinary call, not a tail call
    asm volatile("" ::: "memory");
}
