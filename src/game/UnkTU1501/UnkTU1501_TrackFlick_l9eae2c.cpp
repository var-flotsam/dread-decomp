// CSamusMovement's unit (unit 1501): tracks a stick flick (the stick x past -0.7071 with y at 1.0, then back past
// +0.7071) in the movement's input state at +0x5190; a flick counts once the stick has been through both ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkObjectState_l9eae2c {
    u8 pad_0x0[0x10];
    u32 kind;  // 0x10
};

struct UnkObject_l9eae2c {
    u8 pad_0x0[0x50];
    UnkObjectState_l9eae2c* state;  // 0x50
};

struct UnkActor_l9eae2c {
    u8 pad_0x0[0x2b0];
    UnkObject_l9eae2c* field_0x2b0;  // 0x2b0
};

struct UnkFlick_l9eae2c {
    s32 count;      // 0x0
    u32 completed;  // 0x4
    bool armed;     // 0x8
    u8 pad_0x9[3];
    u32 field_0xc;
    u32 field_0x10;
    u16 field_0x14;

    void Reset() {
        count = 0;
        completed = 0;
        armed = false;
        field_0x10 = field_0xc;
    }
};

struct UnkMovement_l9eae2c {
    u8 pad_0x0[0x30];
    UnkActor_l9eae2c* actor;  // 0x30
    u8 pad_0x38[0x6b4];
    f32 stick_x;  // 0x6ec
    f32 stick_y;  // 0x6f0
    u8 pad_0x6f4[0x4a9c];
    UnkFlick_l9eae2c flick;  // 0x5190
};
static_assert(__builtin_offsetof(UnkMovement_l9eae2c, stick_x) == 0x6ec, "layout");
static_assert(__builtin_offsetof(UnkMovement_l9eae2c, flick) == 0x5190, "layout");

static inline bool IsNear(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

void fn_71009eae2c(UnkMovement_l9eae2c* self) {
    UnkObject_l9eae2c* object = self->actor->field_0x2b0;
    if (object && object->state && (object->state->kind == 2 || object->state->kind == 3)) {
        self->flick.Reset();
        return;
    }

    UnkFlick_l9eae2c& flick = self->flick;
    flick.completed = 0;
    if (flick.armed) {
        if (self->stick_x < -0.70710678f && IsNear(self->stick_y, 1.0f)) {
            flick.armed = false;
            flick.field_0x10 = 0;
            if (flick.count++ >= 1) {
                flick.completed = 1;
                flick.field_0x14 = 1;
            }
            return;
        }
    } else if (self->stick_y <= 0.5f) {
        flick.armed = true;
        return;
    }

    if (flick.count == 1 && self->stick_x > 0.70710678f && IsNear(self->stick_y, 1.0f)) {
        flick.armed = false;
        flick.count = 0;
        flick.field_0x10 = flick.field_0xc;
        flick.completed = 0;
    }
}
