#include "types.h"

struct UnkModelInstanceComponent_mic;
void fn_710093704c(UnkModelInstanceComponent_mic* self);

struct Unk5_7100937598 {
    float field_0x0; // 0x0
    float field_0x4; // 0x4
    float field_0x8; // 0x8
};

struct Unk2_7100937598 {
    u8 pad_0x0[0x58];
    Unk5_7100937598 field_0x58; // 0x58
};

struct Unk3_7100937598 {
    u8 pad_0x0[0x18];
    u64 field_0x18; // 0x18
};

struct Unk4_7100937598 {
    void* field_0x0; // 0x0
    Unk3_7100937598* field_0x8; // 0x8
    u32 field_0x10; // 0x10
    u32 field_0x14; // 0x14
};

struct UnkArgs_7100937598 {
    Unk4_7100937598* field_0x0; // 0x0
};

struct UnkContext_7100937598 {
    u8 pad_0x0[0x8];
    Unk2_7100937598* field_0x8; // 0x8
};

// The value holds its data inline when it is small enough, otherwise through a pointer.
static inline const Unk5_7100937598* GetValueData_7100937598(const Unk4_7100937598* value) {
    if (value->field_0x14 == 1 || value->field_0x8->field_0x18 > 8)
        return static_cast<const Unk5_7100937598*>(value->field_0x0);
    return reinterpret_cast<const Unk5_7100937598*>(value);
}

static inline bool IsNear_7100937598(float a, float b) {
    const float lower = a - 0.001f;
    const float upper = a + 0.001f;
    return lower <= b && upper >= b;
}

Unk4_7100937598 fn_7100937598(void*, UnkContext_7100937598* context, UnkArgs_7100937598* args) {
    Unk2_7100937598* self = context->field_0x8;
    const Unk5_7100937598* value = GetValueData_7100937598(args->field_0x0);
    bool same = IsNear_7100937598(self->field_0x58.field_0x0, value->field_0x0) &&
                IsNear_7100937598(self->field_0x58.field_0x4, value->field_0x4) &&
                IsNear_7100937598(self->field_0x58.field_0x8, value->field_0x8);
    if (!same) {
        self->field_0x58.field_0x0 = value->field_0x0;
        self->field_0x58.field_0x4 = value->field_0x4;
        self->field_0x58.field_0x8 = value->field_0x8;
        fn_710093704c(reinterpret_cast<UnkModelInstanceComponent_mic*>(self));
    }
    Unk4_7100937598 result;
    result.field_0x0 = nullptr;
    result.field_0x8 = nullptr;
    result.field_0x10 = 2;
    result.field_0x14 = 1;
    return result;
}
