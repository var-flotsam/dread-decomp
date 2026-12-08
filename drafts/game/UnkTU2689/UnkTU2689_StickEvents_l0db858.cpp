// Unit 2689 (the player movement): fn_71010db858 turns the current stick axes into press, hold, repeat
// and release events against the previous axes, appending them to a fixed-capacity event list.
// Names and layouts are placeholders.
#include "types.h"

u64 fn_710006c578(char* p0);

struct UnkStickEvent_l0db858 {
    u32 id;
    u32 state;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    bool active;
    u8 field_0x15[3];
    f32 value;

    UnkStickEvent_l0db858(u32 id_, u32 state_, f32 value_) : id(id_), state(state_), active(true), value(value_) {}
};
static_assert(sizeof(UnkStickEvent_l0db858) == 0x1c, "layout");

struct UnkStickEventList_l0db858 {
    u8 pad_0x0[0x38];
    u32 capacity;  // 0x38
    u32 count;  // 0x3c
    UnkStickEvent_l0db858* data;  // 0x40

    void Push(const UnkStickEvent_l0db858& event) {
        if (count < capacity) {
            data[count] = event;
            count++;
        }
    }
};

struct UnkStickAxes_l0db858 {
    f32 x;
    f32 y;
};

struct UnkStickOwner_l0db858 {
    u8 pad_0x0[0x700];
    bool was_active;  // 0x700
    u8 pad_0x701[0x7];
    char axes[0x8];  // 0x708
    u32 active;  // 0x710
};

enum {
    kAxisX = 1,
    kAxisY = 2,
    kRepeatX = 0x1000,
    kRepeatY = 0x2000,
    kPressed = 1,
    kHeld = 2,
    kReleased = 3,
};

void fn_71010db858(UnkStickOwner_l0db858* self, UnkStickEventList_l0db858* events, f32 prev_x, f32 prev_y) {
    if (self->active != 0) {
        UnkStickAxes_l0db858 axes = *(const UnkStickAxes_l0db858*)fn_710006c578(self->axes);
        f32 x = axes.x;
        f32 y = axes.y;
        bool x_zero = x == 0.0f;
        bool prev_x_zero = prev_x == 0.0f;
        bool y_zero = y == 0.0f;
        bool prev_y_zero = prev_y == 0.0f;

        if (prev_x_zero && !x_zero)
            events->Push(UnkStickEvent_l0db858(kAxisX, kPressed, x));
        if (x < 0.0f || x > 0.0f) {
            events->Push(UnkStickEvent_l0db858(kAxisX, kHeld, x));
            events->Push(UnkStickEvent_l0db858(kRepeatX, kHeld, x));
        } else if (x_zero && !prev_x_zero) {
            events->Push(UnkStickEvent_l0db858(kAxisX, kReleased, x));
        }

        if (prev_y_zero && !y_zero)
            events->Push(UnkStickEvent_l0db858(kAxisY, kPressed, y));
        if (y < 0.0f || y > 0.0f) {
            events->Push(UnkStickEvent_l0db858(kAxisY, kHeld, y));
            events->Push(UnkStickEvent_l0db858(kRepeatY, kHeld, y));
        } else if (y_zero && !prev_y_zero) {
            events->Push(UnkStickEvent_l0db858(kAxisY, kReleased, y));
        }
    } else if (prev_x != 0.0f && self->was_active) {
        u32 count = events->count;
        for (u64 i = 0; i < count; i++) {
            if (events->data[i].id == kAxisX)
                goto done;
        }
        events->Push(UnkStickEvent_l0db858(kAxisX, kReleased, 0.0f));
    }
done:
    self->was_active = self->active != 0;
}
