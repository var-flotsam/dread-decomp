// CChozoCommanderZeroLaserGroundedAttack: reacts to an event naming one of three animation ids, setting the
// attack's state (+0x58) and sending the owner's animation component the matching action. Names and layouts are placeholders.
#include "game_s2/UnkParams.h"
#include "../../game_s2/UnkSpitSend.h"
#include "base/UnkMatrix44.h"
#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "game/UnkTU1730.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "types.h"

using base::math::CVector3D;

struct UnkTurnQuery_448430 {
    void** vtable;
    CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    void Set(const CVector3D& dir) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x8 = dir;
        field_0x14 = 1;
    }
};

struct UnkEventKey_448430 {
    u8 pad_0x0[0x30];
    u64 id;
    u8 pad_0x38[8];
};
struct UnkEventNode_448430 {
    u8 pad_0x0[0x38];
    UnkEventKey_448430* key;
};
struct UnkEventPayload_448430 {
    u8 pad_0x0[0x10];
    UnkEventNode_448430* node;
};
struct UnkEvent_448430 {
    s32 kind;
    u8 pad_0x4[4];
    UnkEventPayload_448430* payload;
};

struct UnkEventSource_448430 {
    void** vtable;
    void** Current() { return reinterpret_cast<void** (*)(UnkEventSource_448430*)>(vtable[3])(this); }
};

struct UnkZeroLaserGrounded_448430 {
    u8 pad_0x0[8];
    UnkActor* owner;
    u8 pad_0x10[0x40];
    UnkEventSource_448430* source;
    s32 state;
    u8 pad_0x5c[8];
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
};

extern "C++" void fn_7100426b54(UnkChozoCommanderAttack* self, u64 id, bool flag);

u32 fn_7100448430(UnkZeroLaserGrounded_448430* self, UnkEvent_448430* event) {
    void* anim = self->owner->field_0x220;
    if (!anim || event->kind != 1)
        return 1;
    UnkEventNode_448430* node = event->payload->node;
    void** current = self->source->Current();
    if (reinterpret_cast<void**>(node->key) == *current) {
        self->state = 1;
        return 1;
    }
    UnkEventKey_448430* key = node->key;
    if (key->id == 0x8a3a9268c0636610) {
        self->state = 1;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 1;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = UnkAll_SpitSend().value;
        CAnimationComponent_SendActionToTrack(anim, 0x5ffbe1b5c2fa0c1c, 0xf4061ff25a2163d6, &mode, &g_unk_710164b958, &g_unk_7172769740, &mask);
    } else if (key->id == 0x1d2e1272ac97bb00) {
        UnkActor* target = fn_7100d7c990(self->owner);
        self->field_0x64 = target ? target->field_0x44 : self->field_0x64;
        self->field_0x68 = target ? target->field_0x54 : self->field_0x68;
        self->field_0x6c = target ? target->field_0x64 : self->field_0x6c;
        f32 targetX = self->field_0x64;
        f32 ownerX = self->owner->field_0x44;
        f32 side = ownerX <= targetX ? 1.0f : -1.0f;
        const UnkMatrix44& m = fn_710002614c(reinterpret_cast<const UnkMatrix44*>(self->owner->field_0x38));
        f32 facing = m.m[2];
        if (f32((facing > 0.0f) - (facing < 0.0f)) == f32((ownerX <= targetX) - (side < 0.0f))) {
            fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0xec3def3d82b1cd59, false);
            self->state = 1;
            return 1;
        }
        self->state = 2;
        void* mover = self->owner->field_0x298;
        if (!mover)
            return 1;
        UnkTurnQuery_448430 query;
        CVector3D dir;
        dir.x = side;
        dir.y = 0.0f;
        dir.z = 0.0f;
        query.Set(dir);
        fn_71006f4b0c(mover, &query, 0);
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 1;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = UnkAll_SpitSend().value;
        CAnimationComponent_SendActionToTrack(anim, 0x8a3a9268c0636610, 0xf4061ff25a2163d6, &mode, &g_unk_710164b958, &g_unk_7172769740, &mask);
    } else if (key->id == 0xb5ce19a18ce52788) {
        self->state = 3;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 1;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = UnkAll_SpitSend().value;
        CAnimationComponent_SendActionToTrack(anim, 0xf261f65c993c5792, 0xf4061ff25a2163d6, &mode, &g_unk_710164b958, &g_unk_7172769740, &mask);
    }
    return 1;
}
