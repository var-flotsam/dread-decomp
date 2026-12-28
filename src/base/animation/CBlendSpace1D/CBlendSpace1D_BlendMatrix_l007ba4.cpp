// base::animation::CBlendSpace1D's unit: blends the matrices the blend space's two current inputs
// produce over a time range, by the second input's weight.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpace1D.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkRangeSource_l007ba4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual bool vf_0x78(f32 from, f32 to, base::math::Matrix44* out, bool flagA, bool flagB);
};

struct UnkRangeTrack_l007ba4 {
    u64 field_0x0;
    UnkRangeSource_l007ba4* source;  // 0x8
};

struct UnkRangeInput_l007ba4 {
    f32 weight;
    UnkRangeTrack_l007ba4* track;
};

struct UnkRangeBlend_l007ba4 {
    u8 pad_0x0[0x8];
    UnkRangeInput_l007ba4 inputs[2];  // 0x8
};

bool fn_7100007ba4(UnkRangeBlend_l007ba4* self, base::math::Matrix44* out, f32 from, f32 to, bool flagA,
                   bool flagB) {
    fn_7100006e98(reinterpret_cast<UnkBlend13*>(self), false);
    UnkRangeInput_l007ba4& first = self->inputs[0];
    UnkRangeInput_l007ba4& second = self->inputs[1];
    base::math::Matrix44 a;
    base::math::Matrix44 b;
    bool hasFirst = false;
    if (first.weight > 0.0f && first.track)
        hasFirst = first.track->source->vf_0x78(from, to, &a, flagA, flagB);
    bool hasSecond = false;
    if (second.weight > 0.0f && second.track) {
        hasSecond = second.track->source->vf_0x78(from, to, &b, flagA, flagB);
        if (hasFirst & hasSecond) {
            base::math::Matrix44 result = fn_7100078834(reinterpret_cast<const UnkKeyedEntry*>(&a), &b, second.weight);
            base::math::CopyMatrix(out, result);
            return hasFirst | hasSecond;
        }
    }
    if (hasFirst) {
        base::math::CopyMatrix(out, a);
    } else if (hasSecond) {
        base::math::CopyMatrix(out, b);
    }
    return hasFirst | hasSecond;
}
