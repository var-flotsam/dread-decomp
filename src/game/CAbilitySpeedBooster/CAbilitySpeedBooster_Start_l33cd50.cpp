// CAbilitySpeedBooster's unit: unless the boost's state machine (+0x3a8) is in state 1, makes the ability active,
// asks the machine for a state (none is 4) and pushes the owner's movement on at its speed, clamped to its top
// speed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkTU1501.h"
#include "types.h"

struct UnkMove_b152;

struct UnkBoostStates_l33cd50 : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 3, 4> {
    bool IsIn(u32 id) const { return current && current->id == id; }

    static bool MustWait(bool valid, bool updating) { return !valid || updating; }

    // Asks for state `id`; a valid one is switched to now unless the machine is busy.
    void Request(u32 id) {
        pending = id;
        if (MustWait(id <= 3, busy))
            return;
        ApplyPending();
    }
};

struct UnkBoostMovement_l33cd50 {
    u8 pad_0x0[0x1d8];
    f32 speed;        // 0x1d8
    f32 field_0x1dc;  // the velocity's other two components
    f32 field_0x1e0;
};
static_assert(__builtin_offsetof(UnkBoostMovement_l33cd50, field_0x1e0) == 0x1e0, "layout");

struct UnkBoostOwner_l33cd50 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
};

struct UnkSpeedBooster_l33cd50;

struct UnkSpeedBoosterVtbl_l33cd50 {
    void* pad_0x0[0xa0 / 8];
    void (*setActive)(UnkSpeedBooster_l33cd50* self, bool active);  // 0xa0
};

struct UnkSpeedBooster_l33cd50 {
    const UnkSpeedBoosterVtbl_l33cd50* vtbl;
    u8 pad_0x8[0xc0 - 0x8];
    UnkBoostOwner_l33cd50* owner;  // 0xc0
    u8 pad_0xc8[0x3a3 - 0xc8];
    bool field_0x3a3;
    UnkBoostStates_l33cd50 states;  // 0x3a8
};
static_assert(__builtin_offsetof(UnkSpeedBooster_l33cd50, field_0x3a3) == 0x3a3, "layout");
static_assert(__builtin_offsetof(UnkSpeedBooster_l33cd50, states) == 0x3a8, "layout");

static inline f32 Clamp(f32 value, f32 low, f32 high) {
    return value <= low ? low : (high <= value ? high : value);
}

void fn_710033cd50(UnkUnit435Self* unit, u32 state) {
    UnkSpeedBooster_l33cd50* self = reinterpret_cast<UnkSpeedBooster_l33cd50*>(unit);
    if (self->states.IsIn(1))
        return;
    UnkActor* actor = self->owner->actor;
    auto* movement = actor ? static_cast<UnkBoostMovement_l33cd50*>(actor->field_0x208) : nullptr;
    self->vtbl->setActive(self, true);
    self->field_0x3a3 = false;
    self->states.Request(state);
    if (movement) {
        UnkMovementVec_71010d08d4 velocity;
        f32 speed = movement->speed;
        velocity.y = movement->field_0x1dc;
        velocity.z = movement->field_0x1e0;
        f32 top = fn_71009e754c(reinterpret_cast<UnkMove_b152*>(movement));
        velocity.x = Clamp(speed, -top, top);
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement), &velocity, true);
    }
}
