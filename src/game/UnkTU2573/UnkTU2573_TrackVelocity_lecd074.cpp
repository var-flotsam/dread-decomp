// Unit 2573: samples the followed object's position, derives its velocity over the time step and keeps the
// largest velocity seen along the axis the tracker asks for.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTrackedPoint_lecd074 {
    f32 x, y, z;
};

struct UnkTrackedObject_lecd074 {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38, the translation in the last column
    u8 pad_0x68[0x198];
    void* field_0x200;

    bool CanMove(f32 dt) const {
        const bool is_active = field_0x200 != nullptr;
        return dt > 0.0f && is_active;
    }
};

struct UnkTrackedHolder_lecd074 {
    u8 pad_0x0[0x10];
    UnkTrackedObject_lecd074* object;  // 0x10
};

struct UnkVelocityTracker_lecd074 {
    u8 pad_0x0[0x21];
    u8 resets_peak : 1;  // 0x21
    u8 pad_0x22[0x4e];
    UnkTrackedHolder_lecd074* holder;  // 0x70
    u8 pad_0x78[0x28];
    UnkTrackedPoint_lecd074 peak;           // 0xa0
    UnkTrackedPoint_lecd074 last_position;  // 0xac
    f32 direction_x;                        // 0xb8
    f32 direction_y;                        // 0xbc

    UnkTrackedObject_lecd074* Object() const { return holder ? holder->object : nullptr; }
};
static_assert(__builtin_offsetof(UnkVelocityTracker_lecd074, direction_y) == 0xbc, "tracker layout");

// The velocity when it points the way of `direction`, else zero.
static inline f32 AlongDirection(f32 velocity, f32 direction) {
    f32 result = 0.0f;
    if ((velocity > 0.0f && direction > 0.0f) || (velocity < 0.0f && direction < 0.0f))
        result = velocity;
    return result;
}

void fn_7100ecd074(UnkVelocityTracker_lecd074* self, f32 dt) {
    const UnkTrackedObject_lecd074* object = self->Object();
    if (object && object->CanMove(dt)) {
        const f32 last_x = self->last_position.x;
        const f32 last_y = self->last_position.y;
        const UnkTrackedPoint_lecd074 position = {object->transform[0][3], object->transform[1][3],
                                                  object->transform[2][3]};
        self->last_position = position;
        const f32 delta_x = self->last_position.x - last_x;
        const f32 delta_y = self->last_position.y - last_y;
        const f32 velocity_x = delta_x / dt;
        const f32 velocity_y = delta_y / dt;
        const f32 speed_x = AlongDirection(velocity_x, self->direction_x);
        const f32 speed_y = AlongDirection(velocity_y, self->direction_y);

        if (self->direction_x >= 1.0f) {
            if (self->peak.x < speed_x)
                self->peak.x = speed_x;
        } else if (self->direction_x <= -1.0f) {
            if (self->peak.x > speed_x)
                self->peak.x = speed_x;
        } else if (self->direction_y >= 1.0f) {
            if (self->peak.y < speed_y)
                self->peak.y = speed_y;
        } else if (self->direction_y <= -1.0f) {
            if (self->peak.y > speed_y)
                self->peak.y = speed_y;
        }
    }
    if (self->resets_peak) {
        self->peak.x = 0.0f;
        self->peak.y = 0.0f;
        self->peak.z = 0.0f;
    }
}
