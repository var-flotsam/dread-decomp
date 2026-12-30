// CSamusAirMovementState::CParams's unit (tools/tu_map.py unit 1455): whether another jump may start in the
// air. The movement (+0x38) must allow it (fn_71009e75e8) with nothing left at +0x51ac, and the game manager
// must not block it. With the tunable's bAllowKickJumpWithSpaceJump it may; otherwise, with ITEM_DOUBLE_JUMP (and the
// manager's byte at +0x430 clear) or ITEM_SPACE_JUMP in the owner's (+0x30) inventory (+0x270), the player's
// state fn_7100df5874 decides.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1501.h"
#include "reflected/CSamusAirMovementState/CTunableSamusAirMovementState.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkInventory;
struct UnkPlayer;

extern CSamusAirMovementState::CTunableSamusAirMovementState g_tunable_samus_air_movement_state;

// The game manager's bytes that this function reads.
struct UnkManagerFlags_l98d5a0 {
    u8 pad_0x0[0xc4];
    u8 field_0xc4;
    u8 pad_0xc5;
    u8 field_0xc6;
    u8 pad_0xc7;
    u32 field_0xc8;
    u8 pad_0xcc[0x40];
    u8 field_0x10c;
    u8 pad_0x10d[0x430 - 0x10d];
    u8 field_0x430;

    // Unless it is active and gated, the gate (+0xc6) decides.
    bool AllowsJump() const {
        if ((field_0xc8 || field_0x10c) && field_0xc4)
            return field_0xc6 != 0;
        return true;
    }
};
static_assert(__builtin_offsetof(UnkManagerFlags_l98d5a0, field_0x430) == 0x430, "layout");

struct UnkAirMovement_l98d5a0 {
    u8 pad_0x0[0x51ac];
    f32 field_0x51ac;
};

struct UnkAirOwner_l98d5a0 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;  // 0x270
};

struct UnkAirParams_l98d5a0 {
    u8 pad_0x0[0x30];
    UnkAirOwner_l98d5a0* owner;        // 0x30
    UnkAirMovement_l98d5a0* movement;  // 0x38

    bool MovementAllowsJump() const {
        return fn_71009e75e8(reinterpret_cast<UnkFlagged*>(movement)) && !(movement->field_0x51ac > 0.0f);
    }
};

static inline const UnkManagerFlags_l98d5a0* ManagerFlags() {
    return reinterpret_cast<const UnkManagerFlags_l98d5a0*>(g_unk_7101d47310);
}

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid_l98d5a0(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

bool fn_710098d5a0(UnkAirParams_l98d5a0* self) {
    if (!self->MovementAllowsJump())
        return false;
    bool allowed = ManagerFlags()->AllowsJump();
    if (!allowed || g_tunable_samus_air_movement_state.bAllowKickJumpWithSpaceJump)
        return allowed;
    if (fn_71011428bc(self->owner->inventory, Qid_l98d5a0(g_unk_717275a898)) && !ManagerFlags()->field_0x430)
        return fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    if (fn_71011428bc(self->owner->inventory, Qid_l98d5a0(g_unk_717275a958)))
        return fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    return true;
}
