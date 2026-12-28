// UnkTU211: writes each listed entry of an output table with a 3-vector blended between three keyed vectors by
// the progress of a timed object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU208.h"
#include "types.h"

struct UnkTimed_ovb0167;

struct UnkVec3_l194890 {
    f32 x;
    f32 y;
    f32 z;

    UnkVec3_l194890() {}
    UnkVec3_l194890(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    UnkVec3_l194890(const UnkVec3_l194890& other) : x(other.x), y(other.y), z(other.z) {}
    UnkVec3_l194890& operator=(const UnkVec3_l194890& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct UnkBlendTarget_l194890 {
    u8 pad_0x0[8];
    UnkTimed_ovb0167* timed_0x8;
    u8 pad_0x10[0x10];
    UnkVec3_l194890* table_0x20;
};

struct UnkBlendKeys_l194890 {
    u8 pad_0x0[8];
    UnkBlendTarget_l194890* target_0x8;
    f32 end_0x10;
    f32 hold_0x14;
    UnkVec3_l194890 start_0x18;
    UnkVec3_l194890 middle_0x24;
    UnkVec3_l194890 last_0x30;
};

static inline UnkVec3_l194890 Blend(const UnkVec3_l194890& from, const UnkVec3_l194890& to, f32 t) {
    if (t >= 1.0f)
        return to;
    f32 rest = 1.0f - t;
    f32 x = rest * from.x;
    f32 y = rest * from.y;
    f32 z = rest * from.z;
    x += t * to.x;
    y += t * to.y;
    z += t * to.z;
    return UnkVec3_l194890(x, y, z);
}

void fn_7100194890(UnkBlendKeys_l194890* self, const u32* indices, u32 count) {
    UnkTimed_ovb0167* timed = self->target_0x8->timed_0x8;
    for (; count != 0; --count, ++indices) {
        u32 index = *indices;
        f32 time = fn_710016cdd0(timed, index);
        UnkVec3_l194890 value;
        if (time <= 0.0f) {
            value = self->start_0x18;
        } else if (time < self->end_0x10) {
            value = Blend(self->start_0x18, self->middle_0x24, time / self->end_0x10);
        } else if (time < self->hold_0x14) {
            value = self->middle_0x24;
        } else {
            value = self->last_0x30;
            if (time < 1.0f) {
                f32 t = (1.0f - time) / (1.0f - self->hold_0x14);
                if (t >= 1.0f) {
                    value = self->middle_0x24;
                } else {
                    f32 x = value.x;
                    f32 y = value.y;
                    f32 z = value.z;
                    f32 rest = 1.0f - t;
                    x *= rest;
                    y *= rest;
                    z *= rest;
                    x += t * self->middle_0x24.x;
                    y += t * self->middle_0x24.y;
                    z += t * self->middle_0x24.z;
                    value = UnkVec3_l194890(x, y, z);
                }
            }
        }
        self->target_0x8->table_0x20[index] = value;
    }
}
