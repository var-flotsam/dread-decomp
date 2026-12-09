// CSamusHangMovementState::CParams unit: picks the hang animation track (the id table's slot, or the
// ignore-track id when the owner is in that class), asks the movement for a position, and plays it; when that
// fails and the player has the morph ball item, retries with the second track and sends a request record.
// Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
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

struct UnkHangVec3_l9a0f30 {
    f32 x, y, z;
    UnkHangVec3_l9a0f30() : x(0), y(0), z(0) {}
    UnkHangVec3_l9a0f30(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkHangTarget_l9a0f30 {
    u8 pad_0x0[0x158];
    u64 field_0x158;
};

struct UnkHangMove_l9a0f30 {
    void (**vtable)(UnkHangMove_l9a0f30*);
    u8 pad_0x8[0x3b8 - 8];
    UnkHangTarget_l9a0f30* field_0x3b8;
    UnkHangTarget_l9a0f30* field_0x3c0;
    u8 pad_0x3c8[8];
    u32 field_0x3d0;

    u64 Target() const {
        UnkHangTarget_l9a0f30* target = field_0x3c0;
        if (!target)
            target = field_0x3b8;
        return target ? target->field_0x158 : 0;
    }
};

struct UnkHangOwner_l9a0f30 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x270 - 0x228];
    UnkInventory* inventory;  // 0x270
};

struct UnkHangParams_l9a0f30 {
    u8 pad_0x0[0x30];
    UnkHangOwner_l9a0f30* owner;  // 0x30
    UnkHangMove_l9a0f30* move;    // 0x38
    u8 pad_0x40[0x190 - 0x40];
    UnkHangVec3_l9a0f30 position;  // 0x190
};

struct UnkHangPlayerHolder;
struct UnkHangGameManager_l9a0f30 {
    u8 pad_0x0[0x29a0];
    UnkHangPlayerHolder* holder;  // 0x29a0
};

struct UnkHangPlayer_l9a0f30 {
    u8 pad_0x0[0x200];
    UnkHangMove_l9a0f30* move;  // 0x200
};

struct UnkHangPlayerHolder {
    u8 pad_0x0[0x10];
    UnkHangPlayer_l9a0f30* player;  // 0x10
};

// The id table's two hang tracks, past the slots the table names.
struct UnkHangTracks_l9a0f30 {
    u8 pad_0x0[0x12f0];
    CStrId first;   // 0x12f0
    CStrId second;  // 0x12f8
};

struct UnkHangRequest_l9a0f30 {
    u64 hash;
    u64 desc_a[2];
    u64 desc_b;
    u32 desc_b_value;
    u32 mode;
    u32 mask;
};

struct UnkHangDescPair_l9a0f30 {
    u64 value;
    u32 extra;
};

bool fn_71009ebe04(UnkHangMove_l9a0f30* move);
bool fn_71009eaf78(UnkHangMove_l9a0f30* move, u64* track, u64 target, u32 flags, UnkHangVec3_l9a0f30* in,
                   UnkHangVec3_l9a0f30* out);
bool fn_71009e8218(UnkHangMove_l9a0f30* move, const UnkHangRequest_l9a0f30* request, bool flag);

static inline const UnkHangTracks_l9a0f30& Tracks() {
    return *reinterpret_cast<const UnkHangTracks_l9a0f30*>(&GameManagerIdTable());
}

bool fn_71009a0f30(UnkHangParams_l9a0f30* self, const u8* request) {
    if (!self->owner)
        return false;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return false;
    u64 target = self->move->Target();
    f32 in_x = *reinterpret_cast<const f32*>(request + 0x10);
    f32 in_y = *reinterpret_cast<const f32*>(request + 0x20);
    f32 in_z = *reinterpret_cast<const f32*>(request + 0x30);
    UnkHangVec3_l9a0f30 in = {in_x, in_y, in_z};
    u64 track = Tracks().first.data->Key();
    bool in_class = fn_710117b348(animation, fn_7100bfb658());
    if (in_class && fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                  reinterpret_cast<void*>(0xcbf6c73aa7b5b849), nullptr))
        track = 0xcbf6c73aa7b5b849;
    UnkHangVec3_l9a0f30 out;
    if (!fn_71009ebe04(self->move) && fn_71009eaf78(self->move, &track, target, self->move->field_0x3d0, &in, &out)) {
        self->position = out;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 2;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, track, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_zero,
                                              &g_anim_time_ref_start, &mask);
        self->move->vtable[0x380 / 8](self->move);
        return true;
    }

    UnkHangGameManager_l9a0f30* manager = reinterpret_cast<UnkHangGameManager_l9a0f30*>(g_unk_7101d47310);
    if (!manager->holder)
        return false;
    UnkHangPlayer_l9a0f30* player = manager->holder->player;
    if (!player)
        return false;
    UnkInventory* inventory = self->owner->inventory;
    CGameBBPropID& qid = ItemQualifiedId(g_unk_717275a8d8);
    if ((u64)qid.id.data == (u64)g_string_pool + 0x10)
        fn_7100ae9a10(&qid, ItemSource(g_unk_717275a8d8), g_empty_str_id);
    if (!fn_71011428bc(inventory, qid))
        return false;

    UnkHangVec3_l9a0f30 in2 = in;
    UnkHangMove_l9a0f30* player_move = player->move;
    player_move->vtable[0x288 / 8](player_move);
    u64 target2 = player_move->Target();
    track = Tracks().second.data->Key();
    if (in_class && fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                  reinterpret_cast<void*>(0xffdf32709742b79c), nullptr))
        track = 0xffdf32709742b79c;
    UnkHangVec3_l9a0f30 out2;
    if (fn_71009ebe04(self->move))
        return false;
    if (!fn_71009eaf78(self->move, &track, target2, self->move->field_0x3d0, &in2, &out2))
        return false;
    self->position = out2;
    UnkHangMove_l9a0f30* move = self->move;
    const UnkHangDescPair_l9a0f30* a = reinterpret_cast<const UnkHangDescPair_l9a0f30*>(&g_action_blend_time_zero);
    const UnkHangDescPair_l9a0f30* b = reinterpret_cast<const UnkHangDescPair_l9a0f30*>(&g_anim_time_ref_start);
    UnkHangRequest_l9a0f30 req;
    req.hash = track;
    req.desc_a[0] = a->value;
    req.desc_a[1] = *(reinterpret_cast<const u64*>(&g_action_blend_time_zero) + 1);
    req.desc_b = b->value;
    req.desc_b_value = b->extra;
    req.mode = 1;
    req.mask = base::global::timeline::AllLayers().bits;
    fn_71009e8218(move, &req, false);
    self->move->vtable[0x380 / 8](self->move);
    return true;
}
