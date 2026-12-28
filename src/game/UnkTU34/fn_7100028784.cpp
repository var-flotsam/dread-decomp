// UnkTU34 (unit 34 of tools/tu_map.py, keyed float curves): samples a curve with a mode per segment (step,
// linear or Hermite), with f32 times and keys of a value, an incoming and an outgoing tangent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedCurve.h"
#include "types.h"

// Keys of a value and two tangents.
struct UnkTwoTangentKeys {
    struct Key {
        f32 value;
        f32 in_tangent;
        f32 out_tangent;
    };
    Key keys[1];

    f32 Value(const Key& key) const { return key.value; }
    f32 InTangent(const Key& key) const { return key.in_tangent; }
    f32 OutTangent(const Key& key) const { return key.out_tangent; }
    f32 Value(s32 i) const { return keys[i].value; }
    f32 InTangent(s32 i) const { return keys[i].in_tangent; }
    f32 OutTangent(s32 i) const { return keys[i].out_tangent; }
};

// A segment curve with a 32-bit count: the modes, then, each aligned to 4 bytes, the key times and the keys.
struct UnkSegmentCurveF32 {
    u32 field_0x0;
    u32 count;
    u8 modes[4];

    const f32* Times() const {
        return reinterpret_cast<const f32*>(UnkAlignUp<4>(reinterpret_cast<u64>(modes + count)));
    }
    const UnkTwoTangentKeys* Keys() const {
        const u32 size = count * sizeof(f32) + 3;
        return reinterpret_cast<const UnkTwoTangentKeys*>((size + reinterpret_cast<u64>(Times())) & ~u64(3));
    }
};

f32 fn_7100028784(void* self, const f32* input, UnkSegmentCurveF32* curve) {
    return UnkSampleSegmentCurve(curve, *input);
}
