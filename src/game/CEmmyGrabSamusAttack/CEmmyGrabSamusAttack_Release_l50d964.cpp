// CEmmyGrabSamusAttack's unit (tools/tu_map.py): a grab update. Fades the level and restarts the effects;
// unless the player's class ignores melee tracks, runs the countdown at +0x6bc down and, once it is over,
// asks the state machine for state 10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CEmmyGrabSamusAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkColorIn_710050f26c.h"
#include "game/UnkEmmyGrabSamusAttack.h"
#include "game/UnkGameManager.h"
#include "game/UnkRGB_710050f26c.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkColor_710050f26c {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
};

struct UnkGrabSm_b61;
struct UnkGrabUpdate_l50d964;
struct UnkEmmyGrab_l50dbec;
void fn_710050dbec(UnkEmmyGrab_l50dbec* self);

struct UnkGrabUpdate_l50d964 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x18];
    UnkGrabStateMachine_l507d24 state_machine;  // 0x28
    u8 pad_0xd8[0x6b4 - 0xd8];
    f32 timer;      // 0x6b4
    u8 pad_0x6b8[0x4];
    f32 countdown;  // 0x6bc
    u8 pad_0x6c0[0xc];
    f32 field_0x6cc;
    f32 field_0x6d0;
    f32 level;  // 0x6d4
    u8 pad_0x6d8[0x790 - 0x6d8];
    bool field_0x790;

    void Fade(f32 dt) {
        field_0x6cc = 0.0f;
        f32 faded = level - dt * 0.8f;
        faded = !(faded < 0.0f) ? faded : 0.0f;
        level = faded;
        fn_710050f26c(reinterpret_cast<UnkStruct_710050f26c*>(this), field_0x6d0,
                      Addr(UnkColorIn_710050f26c{{0.8f, 0.0f, 0.0f}, faded}), field_0x6cc,
                      Addr(UnkColor_710050f26c{1.0f, 0.0f, 0.0f, faded}), 0.2f);
    }

    template <class T>
    static const T* Addr(const T& value) {
        return &value;
    }
};
static_assert(__builtin_offsetof(UnkGrabUpdate_l50d964, field_0x790) == 0x790, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710050d964(UnkGrabUpdate_l50d964* self, f32 dt) {
    self->timer += dt;
    self->Fade(dt);
    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310));
    if (fn_710117b348(static_cast<UnkAnimationComponent*>(player->field_0x220), fn_7100d0ebf8())) {
        self->Fade(dt);
        return;
    }
    CEmmyGrabSamusAttack_UpdateEffectsFromCountdown(reinterpret_cast<UnkGrabSm_b61*>(self));
    f32 before = self->countdown;
    self->countdown -= dt;
    if (self->field_0x790 && before > 0.2f && self->countdown <= 0.2f)
        fn_710050dbec(reinterpret_cast<UnkEmmyGrab_l50dbec*>(self));
    if (self->field_0x790 &&
        fn_7101179c3c(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0xf4061ff25a2163d6))
        return;
    if (self->countdown <= 0.0f)
        self->state_machine.Request(10);
}
