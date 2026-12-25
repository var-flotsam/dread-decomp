// CElectricGeneratorComponent's unit: the level-change use. Runs the "Scenario.OnLevelChangeUse" script, asks
// the user's movement for the interact state, fades the screen, then starts the use (fn_7100aa0b04) and
// requests state 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkInteractRequest.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2656.h"
#include "types.h"

extern const u8 g_unk_710164b570[] __attribute__((visibility("hidden")));

struct UnkGeneratorUser_la7d74c {
    u8 pad_0x0[0x208];
    UnkInteractMovement* movement;  // 0x208
};

struct UnkElectricGenerator_la7d74c {
    u8 pad_0x0[0x100];
    UnkUsableStateMachine machine;  // 0x100
};
static_assert(__builtin_offsetof(UnkElectricGenerator_la7d74c, machine) == 0x100, "layout");

// The movement's interact state.
static const u32 kInteractState_la7d74c = 12;

// Gives the interact state its parameters and asks the movement for it, when they are movement parameters.
static inline void StartInteract(UnkInteractMovement* movement, const UnkInteractParams* params) {
    if (!fn_710009d50c(CSamusInteractMovementState::CParams::refl_GetClass(),
                       CSamusMovementState::CParams::refl_GetClass()))
        return;
    UnkInteractMoveState* state;
    if (movement->machine.Find(kInteractState_la7d74c, state))
        state->Configure(params);
    movement->machine.pending = kInteractState_la7d74c;
    if (!movement->machine.busy)
        movement->machine.ApplyPending();
}

static inline void FadeToBlack() {
    void* fade = g_unk_7101d47310->field_0x1040;
    base::math::CVector3D color;
    color.x = 0.0f;
    color.y = 0.0f;
    color.z = 0.0f;
    fn_7101053c14(fade, 0.033f, 1.0f, &color, 1.0f);
}

bool fn_7100a7d74c(UnkElectricGenerator_la7d74c* self, UnkGeneratorUser_la7d74c* user, const char* const* level) {
    if (!user)
        return false;
    fn_7100000790("Scenario.OnLevelChangeUse", "s", *level ? *level : g_empty_text);
    if (UnkInteractMovement* movement = user->movement) {
        UnkInteractParams params;
        StartInteract(movement, &params);
    }
    FadeToBlack();
    u64 a = fn_7100aa1f50(reinterpret_cast<UnkShipRecharge_A5_b73*>(self), 1);
    u64 b = fn_7100aa1888(reinterpret_cast<UnkShipRecharge_A5_b73*>(self), 1);
    fn_7100aa0b04(reinterpret_cast<UnkUsableVirt_A6_b62*>(self), a, b, g_unk_710164b570);
    self->machine.Request(1);
    return true;
}
