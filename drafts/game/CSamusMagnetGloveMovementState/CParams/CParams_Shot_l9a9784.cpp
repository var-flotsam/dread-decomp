// CSamusMagnetGloveMovementState::CParams unit: fills the animation request of a shot, taken in place or (with
// the morph ball) from the player's movement, and tells which through a flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1730.h"
#include "types.h"

using base::global::CStrId;

struct UnkSamusMovementB47;
bool fn_71009ebe04(UnkSamusMovementB47* self);

struct UnkSamusMovement_l9eaf78;
bool fn_71009eaf78(UnkSamusMovement_l9eaf78* self, const u64* key, void* arg, u32 value, const base::math::Vector3* from,
                   base::math::Vector3* out);

struct UnkMagnetPlatform_l91ae74;
bool fn_710091ae74(UnkMagnetPlatform_l91ae74* self);
void* fn_71009ad458(void* target);

struct UnkGloveState_l9a9784 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
};

bool fn_710098afac(UnkGloveState_l9a9784* state, void* a, void* b, void* c);

struct UnkGloveAnim_l9a9784 {
    u8 pad_0x0[0x158];
    void* field_0x158;
};

struct UnkGloveMovement_l9a9784 {
    void** vtable;
    u8 pad_0x8[0x3b8 - 0x8];
    UnkGloveAnim_l9a9784* field_0x3b8;
    UnkGloveAnim_l9a9784* field_0x3c0;
    u8 pad_0x3c8[0x3d0 - 0x3c8];
    u32 field_0x3d0;
    u8 pad_0x3d4[0x2d18 - 0x3d4];
    base::UnkCountedArray<UnkGloveState_l9a9784*, 16> states;  // 0x2d18

    void vf_0x288() { reinterpret_cast<void (*)(UnkGloveMovement_l9a9784*)>(vtable[0x288 / 8])(this); }
};

struct UnkGloveOwner_l9a9784 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x270 - 0x228];
    UnkInventory* inventory;  // 0x270
};

struct UnkGloveTarget_l9a9784 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkGloveParams_l9a9784 {
    u8 pad_0x0[0x30];
    UnkGloveOwner_l9a9784* owner;  // 0x30
    UnkGloveMovement_l9a9784* movement;  // 0x38
    u8 pad_0x40[0x1c4 - 0x40];
    u8 field_0x1c4[4];
    u8 pad_0x1c8[0x1e8 - 0x1c8];
    UnkGloveTarget_l9a9784* field_0x1e8;
};

struct UnkGloveInput_l9a9784 {
    u8 pad_0x0[0x48];
    base::math::Vector3 pos;  // 0x48
};

struct UnkGlovePlayer_l9a9784 {
    u8 pad_0x0[0x200];
    UnkGloveMovement_l9a9784* movement;  // 0x200
};

struct UnkGloveHolder_l9a9784 {
    u8 pad_0x0[0x10];
    UnkGlovePlayer_l9a9784* player;  // 0x10
};

struct UnkGloveManager_l9a9784 {
    u8 pad_0x0[0x29a0];
    UnkGloveHolder_l9a9784* holder;  // 0x29a0
};

static inline void* AnimOf(UnkGloveMovement_l9a9784* movement) {
    UnkGloveAnim_l9a9784* anim = movement->field_0x3c0;
    if (!anim)
        anim = movement->field_0x3b8;
    return anim ? anim->field_0x158 : nullptr;
}

// The id table names its tracks 0x12f0 and 0x12f8 inside a gap of its placeholder layout.
static inline const CStrId& ShotId(u32 index) {
    return reinterpret_cast<const CStrId*>(GameManagerIdTable().pad_0x12c8)[index];
}

// Switches to the track that allows an early jump, when the owner has one playing.
static inline void UseEarlyJump(UnkAnimationComponent* animation, u64 id, u64& key, ActionBlendTime& blend) {
    if (fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(id), nullptr)) {
        key = id;
        blend = g_action_blend_time_zero;
    }
}

static inline CGameBBPropID& Qid_l9a9784(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

bool fn_71009a9784(UnkGloveParams_l9a9784* self, void* arg1, UnkGloveInput_l9a9784* input, ActionInsertRequest* out,
                   bool* morphed) {
    if (self->field_0x1e8 && self->field_0x1e8->field_0x10) {
        void* object = fn_71009ad458(self->field_0x1e8->field_0x10);
        if (object && fn_710091ae74(static_cast<UnkMagnetPlatform_l91ae74*>(object)))
            return false;
    }

    void* anim = AnimOf(self->movement);
    if (!fn_710098afac(base::FindState(self->movement->states, 1), arg1, self->field_0x1c4, input))
        return false;

    base::math::Vector3 pos = input->pos;
    u64 key = ShotId(5).data->Key();
    UnkAnimationComponent* animation = self->owner->animation;
    ActionBlendTime blend = {kNoBoneMask, {0.06f, kAnimTimeSeconds}};
    bool has_track = fn_710117b348(animation, fn_7100bfb658());
    if (has_track)
        UseEarlyJump(animation, 0xcbf6c73aa7b5b849, key, blend);
    base::math::Vector3 end(0.0f, 0.0f, 0.0f);
    if (!fn_71009ebe04(reinterpret_cast<UnkSamusMovementB47*>(self->movement)) &&
        fn_71009eaf78(reinterpret_cast<UnkSamusMovement_l9eaf78*>(self->movement), &key, anim,
                      self->movement->field_0x3d0, &pos, &end)) {
        *morphed = false;
        *out = ActionInsertRequest(key, blend, g_anim_time_ref_start, 9, base::global::timeline::AllLayers().bits);
        return true;
    }

    UnkGloveManager_l9a9784* manager = reinterpret_cast<UnkGloveManager_l9a9784*>(g_unk_7101d47310);
    if (!manager->holder)
        return false;
    UnkGlovePlayer_l9a9784* player = manager->holder->player;
    if (!player)
        return false;
    if (!fn_71011428bc(self->owner->inventory, Qid_l9a9784(g_unk_717275a8d8)))
        return false;

    base::math::Vector3 player_pos = pos;
    UnkGloveMovement_l9a9784* player_movement = player->movement;
    player_movement->vf_0x288();
    void* player_anim = AnimOf(player_movement);
    key = ShotId(6).data->Key();
    if (has_track)
        UseEarlyJump(animation, 0xffdf32709742b79c, key, blend);
    base::math::Vector3 player_end(0.0f, 0.0f, 0.0f);
    if (!fn_71009ebe04(reinterpret_cast<UnkSamusMovementB47*>(self->movement)) &&
        fn_71009eaf78(reinterpret_cast<UnkSamusMovement_l9eaf78*>(self->movement), &key, player_anim,
                      self->movement->field_0x3d0, &player_pos, &player_end)) {
        *morphed = true;
        *out = ActionInsertRequest(key, blend, g_anim_time_ref_start, 9, base::global::timeline::AllLayers().bits);
        return true;
    }
    return false;
}
