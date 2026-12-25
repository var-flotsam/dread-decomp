// Unit 208: samples a keyframed Hermite curve at a scaled time and writes the value into the owner's
// output array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCurveKey {
    f32 time;
    f32 in_slope;
    f32 out_slope;
    f32 value;
};

struct UnkCurveSource {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual f32 vf_0x10(void* arg, u32 index);
};

struct UnkCurveOwner {
    u8 pad_0x00[8];
    void* field_0x08;
    u8 pad_0x10[8];
    f32* outputs;  // 0x18
};

struct UnkCurveNode {
    u8 pad_0x00[8];
    UnkCurveOwner* owner;
    UnkCurveSource* source;
    f32 scale;
    u8 pad_0x1c[4];
    f32 value;  // 0x20
    u8 pad_0x24[4];
    u32 key_count;  // 0x28
    u8 pad_0x2c[8];
    f32 default_value;  // 0x34
    UnkCurveKey* keys;  // 0x38
};

void fn_710016d2b4(UnkCurveNode* self, u32 index) {
    f32 t = self->source->vf_0x10(self->owner->field_0x08, index);
    if (self->key_count == 0 || !self->keys) {
        self->value = self->default_value;
    } else {
        const UnkCurveKey* keys = self->keys;
        t = t * self->scale;
        if (keys[0].time >= t) {
            self->value = keys[0].value;
        } else {
            u32 b = self->key_count - 1;
            const UnkCurveKey* hi = &keys[b];
            if (hi->time <= t) {
                self->value = keys[b].value;
            } else {
                const UnkCurveKey* lo = keys;
                u32 a = 0;
                while (a != b) {
                    const u32 mid = (b + a) >> 1;
                    const UnkCurveKey* key = &keys[mid];
                    if (key->time > t) {
                        hi = key;
                        b = mid;
                    } else {
                        a = mid + 1;
                        lo = key;
                    }
                }
                const f32 end = hi->time;
                const f32 start = lo->time;
                const f32 dt = t - start;
                const f32 u = dt / (end - start);
                const f32 um1 = u + -1.0f;
                const f32 blend = (lo->value - hi->value) * (u + u + -3.0f);
                const f32 smooth = lo->value + u * (u * blend);
                const f32 slope = um1 * lo->out_slope + u * hi->in_slope;
                self->value = dt * um1 * slope + smooth;
            }
        }
    }
    self->owner->outputs[index] = self->value;
}
