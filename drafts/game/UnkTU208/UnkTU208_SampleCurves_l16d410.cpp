// Unit 208: samples a keyframed curve at a scaled time for each listed index and writes the values into the
// owner's output array. Names and layouts are placeholders.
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
    UnkCurveOwner* owner;    // 0x08
    UnkCurveSource* source;  // 0x10
    f32 scale;               // 0x18
    u8 pad_0x1c[4];
    f32 value;  // 0x20
    u8 pad_0x24[4];
    u32 key_count;  // 0x28
    u8 pad_0x2c[8];
    f32 default_value;  // 0x34
    UnkCurveKey* keys;  // 0x38
};

void fn_710016d410(UnkCurveNode* self, const u32* indices, u32 count) {
    for (u64 i = 0; count != 0; --count, ++i) {
        const u32 index = indices[i];
        f32 t = self->source->vf_0x10(self->owner->field_0x08, index);
        if (self->key_count == 0 || !self->keys) {
            self->value = self->default_value;
        } else {
            UnkCurveKey* keys = self->keys;
            t *= self->scale;
            const u32 last = self->key_count - 1;
            if (keys[0].time >= t) {
                self->value = keys[0].value;
            } else if (keys[last].time <= t) {
                self->value = keys[last].value;
            } else {
                const UnkCurveKey* lo = keys;
                const UnkCurveKey* hi = &keys[last];
                u32 low = 0;
                u32 high = last;
                while (low != high) {
                    const u32 mid = (high + low) >> 1;
                    const UnkCurveKey* key = &keys[mid];
                    if (!(key->time > t)) {
                        low = mid + 1;
                        lo = key;
                    } else {
                        hi = key;
                        high = mid;
                    }
                }
                const f32 dt = t - lo->time;
                const f32 u = dt / (hi->time - lo->time);
                const f32 um1 = u + -1.0f;
                const f32 smooth = lo->value + u * (u * ((lo->value - hi->value) * (u + u + -3.0f)));
                self->value = smooth + dt * um1 * (um1 * lo->out_slope + u * hi->in_slope);
            }
        }
        self->owner->outputs[index] = self->value;
    }
}
