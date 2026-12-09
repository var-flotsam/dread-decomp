// CObsydomithonAIComponent's unit: while the owner's animation plays the idle track, starts the
// activation once: faces the owner toward its target, then sends the activation action and sets the
// flags. Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game_s2/UnkParams.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "reflected/CCharClassObsydomithonIdleTrack.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkObsyAI_A4_b71;
void fn_710062cc94(UnkObsyAI_A4_b71* self);

struct UnkObsyFacing_l62f260 {
    f32 x, y, z;
    UnkObsyFacing_l62f260() {}
    explicit UnkObsyFacing_l62f260(f32 sign) : x(sign), y(0.0f), z(0.0f) {}
};

struct UnkObsyMover_l62f260 {
    void** vtable;
    void SetFacing(UnkObsyFacing_l62f260* facing) {
        using Fn = void (*)(UnkObsyMover_l62f260*, UnkObsyFacing_l62f260*);
        reinterpret_cast<Fn>(vtable[0x208 / 8])(this, facing);
    }
};

struct UnkObsyAI_l62f260 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x5];
    bool field_0x3d;
    u8 pad_0x3e[0x121d - 0x3e];
    bool field_0x121d;
    u8 pad_0x121e[0x14758 - 0x121e];
    bool activating;  // 0x14758
};
static_assert(__builtin_offsetof(UnkObsyAI_l62f260, field_0x121d) == 0x121d, "layout");
static_assert(__builtin_offsetof(UnkObsyAI_l62f260, activating) == 0x14758, "layout");

bool fn_710062f260(ReflectedObject* object) {
    UnkObsyAI_l62f260* self = reinterpret_cast<UnkObsyAI_l62f260*>(object);
    bool& activating = self->activating;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (animation && !fn_710117b348(animation, CCharClassObsydomithonIdleTrack::refl_GetClass())) {
        activating = false;
        return true;
    }
    if (activating)
        return false;

    UnkActor* target = fn_7100d7c990(self->owner);
    if (target) {
        UnkActor* owner = self->owner;
        UnkObsyFacing_l62f260 facing(target->field_0x44 - owner->field_0x44 > 0.0f ? 1.0f : -1.0f);
        UnkParams params;
        UnkObsyMover_l62f260* mover = static_cast<UnkObsyMover_l62f260*>(owner->field_0x218);
        if (mover)
            mover->SetFacing(&facing);

        void* receiver = self->owner->field_0x298;
        params.field_0x1c = 0;
        __builtin_memset(params.field_0x20, 0, 16);
        params.field_0x30 = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x39 = 0;
        __builtin_memset(params.field_0x8, 0, 13);
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        if (receiver) {
            __builtin_memcpy(params.field_0x8, &facing, sizeof(facing));
            params.field_0x8[12] = 1;
            fn_71006f4b0c(receiver, &params, 0);
        }
    }

    fn_710062cc94(reinterpret_cast<UnkObsyAI_A4_b71*>(self));
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    if (CAnimationComponent_SendActionToTrack(self->owner->field_0x220, 0xcfe8c2748f6c9936, 0xf4061ff25a2163d6, &mode,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask)) {
        activating = true;
        self->field_0x121d = true;
        self->field_0x3d = true;
    }
    return false;
}
