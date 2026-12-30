// Unit 208: samples a keyframed Hermite curve at a scaled time and writes the value into the owner's
// output array.
#include "game/UnkCurve_l152c1c.h"
#include "types.h"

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
    UnkCurve_l152c1c curve;  // 0x28
};
static_assert(__builtin_offsetof(UnkCurveNode, curve) == 0x28, "layout");

void fn_710016d2b4(UnkCurveNode* self, u32 index) {
    f32 t = self->source->vf_0x10(self->owner->field_0x08, index);
    self->curve.Evaluate(t * self->scale, self->value);
    self->owner->outputs[index] = self->value;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
