// CChozoCommanderZeroLaserGroundedAttack's unit: on an event of kind 1, sets the attack's state by the kind of
// the object the event names and sends the matching action, turning the owner toward the target first when
// needed. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkZeroLaserKind_l448430 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkZeroLaserSource_l448430 {
    u8 pad_0x0[0x38];
    UnkZeroLaserKind_l448430* field_0x38;
};

struct UnkZeroLaserPayload_l448430 {
    u8 pad_0x0[0x10];
    UnkZeroLaserSource_l448430* source;  // 0x10
};

struct UnkZeroLaserEvent_l448430 {
    u32 kind;
    u8 pad_0x4[4];
    UnkZeroLaserPayload_l448430* payload;  // 0x8
};

struct UnkZeroLaserHolder_l448430 {
    UnkZeroLaserKind_l448430* current;
};

struct UnkZeroLaserHolderOwner_l448430 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual UnkZeroLaserHolder_l448430* GetHolder();
};

// The turn query handed to the owner's +0x298.
struct UnkZeroLaserQuery_l448430 {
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

    void Set(f32 dir_x) {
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
    UnkZeroLaserHolderOwner_l448430* holder_owner;  // 0x50
    s32 state;                                      // 0x58
    u8 pad_0x5c[0x8];
    base::math::Vector3 target_pos;  // 0x64
};

static inline void SendAction(void* anim, u64 hash, base::reflection::UnkReflTypeIdArg* mode,
                              base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 1;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(anim, hash, 0xf4061ff25a2163d6, mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, mask);
}

bool fn_7100448430(UnkZeroLaserAttack_l448430* self, UnkZeroLaserEvent_l448430* event) {
    void* anim = self->owner->field_0x220;
    if (!anim || event->kind != 1)
        return true;
    UnkZeroLaserSource_l448430* source = event->payload->source;
    UnkZeroLaserHolder_l448430* holder = self->holder_owner->GetHolder();
    if (source->field_0x38 == holder->current) {
        self->state = 1;
        return true;
    }
    switch (source->field_0x38->hash) {
    case 0xb5ce19a18ce52788:
        self->state = 3;
        base::reflection::UnkReflTypeIdArg shootMode;
        base::reflection::UnkReflTypeIdArg shootMask;
        SendAction(anim, 0xf261f65c993c5792, &shootMode, &shootMask);
        break;
    case 0x1d2e1272ac97bb00:
        UnkZeroLaserQuery_l448430 query;
        base::reflection::UnkReflTypeIdArg turnMode;
        base::reflection::UnkReflTypeIdArg turnMask;
        {
        UnkActor* target = fn_7100d7c990(self->owner);
        self->target_pos = target ? base::math::Vector3(target->field_0x44, target->field_0x54, target->field_0x64)
                                  : self->target_pos;
        bool right = !(self->owner->field_0x44 > self->target_pos.x);
        f32 dir = right ? 1.0f : -1.0f;
        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        s32 facing = (m.m[2] > 0.0f) - (m.m[2] < 0.0f);
        s32 wanted = (dir > 0.0f) - (dir < 0.0f);
        if (static_cast<f32>(facing) == static_cast<f32>(wanted)) {
            fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0xec3def3d82b1cd59, false);
            self->state = 1;
            return true;
        }
        self->state = 2;
        if (!self->owner->field_0x298)
            return true;
        query.Set(dir);
        fn_71006f4b0c(self->owner->field_0x298, &query, 0);
        SendAction(anim, 0x8a3a9268c0636610, &turnMode, &turnMask);
        break;
    }
    case 0x8a3a9268c0636610:
        self->state = 1;
        base::reflection::UnkReflTypeIdArg endMode;
        base::reflection::UnkReflTypeIdArg endMask;
        SendAction(anim, 0x5ffbe1b5c2fa0c1c, &endMode, &endMask);
        break;
    }
    return true;
}
