// CSamusHangMovementState::CParams unit: starts the hang animation, from this movement's own position or, when it does
// not fit there and the player has the morph ball, from the player's movement; keeps the position it ends at.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkSamusMovementB47;

struct UnkSamusMovement_l9eaf78;
bool fn_71009eaf78(UnkSamusMovement_l9eaf78* self, const u64* key, void* arg, u32 value, const base::math::Vector3* from,
                   base::math::Vector3* out);

struct UnkMove_b152;
struct UnkRequest_7101176ea8;
bool fn_71009e8218(UnkMove_b152* self, const UnkRequest_7101176ea8* request, bool flag);

struct UnkHangAnim_l9a0f30 {
    u8 pad_0x0[0x158];
    void* field_0x158;
};

struct UnkHangMovement_l9a0f30 {
    void** vtable;
    u8 pad_0x8[0x3b8 - 0x8];
    UnkHangAnim_l9a0f30* field_0x3b8;
    UnkHangAnim_l9a0f30* field_0x3c0;
    u8 pad_0x3c8[0x3d0 - 0x3c8];
    u32 field_0x3d0;

    void vf_0x288() { reinterpret_cast<void (*)(UnkHangMovement_l9a0f30*)>(vtable[0x288 / 8])(this); }
    void vf_0x380() { reinterpret_cast<void (*)(UnkHangMovement_l9a0f30*)>(vtable[0x380 / 8])(this); }
};

struct UnkHangOwner_l9a0f30 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x270 - 0x228];
    UnkInventory* inventory;  // 0x270
};

struct UnkHangParams_l9a0f30 {
    u8 pad_0x0[0x30];
    UnkHangOwner_l9a0f30* owner;        // 0x30
    UnkHangMovement_l9a0f30* movement;  // 0x38
    u8 pad_0x40[0x190 - 0x40];
    Vector3 position;  // 0x190
};

// What the hang starts from: its position is the last column of a row-major transform.
struct UnkHangInput_l9a0f30 {
    u32 field_0x0;
    f32 transform[3][4];  // 0x4

    Vector3 Position() const { return Vector3(transform[0][3], transform[1][3], transform[2][3]); }
};

struct UnkHangPlayer_l9a0f30 {
    u8 pad_0x0[0x200];
    UnkHangMovement_l9a0f30* movement;  // 0x200
};

struct UnkHangHolder_l9a0f30 {
    u8 pad_0x0[0x10];
    UnkHangPlayer_l9a0f30* player;  // 0x10
};

struct UnkHangManager_l9a0f30 {
    u8 pad_0x0[0x29a0];
    UnkHangHolder_l9a0f30* holder;  // 0x29a0
};

static inline void* AnimOf(UnkHangMovement_l9a0f30* movement) {
    UnkHangAnim_l9a0f30* anim = movement->field_0x3c0;
    if (!anim)
        anim = movement->field_0x3b8;
    return anim ? anim->field_0x158 : nullptr;
}

// The id table names its tracks 0x12f0 and 0x12f8 inside a gap of its placeholder layout.
static inline const CStrId& HangId(u32 index) {
    return reinterpret_cast<const CStrId*>(GameManagerIdTable().pad_0x12c8)[index];
}

// Switches to the track that allows an early jump, when the owner has one playing.
static inline void UseEarlyJump(UnkAnimationComponent* animation, u64 id, u64& key) {
    if (fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(id), nullptr))
        key = id;
}

static inline CGameBBPropID& Qid_l9a0f30(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

// Hands the request to the movement, which plays it.
static inline void Send(UnkHangMovement_l9a0f30* movement, const ActionInsertRequest& request) {
    fn_71009e8218(reinterpret_cast<UnkMove_b152*>(movement), reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
                  false);
}

// Plays the hang where it fits; false when it does not fit anywhere.
static inline bool PlayHang(UnkHangParams_l9a0f30* self, const UnkHangInput_l9a0f30* input) {
    if (!self->owner)
        return false;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return false;

    void* anim = AnimOf(self->movement);
    Vector3 pos = input->Position();
    u64 key = HangId(5).data->Key();
    bool has_track = fn_710117b348(animation, fn_7100bfb658());
    if (has_track)
        UseEarlyJump(animation, 0xcbf6c73aa7b5b849, key);
    Vector3 end(0.0f, 0.0f, 0.0f);
    if (!fn_71009ebe04(reinterpret_cast<UnkSamusMovementB47*>(self->movement)) &&
        fn_71009eaf78(reinterpret_cast<UnkSamusMovement_l9eaf78*>(self->movement), &key, anim,
                      self->movement->field_0x3d0, &pos, &end)) {
        self->position = end;
        UnkSendAction(animation, key, 0xf4061ff25a2163d6, 2, g_action_blend_time_zero, g_anim_time_ref_start,
                      base::global::timeline::AllLayers().bits);
        return true;
    }

    UnkHangManager_l9a0f30* manager = reinterpret_cast<UnkHangManager_l9a0f30*>(g_unk_7101d47310);
    UnkHangPlayer_l9a0f30* player = manager->holder ? manager->holder->player : nullptr;
    if (player && fn_71011428bc(self->owner->inventory, Qid_l9a0f30(g_unk_717275a8d8))) {
        Vector3 player_pos = pos;
        UnkHangMovement_l9a0f30* player_movement = player->movement;
        player_movement->vf_0x288();
        void* player_anim = AnimOf(player_movement);
        key = HangId(6).data->Key();
        if (has_track)
            UseEarlyJump(animation, 0xffdf32709742b79c, key);
        Vector3 player_end(0.0f, 0.0f, 0.0f);
        if (!fn_71009ebe04(reinterpret_cast<UnkSamusMovementB47*>(self->movement)) &&
            fn_71009eaf78(reinterpret_cast<UnkSamusMovement_l9eaf78*>(self->movement), &key, player_anim,
                          self->movement->field_0x3d0, &player_pos, &player_end)) {
            self->position = player_end;
            Send(self->movement, ActionInsertRequest(key, g_action_blend_time_zero, g_anim_time_ref_start, 1,
                                                     base::global::timeline::AllLayers().bits));
            return true;
        }
    }
    return false;
}

struct UnkHangState_l9a02f4;
struct UnkHangUpdate_l9a02f4;

bool fn_71009a0f30(UnkHangState_l9a02f4* state, UnkHangUpdate_l9a02f4* update) {
    UnkHangParams_l9a0f30* self = reinterpret_cast<UnkHangParams_l9a0f30*>(state);
    if (!PlayHang(self, reinterpret_cast<const UnkHangInput_l9a0f30*>(update)))
        return false;
    self->movement->vf_0x380();
    return true;
}
