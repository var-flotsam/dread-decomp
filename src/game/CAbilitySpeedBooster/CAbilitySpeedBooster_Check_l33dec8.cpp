// CAbilitySpeedBooster's unit (tools/tu_map.py): the ability's per-frame check. Moves the boost state machine to
// state 3 when the owner may not keep boosting, else keeps the boost animation in step.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSlomoFlags.h"
#include "types.h"

struct UnkBoostState_l33dec8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

// The boost state machine: 4 meaning no state.
struct UnkBoostMachine_l33dec8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkBoostState_l33dec8* previous, UnkBoostState_l33dec8* next);
    virtual void vf_0x28(UnkBoostState_l33dec8* current, UnkBoostState_l33dec8* next);

    u64 field_0x8;
    UnkBoostState_l33dec8* current;
    UnkBoostState_l33dec8* previous;
    base::UnkCountedArray<UnkBoostState_l33dec8*, 16> states;
    s32 pending;
    bool busy;

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkBoostState_l33dec8* cur = current;
        if (!cur || cur->id != id) {
            if (UnkBoostState_l33dec8* next = base::FindState(states, id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : 4);
                vf_0x20(previous, next);
            }
        }
        pending = 4;
    }
};

struct UnkBoostSamusMovement_l33dec8 {
    u8 pad_0x0[0xc0];
    f32 max_speed;  // 0xc0
};

struct UnkBoostPlayer_l33dec8 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* movement;  // 0x10
    u8 pad_0x18[0xf9 - 0x18];
    bool limited;  // 0xf9
    u8 pad_0xfa[0x200 - 0xfa];
    f32 speed;  // 0x200
};

struct UnkBoostOther_l33dec8 {
    u8 pad_0x0[0x7c];
    f32 field_0x7c;
};

struct UnkBoostActor_l33dec8 {
    u8 pad_0x0[0x208];
    UnkBoostPlayer_l33dec8* player;    // 0x208
    UnkBoostOther_l33dec8* field_0x210;
    u8 pad_0x218[0x8];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkBoostOwner_l33dec8 {
    u8 pad_0x0[0x30];
    UnkBoostActor_l33dec8* actor;  // 0x30
};

struct UnkSpeedBooster_l33dec8 {
    u8 pad_0x0[0xc0];
    UnkBoostOwner_l33dec8* owner;  // 0xc0
    u8 pad_0xc8[0x3a2 - 0xc8];
    bool animating;  // 0x3a2
    u8 pad_0x3a3[0x3a8 - 0x3a3];
    UnkBoostMachine_l33dec8 machine;  // 0x3a8
};
static_assert(__builtin_offsetof(UnkSpeedBooster_l33dec8, machine.pending) == 0x44c, "layout");

// CAbilitySpeedBooster's tunable.
struct UnkSpeedBoosterTunable_l33dec8 {
    u8 pad_0x0[0x38];
    u8 track_only;  // 0x38, not 0 when the track alone restricts the boost
};

static inline const UnkSpeedBoosterTunable_l33dec8& Tunable() {
    return reinterpret_cast<const UnkSpeedBoosterTunable_l33dec8&>(g_tunable_ability_speed_booster);
}

static inline bool ManagerAllows() {
    UnkGameManager* manager = g_unk_7101d47310;
    UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
    return (manager->field_0xc8 != 0 || manager->field_0x10c) && slomo->enabled && !slomo->paused;
}

// Starts or stops the boost layer when the player's boosting changed; whether the player is boosting.
static inline bool UpdateAnimation(UnkSpeedBooster_l33dec8* self) {
    UnkBoostActor_l33dec8* actor = self->owner->actor;
    UnkBoostPlayer_l33dec8* player = actor->player;
    if (!player)
        return false;
    UnkActorTarget* animation = reinterpret_cast<UnkActorTarget*>(actor->animation);
    bool on = fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(player));
    if (self->animating == on)
        return on;
    if (on) {
        fn_710117662c(animation, 3, 1, true, true, -1.0f);
        return true;
    }
    fn_7101178e08(animation, 3, true, true, -1.0f);
    return false;
}

void fn_710033dec8(UnkSpeedBooster_l33dec8* self) {
    UnkBoostActor_l33dec8* actor = self->owner->actor;
    if (!actor)
        return;
    UnkBoostPlayer_l33dec8* player = actor->player;
    if (!player) {
        if (UnkBoostOther_l33dec8* other = actor->field_0x210) {
            if (other->field_0x7c == 0.0f || ManagerAllows())
                self->machine.RequestState(3);
        }
        return;
    }
    base::reflection::ReflectedObject* movement = player->movement;
    auto* samus = movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_7100795584())
                      ? reinterpret_cast<UnkBoostSamusMovement_l33dec8*>(movement)
                      : nullptr;
    UnkAnimationComponent* animation = actor->animation;
    if (!animation)
        return;
    bool restricted = fn_710117b348(animation, fn_7100d268c8());
    if (restricted & (Tunable().track_only == 0))
        restricted = fn_710117ae38(animation, GameManagerIdTable().field_0x1e50.data->Key(), false);
    bool stop = !restricted || ManagerAllows();
    if (samus && stop)
        stop = !player->limited || player->speed > samus->max_speed;
    if (stop)
        self->machine.RequestState(3);
    else
        self->animating = UpdateAnimation(self);
}
