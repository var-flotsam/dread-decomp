// Unit 2635: resets a music-state holder: returns its state machine to state 0 and, in mode 2, fades
// every music channel out. Names and layouts are placeholders.
#include "game/UnkMask.h"
#include "game/UnkStateMachineFind.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkState_lfd0998 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Enter(s32 previous_id);
    virtual void Exit(s32 next_id);
    u64 field_0x8;
    s32 id;  // 0x10
};

struct UnkMusicStep_lfd0998 : UnkState_lfd0998 {};

// The states are only 4-aligned after the count.
struct UnkStateMachine_lfd0998 {
    static const s32 kNone = 0x7fffffff;

    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEnter(UnkState_lfd0998* previous, UnkState_lfd0998* next);
    virtual void OnExit(UnkState_lfd0998* current, UnkMusicStep_lfd0998* next);
    u64 field_0x8;
    UnkState_lfd0998* current;   // 0x10
    UnkState_lfd0998* previous;  // 0x18
    base::UnkCountedArray<UnkMusicStep_lfd0998*, 1> states;  // 0x20

    UnkMusicStep_lfd0998** FindSlot(s32 id) {
        for (UnkMusicStep_lfd0998 **it = states.begin(), **end = states.end(); it != end; ++it) {
            if ((*it)->id == id)
                return it;
        }
        return nullptr;
    }

    UnkMusicStep_lfd0998* Find(s32 id) {
        UnkMusicStep_lfd0998** slot = FindSlot(id);
        return slot ? *slot : nullptr;
    }

    void ChangeState(UnkMusicStep_lfd0998* next) {
        if (current) {
            current->Exit(0);
            OnExit(current, next);
        }
        previous = current;
        current = next;
        if (next) {
            next->Enter(previous ? previous->id : kNone);
            OnEnter(previous, next);
        }
    }

    void SetState(s32 id) {
        if (current && current->id == id)
            return;
        ChangeState(Find(id));
    }
};

struct UnkMusicOwner_lfd0998 {
    u8 pad_0x0[0x8];
    void* music;  // 0x8
};

struct UnkMusicState_lfd0998 {
    u8 pad_0x0[0x8];
    UnkMusicOwner_lfd0998* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkStateMachine_lfd0998 machine;  // 0x30
    u8 pad_0x60[0x74];
    s32 field_0xd4;
    bool field_0xd8;
    u8 pad_0xd9[0xa87];
    u32 field_0xb60;
    bool field_0xb64;
};
static_assert(__builtin_offsetof(UnkMusicState_lfd0998, field_0xd4) == 0xd4, "");
static_assert(__builtin_offsetof(UnkMusicState_lfd0998, field_0xb60) == 0xb60, "");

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
    self->field_0xb60 = self->machine.current->id;
    self->field_0xd4 = 0;
    if (!self->field_0xd8) {
        self->machine.SetState(0);
        self->field_0xd4 = 0x7fffffff;
    }
    if (mode == 2) {
        void* music = self->owner ? self->owner->music : nullptr;
        fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMaskAll4(), UnkMaskOf<UnkMusicMaskTag>::All(), 0.0f);
        self->field_0xb60 = 0;
    }
}
