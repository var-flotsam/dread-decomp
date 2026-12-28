// CSamusCrouchMovementState::CParams' unit: the crouch state's enter. While an allow-crouch-reposition track
// plays, it moves Samus away from a close ledge.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "game/CSamusGroundMovementState/CParams.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU363.h"
#include "reflected/CCharClassAllowCrouchRepositionTrack.h"
#include "types.h"

// The ground base enter takes the previous state kind too; its header declares only the state.
using UnkGroundEnter_l990088 = void (*)(UnkStandState_A6_b70* self, s32 kind);

extern const base::global::CStrId g_unk_717273b4f8 __attribute__((visibility("hidden")));

// What the movement reports about the floor's edge on one side: the cell (-1 for none), the side (0xff for
// none) and the distance to it.
struct UnkCrouchEdge_l990088 {
    s16 cell;
    u8 side;
    u8 pad_0x3[9];
    f32 distance;  // 0xc

    UnkCrouchEdge_l990088() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkCrouchEdge_l990088() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
    bool IsValid() const { return cell != -1 && side != 0xff; }
};

struct UnkCrouchMoveState_l990088 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
    u8 pad_0x14[0x148 - 0x14];
    u32 field_0x148;
};

struct UnkCrouchMovement_l990088 {
    void** vtable;
    u8 pad_0x8[0x2d18 - 0x8];
    base::UnkCountedArray<UnkCrouchMoveState_l990088*, 16> states;  // 0x2d18

    void vf_0x2b0(UnkCollisionObject* object) {
        reinterpret_cast<void (*)(UnkCrouchMovement_l990088*, UnkCollisionObject*)>(vtable[0x2b0 / 8])(this, object);
    }
    void vf_0x2e8(UnkCrouchEdge_l990088* front, bool* front_flag, UnkCrouchEdge_l990088* back, bool* back_flag) {
        reinterpret_cast<void (*)(UnkCrouchMovement_l990088*, UnkCrouchEdge_l990088*, bool*, UnkCrouchEdge_l990088*, bool*)>(
            vtable[0x2e8 / 8])(this, front, front_flag, back, back_flag);
    }
};
static_assert(__builtin_offsetof(UnkCrouchMovement_l990088, states) == 0x2d18, "layout");

struct UnkCrouchOwner_l990088 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkCrouchState_l990088 {
    u8 pad_0x0[0x30];
    UnkCrouchOwner_l990088* owner;        // 0x30
    UnkCrouchMovement_l990088* movement;  // 0x38
    u8 pad_0x40[0x148 - 0x40];
    u32 field_0x148;
    u8 pad_0x14c[0x198 - 0x14c];
    bool field_0x198;
    bool field_0x199;
    u8 pad_0x19a[2];
    f32 start_x;  // 0x19c
    f32 start_y;  // 0x1a0
    f32 start_z;  // 0x1a4
    f32 offset;   // 0x1a8
};
static_assert(__builtin_offsetof(UnkCrouchState_l990088, offset) == 0x1a8, "layout");

// CLEANUP(steering): empty-block: the branch for both sides close, which changes nothing
void fn_7100990088(UnkCrouchState_l990088* self, s32 kind) {
    fn_71009eaa88(self->movement);
    fn_710099d6f0(reinterpret_cast<UnkStandState_A6_b70*>(self), kind);
    if (kind == 8) {
        if (UnkCrouchMoveState_l990088* state = base::FindState(self->movement->states, 8))
            self->field_0x148 = state->field_0x148;
    }
    self->field_0x198 = false;
    self->field_0x199 = false;
    if (UnkCollisionContainer* collision = self->owner->collision) {
        if (UnkCollisionObject* object = fn_71008640a4(collision, &g_unk_717273b4f8))
            self->movement->vf_0x2b0(object);
    }
    UnkCrouchOwner_l990088* owner = self->owner;
    f32 x = owner->x;
    f32 y = owner->y;
    f32 z = owner->z;
    self->start_x = x;
    self->start_y = y;
    self->start_z = z;
    self->offset = 0.0f;
    if (!owner->animation)
        return;

    UnkTrackQuery query = {CCharClassAllowCrouchRepositionTrack::refl_GetClass(), nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &query);
    if (!query.result)
        return;

    UnkCrouchEdge_l990088 front;
    UnkCrouchEdge_l990088 back;
    self->movement->vf_0x2e8(&front, nullptr, &back, nullptr);
    if (back.IsValid() && front.IsValid() && back.distance < 78.5f && front.distance < 78.5f) {
        // Close on both sides: stay.
    } else if (back.IsValid() && back.distance < 48.5f) {
        self->offset = 48.5f - back.distance;
    } else if (front.IsValid() && front.distance < 30.0f) {
        self->offset = -(30.0f - front.distance);
    }

    if (self->offset > 0.0f &&
        static_cast<CCharClassAllowCrouchRepositionTrack*>(query.result)->sActionForward.data != &g_string_pool->empty) {
        UnkSendAction(self->owner->animation,
                      static_cast<CCharClassAllowCrouchRepositionTrack*>(query.result)->sActionForward.data->Key(),
                      0xf4061ff25a2163d6ull, 0, base::global::timeline::AllLayers().bits);
    } else if (self->offset < 0.0f &&
               static_cast<CCharClassAllowCrouchRepositionTrack*>(query.result)->sActionBackward.data !=
                   &g_string_pool->empty) {
        UnkSendAction(self->owner->animation,
                      static_cast<CCharClassAllowCrouchRepositionTrack*>(query.result)->sActionBackward.data->Key(),
                      0xf4061ff25a2163d6ull, 0, base::global::timeline::AllLayers().bits);
    }
    self->offset = 0.0f;
}
