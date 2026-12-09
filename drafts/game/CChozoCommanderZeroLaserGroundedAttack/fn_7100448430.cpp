// CChozoCommanderZeroLaserGroundedAttack: handles an event about the attack's sub-object. Depending on the
// kind of the object the event names, it sets the attack's state (+0x58) and sends the owner's animation
// the matching action, turning the owner toward the target first when needed. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkEventKind_l448430 {
    u8 pad_0x0[0x30];
    u64 kind;  // 0x30
};

struct UnkEventSource_l448430 {
    u8 pad_0x0[0x38];
    UnkEventKind_l448430* field_0x38;
};

struct UnkEventPayload_l448430 {
    u8 pad_0x0[0x10];
    UnkEventSource_l448430* source;  // 0x10
};

struct UnkEvent_l448430 {
    s32 type;  // 0x0
    u8 pad_0x4[4];
    UnkEventPayload_l448430* payload;  // 0x8
};

struct UnkHolder_l448430 {
    UnkEventKind_l448430* current;
};

struct UnkHolderOwner_l448430 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual UnkHolder_l448430* GetHolder();
};

// Asks the owner to turn the way `x` points along the x axis.
struct UnkTurnQuery_l448430 {
    void** vtable;
    f32 x;
    f32 y;
    f32 z;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    explicit UnkTurnQuery_l448430(f32 dir_x) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        x = dir_x;
        y = 0.0f;
        z = 0.0f;
        field_0x14 = 1;
    }
};

struct UnkZeroLaserAttack_l448430 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    UnkHolderOwner_l448430* holder_owner;  // 0x50
    s32 state;                             // 0x58
    u8 pad_0x5c[0x8];
    f32 target_x;  // 0x64
    f32 target_y;  // 0x68
    f32 target_z;  // 0x6c
};

bool fn_7100448430(UnkZeroLaserAttack_l448430* self, UnkEvent_l448430* event) {
    void* animation = self->owner->field_0x220;
    if (!animation || event->type != 1)
        return true;
    UnkEventSource_l448430* source = event->payload->source;
    UnkHolder_l448430* holder = self->holder_owner->GetHolder();
    if (source->field_0x38 == holder->current) {
        self->state = 1;
        return true;
    }
    switch (source->field_0x38->kind) {
    case 0xb5ce19a18ce52788ull:
        self->state = 3;
        base::reflection::UnkReflTypeIdArg mode3;
        base::reflection::UnkReflTypeIdArg mask3;
        mode3.id = 1;
        mask3.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0xf261f65c993c5792ull, 0xf4061ff25a2163d6ull, &mode3,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask3);
        break;
    case 0x1d2e1272ac97bb00ull: {
        UnkActor* target = fn_7100d7c990(self->owner);
        if (target) {
            self->target_x = target->field_0x44;
            self->target_y = target->field_0x54;
            self->target_z = target->field_0x64;
        } else {
            self->target_x = self->target_x;
            self->target_y = self->target_y;
            self->target_z = self->target_z;
        }
        bool right = !(self->owner->field_0x44 > self->target_x);
        f32 dir = right ? 1.0f : -1.0f;
        const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        s32 facing = (m.m[2] > 0.0f) - (m.m[2] < 0.0f);
        s32 wanted = right - (dir < 0.0f);
        if ((f32)facing == (f32)wanted) {
            fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0x71b15e29dc542a11ull, false);
            self->state = 1;
            return true;
        }
        self->state = 2;
        if (!self->owner->field_0x298)
            return true;
        UnkTurnQuery_l448430 query(dir);
        fn_71006f4b0c(self->owner->field_0x298, &query, 0);
        base::reflection::UnkReflTypeIdArg mode2;
        base::reflection::UnkReflTypeIdArg mask2;
        mode2.id = 1;
        mask2.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0x8a3a9268c0636610ull, 0xf4061ff25a2163d6ull, &mode2,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask2);
        break;
    }
    case 0x8a3a9268c0636610ull:
        self->state = 1;
        base::reflection::UnkReflTypeIdArg mode1;
        base::reflection::UnkReflTypeIdArg mask1;
        mode1.id = 1;
        mask1.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0x5ffbe1b5c2fa0c1cull, 0xf4061ff25a2163d6ull, &mode1,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &mask1);
        break;
    }
    return true;
}
