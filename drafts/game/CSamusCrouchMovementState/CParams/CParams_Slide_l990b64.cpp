// CSamusCrouchMovementState::CParams unit: after the base update, once the movement has seen a
// non-negative slope, sends it the id table's slot 0xcb0 action on a steep downward slope while it
// is not rising and the owner's state is 1. Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

struct UnkMove_b152;
struct UnkRequest_7101176ea8;
bool fn_71009e7f20(UnkMove_b152* self);
bool fn_71009e8218(UnkMove_b152* self, const UnkRequest_7101176ea8* request, bool flag);

struct UnkCrouchParams_l990b64;
void fn_71009b0f24(UnkCrouchParams_l990b64* self);

struct UnkCrouchMove_l990b64 {
    u8 pad_0x0[0x7c];
    f32 verticalSpeed;  // 0x7c
    u8 pad_0x80[0x6ec - 0x80];
    f32 slope;  // 0x6ec
};

struct UnkCrouchStateInfo_l990b64 {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkCrouchStateHolder_l990b64 {
    u8 pad_0x0[0x50];
    UnkCrouchStateInfo_l990b64* info;  // 0x50
};

struct UnkCrouchOwner_l990b64 {
    u8 pad_0x0[0x2b0];
    UnkCrouchStateHolder_l990b64* holder;  // 0x2b0
};

struct UnkCrouchParams_l990b64 {
    u8 pad_0x0[0x30];
    UnkCrouchOwner_l990b64* owner;  // 0x30
    UnkCrouchMove_l990b64* move;    // 0x38
    u8 pad_0x40[0x198 - 0x40];
    bool armed;  // 0x198
};

static inline bool InState_l990b64(UnkCrouchOwner_l990b64* owner, s32 state) {
    if (UnkCrouchStateHolder_l990b64* holder = owner->holder) {
        if (UnkCrouchStateInfo_l990b64* info = holder->info)
            return info->state == state;
    }
    return false;
}

void fn_7100990b64(UnkCrouchParams_l990b64* self) {
    fn_71009b0f24(self);
    if (fn_71009e7f20(reinterpret_cast<UnkMove_b152*>(self->move))) {
        UnkCrouchMove_l990b64* move = self->move;
        f32 slope = move->slope;
        if (slope >= 0.0f && !self->armed)
            self->armed = true;
        else if (!self->armed)
            return;
        if (slope < -0.9238795f && move->verticalSpeed <= 0.0f && InState_l990b64(self->owner, 1)) {
            u64 id = GameManagerIdTable().field_0xcb0.data->Key();
            ActionBlendTime time = ActionInsertRequest::DefaultTime();
            AnimTimeRef start = ActionInsertRequest::DefaultStart();
            u32 mask = base::global::timeline::AllLayers().bits;
            ActionInsertRequest req(id, time, start, 0, mask);
            fn_71009e8218(reinterpret_cast<UnkMove_b152*>(move), reinterpret_cast<const UnkRequest_7101176ea8*>(&req), true);
        }
    }
}
