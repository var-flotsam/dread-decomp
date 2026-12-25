// Unit 2544 (tools/tu_map.py): updates the boss rush's screen (+0xdf8), counting its time, and moves the rush
// to the state the screen's answer asks for.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkScreen_ldd2ca8;
s32 fn_7100dd2ca8(UnkScreen_ldd2ca8* self, f32 dt);

struct UnkRushState_ldcafbc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkRushMachine_ldcafbc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkRushState_ldcafbc* previous, UnkRushState_ldcafbc* next);  // after entering
    virtual void vf_0x28(UnkRushState_ldcafbc* current, UnkRushState_ldcafbc* next);   // after leaving

    u64 field_0x8;
    UnkRushState_ldcafbc* current;
    UnkRushState_ldcafbc* previous;
    base::UnkCountedArray<UnkRushState_ldcafbc*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 4;

    UnkRushState_ldcafbc* FindState(s32 id) { return base::FindState(states, id); }

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkRushState_ldcafbc* cur = current;
        if (!cur || cur->id != id) {
            if (UnkRushState_ldcafbc* next = FindState(id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};
static_assert(__builtin_offsetof(UnkRushMachine_ldcafbc, pending) == 0xa4, "layout");

struct UnkRush_ldcafbc {
    void* vtable;
    UnkRushMachine_ldcafbc machine;  // 0x8
    u8 pad_0xb8[0xdf0 - 0xb8];
    f32 screen_time;  // 0xdf0
    u8 pad_0xdf4[4];
    u8 screen[1];  // 0xdf8

    UnkScreen_ldd2ca8* Screen() { return reinterpret_cast<UnkScreen_ldd2ca8*>(screen); }
};
static_assert(__builtin_offsetof(UnkRush_ldcafbc, screen) == 0xdf8, "layout");

void fn_7100dcafbc(UnkRush_ldcafbc* self, f32 dt) {
    self->screen_time += dt;
    switch (fn_7100dd2ca8(self->Screen(), dt)) {
    case 1:
        self->machine.RequestState(2);
        break;
    case 2:
        self->machine.RequestState(1);
        break;
    }
}
