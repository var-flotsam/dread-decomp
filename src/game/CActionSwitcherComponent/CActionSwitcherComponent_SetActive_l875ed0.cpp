// CActionSwitcherComponent's unit: switches it on or off, tells the owner's weak target and sends the owner's
// animation the char class's activate or deactivate action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU372.h"
#include "reflected/CCharClassActionSwitcherComponent.h"
#include "../../game_s2/UnkSpitSend.h"
#include "types.h"

struct UnkWeakTarget;
// The switcher's name for itself in the unit's other file (CActionSwitcherComponent_b48.cpp).
struct UnkActionSwitcher_b48;

struct UnkSwitcherAnimation_l875ed0 {
    u8 pad_0x0[0x2c8];
    s32 field_0x2c8;
};

struct UnkSwitcherOwner_l875ed0 {
    u8 pad_0x0[0x1f0];
    void* field_0x1f0;
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkSwitcherAnimation_l875ed0* animation;  // 0x220
};

struct UnkSwitcher_l875ed0 {
    u8 pad_0x0[0x30];
    UnkSwitcherOwner_l875ed0* owner;  // 0x30
    u8 pad_0x38[0x80 - 0x38];
    CCharClassActionSwitcherComponent* char_class;  // 0x80
    bool on;                                        // 0x88
};

static inline void Send(void* animation, u64 hash, base::reflection::UnkReflTypeIdArg* mode, const void* end,
                        base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_default, end, mask);
}

void fn_7100875ed0(UnkActionSwitcher_b48* switcher, bool on, bool notify) {
    auto* self = reinterpret_cast<UnkSwitcher_l875ed0*>(switcher);
    self->on = on;
    const base::global::CStrId& action = on ? self->char_class->sActivateAction : self->char_class->sDeactivateAction;
    if (void* object = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner)))
        fn_71009c0f1c(object, self->on ? 0xb15b31b835c17820ull : 0x13ae275a1bcd6558ull);
    UnkSwitcherOwner_l875ed0* owner = self->owner;
    switch (static_cast<int>(notify)) {
    case 1:
        if (owner->field_0x1f0)
            owner->animation->field_0x2c8 = 1;
        base::reflection::UnkReflTypeIdArg mode_a;
        base::reflection::UnkReflTypeIdArg mask_a;
        Send(self->owner->animation, action.data->Key(), &mode_a, &g_anim_time_ref_end, &mask_a);
        break;
    default:
        base::reflection::UnkReflTypeIdArg mode_b;
        base::reflection::UnkReflTypeIdArg mask_b;
        Send(owner->animation, action.data->Key(), &mode_b, &g_anim_time_ref_start, &mask_b);
        break;
    }
}
