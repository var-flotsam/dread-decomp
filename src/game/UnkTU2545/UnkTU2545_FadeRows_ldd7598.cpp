// Unit 2545 (tools/tu_map.py): adds the elapsed time to the flow's timer, polls for a skip, fades the rows
// in one after another (0.8 s each) and, once all have faded in (or it was skipped), moves to state 8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "game/UnkGuiDisplayObject.h"
#include "base/UnkCountedArray.h"
#include "game/UnkTU2545.h"
#include "game/UnkTU2747.h"
#include "types.h"

struct UnkPanel_b0277;
using UnkGuiObj = UnkGuiDisplayObject;

struct UnkFlowRow_ldd7598 {
    UnkGuiDisplayObject* label;
    UnkGuiDisplayObject* value;
    u8 pad_0x10[0x18];
};

struct UnkFlowMachine_ldd7598 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(base::State* previous, base::State* next);  // after entering
    virtual void vf_0x28(base::State* current, base::State* next);   // after leaving

    u64 field_0x8;
    base::State* current;
    base::State* previous;
    base::UnkCountedArray<base::State*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 9;

    base::State* FindState(s32 id) { return base::FindState(states, id); }

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        base::State* cur = current;
        if (!cur || cur->id != id) {
            if (base::State* next = FindState(id)) {
                if (cur) {
                    cur->OnLeave(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->OnEnter(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};

struct UnkFlow_ldd7598 : UnkFlowMachine_ldd7598 {
    u32 field_0xac;
    f32 time;
    u8 pad_0xb4[0x198 - 0xb4];
    UnkFlowRow_ldd7598 rows[5];
    u32 row_count;
    u8 pad_0x264[0x269 - 0x264];
    bool skip;
};
static_assert(__builtin_offsetof(UnkFlow_ldd7598, time) == 0xb0, "layout");
static_assert(__builtin_offsetof(UnkFlow_ldd7598, row_count) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkFlow_ldd7598, skip) == 0x269, "layout");
static_assert(__builtin_offsetof(UnkFlowMachine_ldd7598, pending) == 0xa4, "layout");

static inline f32 Clamp01(f32 v) {
    return v <= 0.0f ? 0.0f : (!(v >= 1.0f) ? v : 1.0f);
}

static const f32 kRowFadeTime = 0.8f;

void fn_7100dd7598(UnkFlow_ldd7598* self, f32 dt) {
    fn_7100dd60fc(reinterpret_cast<UnkPanel_b0277*>(self));
    self->time += dt;
    f32 total = self->row_count * kRowFadeTime;
    for (u32 i = 0; i < self->row_count; ++i) {
        f32 alpha = Clamp01(Clamp01((self->time - i * kRowFadeTime) / kRowFadeTime) * 2.0f);
        fn_71011cfba8(self->rows[i].value, alpha);
        fn_71011cfba8(self->rows[i].label, alpha);
    }
    if (self->time >= total || self->skip)
        self->RequestState(8);
}
