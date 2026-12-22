// CObsydomithonAIComponent's unit: once the owner's animation plays the idle track, faces the owner toward
// its target, sends the activation action and sets the flags. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game_s2/UnkParams.h"
#include "reflected/CCharClassObsydomithonIdleTrack.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkObsyAI_A4_b71;
void fn_710062cc94(UnkObsyAI_A4_b71* self);

// A direction that may be absent.
struct UnkOptionalDirection_l62f260 {
    CVector3D value;
    u8 present;  // 0xc

    void Clear() {
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        present = 0;
    }
    void Set(const CVector3D& direction) {
        value = direction;
        present = 1;
    }
};

// The kind-5 parameter block of game_s2/UnkParams.h, with the direction it carries spelled out.
struct UnkFacingParams_l62f260 {
    void** vtable;
    CVector3D direction;  // 0x8
    u8 has_direction;     // 0x14
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;

    UnkFacingParams_l62f260() {
        field_0x1c = 0;
        field_0x30 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = 0;
        direction.x = 0.0f;
        direction.y = 0.0f;
        direction.z = 0.0f;
        has_direction = 0;
        field_0x3b = 0;
        field_0x3d = 0;
        field_0x34 = 5;
    }
};
static_assert(__builtin_offsetof(UnkFacingParams_l62f260, field_0x1c) == 0x1c, "layout");
static_assert(__builtin_offsetof(UnkFacingParams_l62f260, field_0x3d) == 0x3d, "layout");

struct UnkObsyMover_l62f260 {
    void** vtable;
    void SetFacing(const Vector3* facing) {
        using Fn = void (*)(UnkObsyMover_l62f260*, const Vector3*);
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

// Sends the action `id` to the track `track`, with the default blend time, from its start.
static inline bool UnkSendAction_l62f260(void* target, u64 id, u64 track, UnkFlags_7101176ea8 flags,
                                         UnkFlags_7101176ea8 layers) {
    return CAnimationComponent_SendActionToTrack(
        target, id, track, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&flags), &g_action_blend_time_default,
        &g_anim_time_ref_start, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

bool fn_710062f260(ReflectedObject* object) {
    UnkObsyAI_l62f260* self = reinterpret_cast<UnkObsyAI_l62f260*>(object);
    bool& activating = self->activating;
    bool& ready = self->field_0x121d;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!animation || fn_710117b348(animation, CCharClassObsydomithonIdleTrack::refl_GetClass())) {
        if (!activating) {
            UnkActor* target = fn_7100d7c990(self->owner);
            if (target) {
                Vector3 facing;
                if (target->field_0x44 - self->owner->field_0x44 > 0.0f)
                    facing = Vector3(1.0f, 0.0f, 0.0f);
                else
                    facing = Vector3(-1.0f, 0.0f, 0.0f);
                UnkObsyMover_l62f260* mover = static_cast<UnkObsyMover_l62f260*>(self->owner->field_0x218);
                if (mover)
                    mover->SetFacing(&facing);

                void* receiver = self->owner->field_0x298;
                UnkFacingParams_l62f260 params;
                if (receiver) {
                    params.direction = reinterpret_cast<const CVector3D&>(facing);
                    params.has_direction = 1;
                    fn_71006f4b0c(receiver, &params, 0);
                }
            }

            fn_710062cc94(reinterpret_cast<UnkObsyAI_A4_b71*>(self));
            if (UnkSendAction_l62f260(self->owner->field_0x220, 0xcfe8c2748f6c9936, 0xf4061ff25a2163d6, 0,
                                      base::global::timeline::AllLayers().bits)) {
                activating = true;
                ready = true;
                self->field_0x3d = true;
            }
        }
        return false;
    }
    activating = false;
    return true;
}
