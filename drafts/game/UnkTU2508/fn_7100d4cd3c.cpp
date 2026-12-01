#include "types.h"
#include "game/CAbilityShinespark.h"

struct Unk2_7100d4cd3c {
    float field_0x0;  // 0x0
    float field_0x4;  // 0x4
    float field_0x8;  // 0x8
};

struct UnkIn_7100d4cd3c {
    float field_0x0;                 // 0x0
    u8 pad_0x4[0x24];
    Unk2_7100d4cd3c field_0x28;   // 0x28
    Unk2_7100d4cd3c field_0x34;   // 0x34
    Unk2_7100d4cd3c field_0x40;   // 0x40
    Unk2_7100d4cd3c field_0x4c;   // 0x4c
    u8 pad_0x58[4];
    float field_0x5c;                // 0x5c
};

struct UnkOut_7100d4cd3c {
    Unk2_7100d4cd3c field_0x0;    // 0x0
    Unk2_7100d4cd3c field_0xc;    // 0xc
    Unk2_7100d4cd3c field_0x18;   // 0x18
    float field_0x24;                // 0x24
    Unk2_7100d4cd3c field_0x28;   // 0x28
    float field_0x34;                // 0x34
    Unk2_7100d4cd3c field_0x38;   // 0x38
    Unk2_7100d4cd3c field_0x44;   // 0x44
    Unk2_7100d4cd3c field_0x50;   // 0x50
    float field_0x5c;                // 0x5c
    float field_0x60;                // 0x60
};

static inline Unk2_7100d4cd3c Scale(const Unk2_7100d4cd3c& v, float s) {
    Unk2_7100d4cd3c r;
    r.field_0x0 = s * v.field_0x0;
    r.field_0x4 = s * v.field_0x4;
    r.field_0x8 = s * v.field_0x8;
    return r;
}

static inline Unk2_7100d4cd3c Add(const Unk2_7100d4cd3c& a, const Unk2_7100d4cd3c& b) {
    Unk2_7100d4cd3c r;
    r.field_0x0 = a.field_0x0 + b.field_0x0;
    r.field_0x4 = a.field_0x4 + b.field_0x4;
    r.field_0x8 = a.field_0x8 + b.field_0x8;
    return r;
}

static inline float Length(const Unk2_7100d4cd3c& v) {
    return __builtin_sqrtf(v.field_0x0 * v.field_0x0 + v.field_0x4 * v.field_0x4 + v.field_0x8 * v.field_0x8);
}

static inline Unk2_7100d4cd3c Normalized(const Unk2_7100d4cd3c& v, float len) {
    if (len > 1.1920929e-7f) {
        return Scale(v, 1.0f / len);
    }
    Unk2_7100d4cd3c zero;
    zero.field_0x0 = 0.0f;
    zero.field_0x4 = 0.0f;
    zero.field_0x8 = 0.0f;
    return zero;
}

void fn_7100d4cd3c(UnkOut_7100d4cd3c* out, const void*, const UnkIn_7100d4cd3c& in) {
    out->field_0x0 = Add(Scale(in.field_0x28, in.field_0x0), Scale(Scale(in.field_0x34, 0.5f), in.field_0x0 * in.field_0x0));
    out->field_0xc = Scale(in.field_0x40, 1.0f / in.field_0x0);
    out->field_0x18 = Scale(in.field_0x4c, 1.0f / in.field_0x0);
    out->field_0x24 = Length(out->field_0x18);
    out->field_0x28 = Add(out->field_0x0, in.field_0x4c);
    out->field_0x34 = Length(out->field_0x28);
    out->field_0x38 = Normalized(out->field_0x28, out->field_0x34);
    out->field_0x44 = Scale(out->field_0x38, in.field_0x5c);
    out->field_0x50 = Add(out->field_0x44, out->field_0x28);
    out->field_0x5c = out->field_0x34 + in.field_0x5c;
    out->field_0x60 = in.field_0x5c / out->field_0x5c;
}
