// base::animation::CBlendSpace1D's unit: blends the matrices the blend space's two current inputs
// produce, by the second input's weight.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpace1D.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkMatrixCtx_l007924;

struct UnkMatrixSource_l007924 {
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
    virtual bool vf_0x70(f32 t, UnkMatrixCtx_l007924* ctx, base::math::Matrix44* out);
};

struct UnkMatrixTrack_l007924 {
    u64 field_0x0;
    UnkMatrixSource_l007924* source;  // 0x8
};

struct UnkMatrixInput_l007924 {
    f32 weight;
    UnkMatrixTrack_l007924* track;
};

struct UnkMatrixBlend_l007924 {
    u8 pad_0x0[0x8];
    UnkMatrixInput_l007924 inputs[2];  // 0x8
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100007924(UnkMatrixBlend_l007924* self, f32 t, UnkMatrixCtx_l007924* ctx, base::math::Matrix44* out) {
    fn_7100006e98(reinterpret_cast<UnkBlend13*>(self), false);
    UnkMatrixInput_l007924& first = self->inputs[0];
    UnkMatrixInput_l007924& second = self->inputs[1];
    base::math::Matrix44 a;
    base::math::Matrix44 b;
    bool hasFirst = false;
    if (first.weight > 0.0f && first.track)
        hasFirst = first.track->source->vf_0x70(t, ctx, &a);
    bool hasSecond = false;
    if (second.weight > 0.0f && second.track) {
        hasSecond = second.track->source->vf_0x70(t, ctx, &b);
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
