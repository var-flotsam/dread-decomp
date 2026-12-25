// CSamusAirMovementState::CParams unit (1455): whether the air state may hand over to the magnet glove, and
// if so the glove state's own check, direct (fn_71009a64cc) or with the owner's stick (fn_71009a6310).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/math/IsNear.h"
#include "game/CAbilityGhostAura.h"
#include "game/CInventoryComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkInventory;
struct UnkAbility;
struct UnkMagnetCheckState_ovb0082;
struct UnkMagnetRequest_ovb0082;

bool fn_71009a6310(UnkMagnetCheckState_ovb0082* self, f32 x, f32 y, f32 speed, const UnkAirWords_B71a6* words,
                   UnkMagnetRequest_ovb0082* req);

struct UnkAirMoveState_B71a6 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 id;
};

struct UnkAirMove_B71a6 {
    u8 pad_0x0[0x2d18];
    base::UnkCountedArray<UnkAirMoveState_B71a6*, 1> states;  // capacity unknown
};

// The stick as the owner keeps it, copied member by member.
struct UnkStick_l98abc0 {
    f32 x;
    f32 y;
    UnkStick_l98abc0(const UnkStick_l98abc0& other) : x(other.x), y(other.y) {}

    // 0 at rest, else 1.
    f32 Speed() const { return IsNear(x, 0.0f) && IsNear(y, 0.0f) ? 0.0f : 1.0f; }
};

struct UnkAirParamsData_l98abc0 {
    u8 pad_0x0[0x9ec];
    UnkStick_l98abc0 stick;  // 0x9ec

    UnkStick_l98abc0 Stick() const { return stick; }
};

struct UnkAirOwner_l98abc0 {
    u8 pad_0x0[0x1d8];
    UnkAirParamsData_l98abc0* params;  // 0x1d8
    u8 pad_0x1e0[0x90];
    UnkInventory* inventory;  // 0x270
};

struct UnkAirState_l98abc0 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
    u8 pad_0x14[0x1c];
    UnkAirOwner_l98abc0* owner;  // 0x30
    UnkAirMove_B71a6* movement;  // 0x38
};

static inline const CGameBBPropID& ItemId_l98abc0(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline UnkAirMoveState_B71a6* CurrentState(UnkAirState_l98abc0* self) {
    UnkAirMove_B71a6* movement = self->movement;
    u32 kind = fn_71009a60fc();
    return kind <= 14 ? base::FindState(movement->states, kind) : nullptr;
}

struct UnkAirState_l989278;

bool fn_710098abc0(UnkAirState_l989278* state, const UnkAirWords_B71a6* words, UnkAirRequest_B71a6* req, bool direct,
                   bool forced) {
    auto* self = reinterpret_cast<UnkAirState_l98abc0*>(state);
    UnkInventory* inventory = self->owner->inventory;
    if (fn_7101142928(inventory, ItemId_l98abc0(g_unk_717275a9d8)) == 0.0f || self->kind == 13)
        return false;
    UnkAbility* ability = fn_7100df554c(g_unk_7101d47310);
    if (ability && !forced && fn_7100309568(ability) - 3 < 4)
        return false;
    if (direct)
        return fn_71009a64cc(CurrentState(self), words, 1, req, 0);
    const UnkStick_l98abc0 stick = self->owner->params->Stick();
    f32 speed = stick.Speed();
    return fn_71009a6310(reinterpret_cast<UnkMagnetCheckState_ovb0082*>(CurrentState(self)), stick.x, stick.y, speed,
                         words, reinterpret_cast<UnkMagnetRequest_ovb0082*>(req));
}
