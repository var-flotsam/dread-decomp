// CMorphBallMovement's unit: the ball's timers for one frame. Counts the timers down, measures the time
// and distance since the ball left the ground and the time it has been falling, and drops the flag at
// +0x2608 once it has fallen for longer than 0.06 seconds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkTU1428.h"
#include "types.h"

struct UnkMorphBallDamp;

struct UnkBallPlace_l94360c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
};

struct UnkBallTimers_l94360c {
    u8 pad_0x0[0x30];
    UnkBallPlace_l94360c* place;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool airborne;  // 0xf9
    u8 pad_0xfa[2];
    f32 field_0xfc;
    u8 pad_0x100[0x1dc - 0x100];
    f32 velocity_y;  // 0x1dc
    u8 pad_0x1e0[0x2288 - 0x1e0];
    u32 state;  // 0x2288
    u8 pad_0x228c[0x23b1 - 0x228c];
    bool field_0x23b1;
    bool field_0x23b2;
    f32 air_time;  // 0x23b4
    f32 field_0x23b8;
    u8 pad_0x23bc[0x23c4 - 0x23bc];
    f32 field_0x23c4;
    f32 field_0x23c8;
    u8 pad_0x23cc[0x2414 - 0x23cc];
    f32 start_y;     // 0x2414
    f32 max_rise;    // 0x2418
    f32 start_x;     // 0x241c
    f32 max_travel;  // 0x2420
    u8 pad_0x2424[0x251c - 0x2424];
    f32 field_0x251c;
    f32 field_0x2520;
    u8 pad_0x2524[4];
    f32 field_0x2528;
    u8 pad_0x252c[0x2544 - 0x252c];
    f32 state_time;  // 0x2544
    u8 pad_0x2548[0x2608 - 0x2548];
    bool field_0x2608;
    f32 falling_time;  // 0x260c
    f32 fall_time;     // 0x2610
    u8 pad_0x2614[0x2620 - 0x2614];
    f32 field_0x2620;
    u8 pad_0x2624[0x2650 - 0x2624];
    f32 field_0x2650;
    f32 turn_time;  // 0x2654
    f32 field_0x2658;
};
static_assert(__builtin_offsetof(UnkBallTimers_l94360c, field_0x23b1) == 0x23b1, "layout");
static_assert(__builtin_offsetof(UnkBallTimers_l94360c, field_0x2658) == 0x2658, "layout");




static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

static inline void CountDown(f32& timer, f32 dt) {
    if (timer > 0.0f) {
        timer -= dt;
        if (timer < 0.0f)
            timer = 0.0f;
    }
}

void fn_710094360c(UnkBallTimers_l94360c* self, f32 dt) {
    if (self->field_0x2620 > 0.0f) {
        self->field_0x2620 -= dt;
        if (self->field_0x2620 <= 0.0f)
            self->field_0x2620 = 0.0f;
    }
    CountDown(self->field_0x23c4, dt);
    CountDown(self->field_0x23c8, dt);
    CountDown(self->field_0xfc, dt);
    CountDown(self->field_0x251c, dt);
    if (self->state_time > 0.0f) {
        self->state_time -= dt;
        if (self->state_time < 0.0f) {
            self->state_time = 0.0f;
            if (self->state != 2)
                fn_710093efdc(reinterpret_cast<UnkMorphBall_eb64*>(self), 2, 0, 1);
        }
    }
    CountDown(self->field_0x2520, dt);
    CountDown(self->field_0x2528, dt);


    if (self->airborne) {
        if (self->air_time != 0.0f)
            self->air_time += dt;
        UnkBallPlace_l94360c* place = self->place;
        f32 travel = fabsf(place->x - self->start_x);
        if (travel > self->max_travel)
            self->max_travel = travel;
        f32 rise = place->y - self->start_y;
        if (rise > self->max_rise)
            self->max_rise = rise;

        f32 velocity = self->velocity_y;
        self->falling_time = !IsNearZero(velocity) && velocity < 0.0f ? self->falling_time + dt : 0.0f;
        if (velocity < 0.0f)
            self->fall_time += dt;
        else
            self->fall_time = 0.0f;
    } else {
        self->field_0x23b1 = false;
        self->field_0x23b2 = false;
        self->air_time = 0.0f;
        self->falling_time = 0.0f;
        self->fall_time = 0.0f;
        self->field_0x2608 = false;
    }
    if (self->field_0x2608 && self->fall_time > 0.06f)
        self->field_0x2608 = false;

    CountDown(self->field_0x2650, dt);
    if (fn_71009438e8(reinterpret_cast<UnkMorphBallDamp*>(self)))
        self->turn_time += dt;
    CountDown(self->field_0x2658, dt);
    if (self->field_0x23b8 > 0.0f) {
        f32 left = self->field_0x23b8 - dt;
        self->field_0x23b8 = left > 0.0f ? left : 0.0f;
    }
}
