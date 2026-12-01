// In the CSamusCrouchMovementState::CParams unit (tools/tu_map.py unit 1457): the crouch state's enter. After
// the ground base, it takes over the slide's value, resizes the crouch collision, keeps the owner's position
// and, while an allow-crouch-reposition track plays, nudges Samus away from a close ledge. Names and layouts
// are placeholders.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CSamusGroundMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU363.h"
#include "reflected/CCharClassAllowCrouchRepositionTrack.h"
#include "types.h"

extern const base::global::CStrId g_unk_717273b4f8 __attribute__((visibility("hidden")));

// What the movement reports about the floor's edge on one side (built by fn_71002878dc, destroyed by
// fn_7100287954): the cell (-1 for none), the side (0xff for none) and the distance to it.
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
    s32 kind;  // 0x10
    u8 pad_0x14[0x148 - 0x14];
    u32 field_0x148;
};

#pragma pack(push, 4)
struct UnkCrouchMovement_l990088 {
    void** vtable;
    u8 pad_0x8[0x2d18 - 0x8];
    u32 state_count;
    UnkCrouchMoveState_l990088* states[1];  // 0x2d1c

    void vf_0x2b0(UnkCollisionObject* object) {
        reinterpret_cast<void (*)(UnkCrouchMovement_l990088*, UnkCollisionObject*)>(vtable[0x2b0 / 8])(this, object);
    }
    void vf_0x2e8(UnkCrouchEdge_l990088* behind, bool* behind_flag, UnkCrouchEdge_l990088* ahead, bool* ahead_flag) {
        reinterpret_cast<void (*)(UnkCrouchMovement_l990088*, UnkCrouchEdge_l990088*, bool*, UnkCrouchEdge_l990088*, bool*)>(
            vtable[0x2e8 / 8])(this, behind, behind_flag, ahead, ahead_flag);
    }
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkCrouchMovement_l990088, states) == 0x2d1c, "layout");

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
    UnkCrouchOwner_l990088* owner;          // 0x30
    UnkCrouchMovement_l990088* movement;    // 0x38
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

static inline UnkCrouchMoveState_l990088* FindState(UnkCrouchMovement_l990088* movement, s32 kind) {
    UnkCrouchMoveState_l990088** it = movement->states;
    UnkCrouchMoveState_l990088** end = it + movement->state_count;
    for (; it != end; ++it) {
        if ((*it)->kind == kind)
            return *it;
    }
    return nullptr;
}

// The track the query found.
static inline CCharClassAllowCrouchRepositionTrack* Track(const UnkTrackQuery& query) {
    return reinterpret_cast<CCharClassAllowCrouchRepositionTrack*>(query.result);
}

static inline bool HasAction(const base::global::CStrId& action) {
    return action.data != &g_string_pool->empty;
}

// Sends the action to the owner's animation (mode 0, all flags, as UnkSpitSend).
static inline void SendAction(UnkCrouchState_l990088* self, const base::global::CStrId& action,
                              base::reflection::UnkReflTypeIdArg* mode, base::reflection::UnkReflTypeIdArg* mask) {
    UnkAnimationComponent* animation = self->owner->animation;
    u64 hash = action.data->Key();
    mode->id = 0;
    mask->id = UnkAll_SpitSend().value;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_unk_710164b958,
                                          &g_unk_7172769740, mask);
}

void fn_7100990088(UnkCrouchState_l990088* self, s32 kind) {
    fn_71009eaa88(self->movement);
    fn_710099d6f0(reinterpret_cast<UnkStandState_A6_b70*>(self));
    if (kind == 8) {
        if (UnkCrouchMoveState_l990088* state = FindState(self->movement, 8))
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

    base::reflection::UnkReflTypeIdArg forward_mode;
    UnkTrackQuery query = {CCharClassAllowCrouchRepositionTrack::refl_GetClass(), nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &query);
    if (!query.result)
        return;

    UnkCrouchEdge_l990088 behind;
    UnkCrouchEdge_l990088 ahead;
    base::reflection::UnkReflTypeIdArg forward_mask;
    base::reflection::UnkReflTypeIdArg backward_mode;
    base::reflection::UnkReflTypeIdArg backward_mask;
    self->movement->vf_0x2e8(&behind, nullptr, &ahead, nullptr);
    if (ahead.IsValid() && behind.IsValid() && ahead.distance < 78.5f && behind.distance < 78.5f) {
        // Room on both sides: stay.
    } else if (ahead.IsValid() && ahead.distance < 48.5f) {
        self->offset = 48.5f - ahead.distance;
    } else if (behind.IsValid() && behind.distance < 30.0f) {
        self->offset = -(30.0f - behind.distance);
    }

    f32 offset = self->offset;
    if (offset > 0.0f && HasAction(Track(query)->sActionForward))
        SendAction(self, Track(query)->sActionForward, &forward_mode, &forward_mask);
    else if (offset < 0.0f && HasAction(Track(query)->sActionBackward))
        SendAction(self, Track(query)->sActionBackward, &backward_mode, &backward_mask);
    self->offset = 0.0f;
}
