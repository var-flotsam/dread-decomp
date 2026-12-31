// behaviortree::CStopInIdleAction's unit (tools/tu_map.py unit 489): the node's update. While the owner was hit
// or turning it runs (2) until that is over; a hit that left it standing restarts the navigation (a kind-5
// parameter block with its four flags set) and plays the idle animation, the name at +0x48 overridden by the
// blackboard value the id at +0x50 names. Otherwise it runs while the idle animation is not yet playing, or
// for the time at +0x3c when no animation was asked for. Returns 2 while running, 5 when done.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/UnkAnimNameText.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;

// The kind-5 navigation parameter block (vtable g_unk_7101a25b10), with the flags at +0x38 to +0x3d named.
struct UnkIdleParams_l38dffc {
    void** vtable;
    base::math::CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    void* field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    bool field_0x38;
    bool field_0x39;
    bool field_0x3a;
    bool field_0x3b;
    bool field_0x3c;
    bool field_0x3d;
};

struct UnkStopInIdleAction_l38dffc {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    void* navigation;  // 0x30
    bool hit;          // 0x38
    bool field_0x39;
    bool turning;    // 0x3a
    bool play_anim;  // 0x3b
    f32 duration;    // 0x3c
    f32 elapsed;     // 0x40
    u8 pad_0x44[4];
    CStrId anim;           // 0x48
    CStrId anim_property;  // 0x50
};

// Signatures as other files declare them.
struct UnkStringEqualsCondition_A2_b72;
struct UnkInlineString_A2_b72;

// The owner's components the action asks whether it is still busy.
struct UnkIdleOwner_l38dffc {
    u8 pad_0x0[0x218];
    void* movement;                    // 0x218
    UnkAnimationComponent* animation;  // 0x220
};

u32 fn_710038dffc(UnkStopInIdleAction_l38dffc* self, f32 dt) {
    if (self->turning || self->hit) {
        if (self->field_0x39) {
            void* movement = self->owner->field_0x218;
            if (movement && fn_71010cc3a4(movement) != 4) {
                self->field_0x39 = false;
                self->hit = false;

                UnkIdleParams_l38dffc params;
                params.field_0x1c = false;
                params.field_0x8 = {};
                params.field_0x14 = 0;
                params.field_0x30 = false;
                params.field_0x20 = nullptr;
                params.field_0x28 = nullptr;
                params.vtable = g_unk_7101a25b10 + 2;
                params.field_0x38 = true;
                params.field_0x39 = true;
                params.field_0x3a = true;
                params.field_0x3b = true;
                params.field_0x3d = false;
                params.kind = 5;
                fn_71006f4b0c(self->navigation, &params, 1);

                UnkAnimNameText name(&self->anim);
                if (self->anim_property.data != &g_string_pool->empty)
                    CBehavior_ReadStringProperty(reinterpret_cast<UnkStringEqualsCondition_A2_b72*>(self),
                                                 &self->anim_property,
                                                 reinterpret_cast<UnkInlineString_A2_b72*>(&name));
                const char* str = name.Str()->data;
                if (str && *str && self->owner) {
                    if (UnkAnimationComponent* target = static_cast<UnkAnimationComponent*>(self->owner->field_0x220)) {
                        base::reflection::UnkReflTypeIdArg mode;
                        mode.id = 1;
                        u64 key = name.Str()->key;
                        base::reflection::UnkReflTypeIdArg mask;
                        mask.id = base::global::timeline::AllLayers().bits;
                        CAnimationComponent_SendActionToTrack(target, key, 0xf4061ff25a2163d6, &mode,
                                                              &g_action_blend_time_default, &g_anim_time_ref_start,
                                                              &mask);
                    }
                }
            }
            return 2;
        }
        UnkIdleOwner_l38dffc* owner = reinterpret_cast<UnkIdleOwner_l38dffc*>(self->owner);
        UnkAnimationComponent* animation = owner->animation;
        void* movement = owner->movement;
        if (movement && fn_71010cc3a4(movement) == 4)
            return 2;
        if (animation && fn_710117b348(animation, fn_7100d2b3a8()))
            return 2;
        return 5;
    }

    if (self->play_anim) {
        UnkAnimNameText name(&self->anim);
        if (self->anim_property.data != &g_string_pool->empty)
            CBehavior_ReadStringProperty(reinterpret_cast<UnkStringEqualsCondition_A2_b72*>(self), &self->anim_property,
                                         reinterpret_cast<UnkInlineString_A2_b72*>(&name));
        u32 status = 5;
        if (self->owner) {
            if (UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220)) {
                const CStrId* current = fn_7101177ae8(animation, 0xf4061ff25a2163d6);
                ++current->data->reads;
                if (!CRntString_KeysDiffer(&current->data->String(), name.Str()))
                    status = fn_71011782ec(animation, 0xf4061ff25a2163d6) ? 5 : 2;
            }
        }
        return status;
    }

    self->elapsed += dt;
    return !(self->elapsed >= self->duration) ? 2 : 5;
}
