// Unit 2666 Lua binding: puts the player's movement (+0x208) into its interact state (id 12) with default
// interact params: the state takes the params, then the movement's state machine switches to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkInteractRequest.h"
#include "game/UnkStateMachine_710091ec2c.h"
#include "game/UnkTU2553.h"
#include "reflected/CSamusInteractMovementState/CParams.h"
#include "types.h"

struct lua_State;

// The player's movement, seen as the one that runs the state machine.
struct UnkMovement_l07c470 {
    u8 pad_0x0[0x2cf8];
    UnkStateMachine_710091ec2c machine;  // 0x2cf8
};

struct UnkPlayer_l07c470 {
    u8 pad_0x0[0x208];
    UnkAccessTarget_la70e48* movement;
};

// Hands the interact state (id 12) its params and requests it, if the interact params are movement params.
static inline void RequestInteract(UnkMovement_l07c470* movement, UnkInteractParams* params) {
    if (!fn_710009d50c(CSamusInteractMovementState::CParams::refl_GetClass(), fn_71009b0304()))
        return;
    if (base::State* state = base::FindState(movement->machine.states, 12))
        state->SetArgument(params);
    movement->machine.Request(12, 15);
}

s32 fn_710107c470(lua_State* L) {
    auto* player = reinterpret_cast<UnkPlayer_l07c470*>(fn_7100dec788(g_unk_7101d47310));
    if (UnkAccessTarget_la70e48* movement = player->movement) {
        // CSamusMovementState::CParams (vtable g_unk_7101a22cb8) with the interact state's vtable
        // (g_unk_7101a874c0).
        UnkInteractParams params;
        RequestInteract(reinterpret_cast<UnkMovement_l07c470*>(movement), &params);
    }
    return 0;
}
