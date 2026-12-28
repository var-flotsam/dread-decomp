// Unit 208: samples a keyframed curve at a scaled time for each listed index and writes the values into the
// owner's output array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCurveKey {
    f32 time;
    f32 in_slope;
    f32 out_slope;
    f32 value;
};

// A curve's keys, in the order of their times (as many as the curve's key_count).
struct UnkCurveKeys {
    UnkCurveKey items[1];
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
    UnkCurveKeys* keys;  // 0x38
};

void fn_710016d410(UnkCurveNode* self, const u32* indices, u32 count) {
    for (u64 i = 0; count != 0; --count, ++i) {
        const u32 index = indices[i];
        f32 t = self->source->vf_0x10(self->owner->field_0x08, index);
        if (self->key_count == 0 || !self->keys) {
            self->value = self->default_value;
        } else {
            const UnkCurveKeys* keys = self->keys;
            t = t * self->scale;
            if (keys->items[0].time >= t) {
                self->value = keys->items[0].value;
            } else {
                const u32 last = self->key_count - 1;
                const UnkCurveKey* to = &keys->items[last];
                if (to->time <= t) {
                    self->value = keys->items[last].value;
                } else {
                    const UnkCurveKey* from = &keys->items[0];
                    u32 low = 0;
                    u32 high = last;
                    while (low != high) {
                        const u32 middle = (high + low) / 2;
                        if (!(keys->items[middle].time > t)) {
                            from = &keys->items[middle];
                            low = middle + 1;
                        } else {
                            to = &keys->items[middle];
                            high = middle;
                        }
                    }
                    const f32 end = to->time;
                    const f32 start = from->time;
                    const f32 elapsed = t - start;
                    const f32 u = elapsed / (end - start);
                    const f32 v = u - 1.0f;
                    const f32 blend = (from->value - to->value) * (u + u - 3.0f);
                    const f32 smooth = from->value + u * (u * blend);
                    const f32 rise = elapsed * v;
                    self->value = rise * (v * from->out_slope + u * to->in_slope) + smooth;
                }
            }
        }
        self->owner->outputs[index] = self->value;
    }
}
