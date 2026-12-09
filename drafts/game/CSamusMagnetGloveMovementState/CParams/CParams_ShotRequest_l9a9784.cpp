// CSamusMagnetGloveMovementState::CParams unit: asks the owner's movement for the animation request of a shot
// (fills the request, and says through a flag whether the morph ball variant was chosen).
// Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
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
bool fn_71009ebe04(UnkSamusMovementB47* movement);

struct UnkGloveTarget_l9a9784 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkGloveFinder_l9a9784 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkGloveVec_l9a9784 {
    f32 x, y, z;
    UnkGloveVec_l9a9784(const f32* p) : x(p[0]), y(p[1]), z(p[2]) {}
    UnkGloveVec_l9a9784(const UnkGloveVec_l9a9784& o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkGloveResult_l9a9784 {
    u64 field_0x0;
    u32 field_0x8;
};

struct UnkGloveAnim_l9a9784 {
    u8 pad_0x0[0x158];
    void* field_0x158;
};

struct UnkGloveParams_l9a9784;

struct __attribute__((packed)) UnkGloveMovement_l9a9784 {
    void (**vtable)(UnkGloveMovement_l9a9784*);
    u8 pad_0x8[0x3b8 - 0x8];
    UnkGloveAnim_l9a9784* field_0x3b8;
    UnkGloveAnim_l9a9784* field_0x3c0;
    u8 pad_0x3c8[0x3d0 - 0x3c8];
    u32 field_0x3d0;
    u8 pad_0x3d4[0x2d18 - 0x3d4];
    u32 finder_count;  // 0x2d18
    UnkGloveFinder_l9a9784* finders[1];  // 0x2d1c
};

struct UnkGloveOwner_l9a9784 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x270 - 0x228];
    UnkInventory* inventory;  // 0x270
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
    f32 x, y, z;  // 0x48
};

struct UnkGloveRequest_l9a9784 {
    u64 key;
    u64 sub_id;        // 0x8
    u64 blend_word;    // 0x10
    u64 blend_kind;    // 0x18
    u32 blend_value;   // 0x20
    u32 flags;         // 0x24
    u32 mask;          // 0x28
};

struct UnkGlovePair_l9a9784 {
    u64 first;
    u64 second;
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

struct UnkGloveIdTable_l9a9784 {
    u8 pad_0x0[0x12f0];
    CStrId field_0x12f0;
    CStrId field_0x12f8;
};

void* fn_71009ad458(void* target);
bool fn_710091ae74(void* object);
bool fn_710098afac(void* finder, void* a, void* b, void* c);
bool fn_71009eaf78(UnkSamusMovementB47* movement, u64* key, void* anim, u32 arg, UnkGloveVec_l9a9784* pos,
                   UnkGloveResult_l9a9784* result);

static void* AnimOf(UnkGloveMovement_l9a9784* movement) {
    UnkGloveAnim_l9a9784* anim = movement->field_0x3c0;
    if (!anim)
        anim = movement->field_0x3b8;
    return anim ? anim->field_0x158 : nullptr;
}

static void Fill(UnkGloveRequest_l9a9784* out, u64 key, u64 sub_id, u64 blend_word) {
    const UnkGlovePair_l9a9784* desc = reinterpret_cast<const UnkGlovePair_l9a9784*>(&g_anim_time_ref_start);
    u32 blend_value = *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(desc) + 8);
    u64 blend_kind = desc->first;
    u32 mask = base::global::timeline::AllLayers().bits;
    out->blend_value = blend_value;
    out->flags = 9;
    out->key = key;
    out->sub_id = sub_id;
    out->mask = mask;
    out->blend_word = blend_word;
    out->blend_kind = blend_kind;
}

