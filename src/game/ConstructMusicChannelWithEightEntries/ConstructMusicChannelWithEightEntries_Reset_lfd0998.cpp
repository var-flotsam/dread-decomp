// Unit 2635: resets a music state holder: returns its state machine to state 0 and, in mode 2, fades every
// music channel out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "game/UnkMask.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

struct UnkMusicOwner_lfd0998 {
    u8 pad_0x0[0x8];
    UnkMusicMgr_b0019* music;  // 0x8
};

struct UnkMusicMachine_lfd0998 : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 0x7ffffffe, 0x7fffffff> {
    // Asks for a state and switches to it now, unless an update is running.
    void RequestState(u32 id) {
        pending = id;
        if (!busy)
            ApplyPending();
    }
};

struct UnkMusicState_lfd0998 {
    u8 pad_0x0[0x8];
    UnkMusicOwner_lfd0998* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkMusicMachine_lfd0998 machine;  // 0x30
    u8 pad_0xe0[0xa80];
    u32 last_state;    // 0xb60
    bool field_0xb64;  // 0xb64
};
static_assert(__builtin_offsetof(UnkMusicState_lfd0998, last_state) == 0xb60, "layout");

inline const UnkMask& UnkMaskNone4() {
    static UnkMask s asm("g_unk_71727bdf70");
    return s;
}
inline const UnkMask& UnkMaskAll4() {
    static UnkMask s asm("g_unk_71727bdf60")(~UnkMaskNone4().bits & 0xf);
    return s;
}

void fn_7100fd0998(UnkMusicState_lfd0998* self, s32 mode) {
    self->field_0xb64 = false;
    self->last_state = self->machine.current->id;
    self->machine.RequestState(0);
    if (mode == 2) {
        UnkMusicMgr_b0019* music = self->owner ? self->owner->music : nullptr;
        fn_7100fd7b44(music, UnkMaskAll4(), UnkMaskOf<UnkMusicMaskTag>::All(), 0.0f);
        self->last_state = 0;
    }
}
