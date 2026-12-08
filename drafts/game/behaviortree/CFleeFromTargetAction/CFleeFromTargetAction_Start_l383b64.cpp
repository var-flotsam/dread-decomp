// behaviortree::CFleeFromTargetAction: picks the flee side from where the target lies relative to the
// owner's facing and hands a kind-6 parameter block carrying it to the action's target.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/CEnemyMovement.h"
#include "game/behaviortree/CGoToSideAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkFleeMoveState_383b64 {
    u8 pad_0x0[0x89];
    u8 field_0x89;
    u8 pad_0x8a[0x6a];
    f32 field_0xf4;
    f32 field_0xf8;
};

struct UnkMovement_383b64 {
    u8 pad_0x0[0x8e8];
    UnkFleeMoveState_383b64 field_0x8e8;
};

struct UnkOwner_383b64 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
    u8 pad_0x68[0x1b0];
    UnkMovement_383b64* field_0x218;
};

struct UnkTarget_383b64 {
    u8 pad_0x0[0x1500];
    f32 field_0x1500;
    f32 field_0x1504;
    f32 field_0x1508;
};

struct UnkFleeFromTargetAction_383b64 {
    u8 pad_0x0[0x18];
    UnkOwner_383b64* field_0x18;
    u8 pad_0x20[0x10];
    UnkTarget_383b64* field_0x30;
    void* field_0x38;
};

// The kind-6 block.
struct UnkParams6_383b64 {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[3];
    f32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u8 field_0x20[16];
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 field_0x38;
    u8 field_0x39;
};

bool fn_7100383b64(UnkFleeFromTargetAction_383b64& action) {
    UnkFleeFromTargetAction_383b64* self = &action;
    UnkMovement_383b64* movement = self->field_0x18->field_0x218;
    if (movement == nullptr)
        return false;
    bool fleeing = fn_71010cc3a4(movement) == 1;
    UnkFleeMoveState_383b64* state = fleeing ? &movement->field_0x8e8 : nullptr;
    if (!fleeing || self->field_0x38 == nullptr)
        return false;

    bool side;
    {
        UnkTarget_383b64* target = self->field_0x30;
        UnkOwner_383b64* owner = self->field_0x18;
        f32 dx = target->field_0x1500 - owner->field_0x44;
        f32 dy = target->field_0x1504 - owner->field_0x54;
        f32 dz = target->field_0x1508 - owner->field_0x64;
        base::math::CVector3D delta = {dx, dy, dz};
        base::math::CVector2D dir;
        fn_710007b430(&dir, &delta);
        side = state->field_0x89 != 0;
        if (state->field_0xf4 * dir.x + state->field_0xf8 * dir.y > 0.0f)
            side = state->field_0x89 == 0;
    }

    UnkParams6_383b64 params;
    __builtin_memset(params.field_0x8, 0, 13);
    params.field_0x30 = 0;
    __builtin_memset(params.field_0x20, 0, 16);
    params.vtable = g_unk_7101a25fb0 + 2;
    params.field_0x34 = 6;
    params.field_0x38 = side;
    params.field_0x39 = 1;
    params.field_0x18 = 1.0f;
    params.field_0x1c = 1;
    fn_71006f4b0c(self->field_0x38, &params, 1);
    return true;
}