bool fn_71009a9784(UnkGloveParams_l9a9784* self, void* arg1, UnkGloveInput_l9a9784* input, UnkGloveRequest_l9a9784* out,
                   bool* flag) {
    if (self->field_0x1e8 && self->field_0x1e8->field_0x10) {
        if (void* object = fn_71009ad458(self->field_0x1e8->field_0x10)) {
            if (fn_710091ae74(object))
                return false;
        }
    }

    UnkGloveMovement_l9a9784* movement = self->movement;
    void* anim = AnimOf(movement);
    UnkGloveFinder_l9a9784* finder = nullptr;
    UnkGloveFinder_l9a9784** end = movement->finders + movement->finder_count;
    for (UnkGloveFinder_l9a9784** it = movement->finders; it != end; ++it) {
        if ((*it)->kind == 1) {
            finder = *it;
            break;
        }
    }
    if (!fn_710098afac(finder, arg1, self->field_0x1c4, input))
        return false;

    UnkGloveVec_l9a9784 pos(&input->x);
    u64 key = reinterpret_cast<UnkGloveIdTable_l9a9784&>(GameManagerIdTable()).field_0x12f0.data->Key();
    UnkAnimationComponent* animation = self->owner->animation;
    u64 blend_word = 0x13d75c28f;
    bool has_track = fn_710117b348(animation, fn_7100bfb658());
    u64 sub_id = -1;
    if (has_track && fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(0xcbf6c73aa7b5b849), nullptr)) {
        key = 0xcbf6c73aa7b5b849;
        const UnkGlovePair_l9a9784* pair = reinterpret_cast<const UnkGlovePair_l9a9784*>(&g_action_blend_time_zero);
        sub_id = pair->first;
        blend_word = pair->second;
    }
    UnkGloveResult_l9a9784 result = {0, 0};
    if (!fn_71009ebe04(reinterpret_cast<UnkSamusMovementB47*>(self->movement)) &&
        fn_71009eaf78(reinterpret_cast<UnkSamusMovementB47*>(self->movement), &key, anim, self->movement->field_0x3d0,
                      &pos, &result)) {
        *flag = false;
        Fill(out, key, sub_id, blend_word);
        return true;
    }

    UnkGloveManager_l9a9784* manager = reinterpret_cast<UnkGloveManager_l9a9784*>(g_unk_7101d47310);
    if (!manager->holder)
        return false;
    UnkGlovePlayer_l9a9784* player = manager->holder->player;
    if (!player)
        return false;
    UnkInventory* inventory = self->owner->inventory;
    CGameBBPropID& qid = ItemQualifiedId(g_unk_717275a8d8);
    if ((u64)qid.id.data == (u64)g_string_pool + 0x10)
        fn_7100ae9a10(&qid, ItemSource(g_unk_717275a8d8), g_empty_str_id);
    if (!fn_71011428bc(inventory, qid))
        return false;

    UnkGloveVec_l9a9784 pos2(pos);
    UnkGloveMovement_l9a9784* player_movement = player->movement;
    player_movement->vtable[0x288 / 8](player_movement);
    void* anim2 = AnimOf(player_movement);
    key = reinterpret_cast<UnkGloveIdTable_l9a9784&>(GameManagerIdTable()).field_0x12f8.data->Key();
    if (has_track && fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(0xffdf32709742b79c), nullptr)) {
        key = 0xffdf32709742b79c;
        const UnkGlovePair_l9a9784* pair = reinterpret_cast<const UnkGlovePair_l9a9784*>(&g_action_blend_time_zero);
        sub_id = pair->first;
        blend_word = pair->second;
    }
    UnkGloveResult_l9a9784 result2 = {0, 0};
    if (fn_71009ebe04(reinterpret_cast<UnkSamusMovementB47*>(self->movement)))
        return false;
    if (!fn_71009eaf78(reinterpret_cast<UnkSamusMovementB47*>(self->movement), &key, anim2,
                       self->movement->field_0x3d0, &pos2, &result2))
        return false;
    *flag = true;
    Fill(out, key, sub_id, blend_word);
    return true;
}
