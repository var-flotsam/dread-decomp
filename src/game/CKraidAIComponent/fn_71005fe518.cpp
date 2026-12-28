// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/CVector.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkSlots.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU218.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector4D.h"
#include "game/UnkHelper.h"

struct Unk4_71005fe518 {
    u8 pad_0x0[0x530];
    f32 field_0x530;  // 0x530
};

struct Unk3_71005fe518 {
    u8 pad_0x0[0x138];
    UnkSlots* field_0x138;  // 0x138
};

struct Unk2_71005fe518 {
    u8 pad_0x0[0x50];
    Unk3_71005fe518* field_0x50;  // 0x50
};

struct UnkKraidOwner_71005fe518 {
    u8 pad_0x0[0x228];
    Unk2_71005fe518* field_0x228;  // 0x228
};

struct UnkKraidAI_71005fe518 {
    u8 pad_0x0[0x30];
    UnkKraidOwner_71005fe518* field_0x30;  // 0x30
    u8 pad_0x38[0x149b0 - 0x38];
    f32 field_0x149b0;  // 0x149b0
    u8 pad_0x149b4[0xc];
    bool field_0x149c0;  // 0x149c0
    u8 pad_0x149c1[0xf];
    u32 field_0x149d0;  // 0x149d0
    u8 pad_0x149d4[0x14a30 - 0x149d4];
    Unk4_71005fe518* field_0x14a30;  // 0x14a30
};

static inline f32 EaseInOut_71005fe518(f32 t) {
    f32 in = t * t;
    if (t >= 1.0f)
        return in;
    f32 inv = 1.0f - t;
    f32 out = 1.0f - inv * inv;
    if (t < 0.0f)
        return out;
    f32 b = inv * out;
    f32 a = t * in;
    return a + b;
}

// Stores the value at +0x149b0 and sets the model's slot to the eased grey level for it.
static inline void SetValue_71005fe518(UnkKraidAI_71005fe518* self, f32 value) {
    self->field_0x149b0 = value;
    Unk3_71005fe518* model = self->field_0x30->field_0x228->field_0x50;
    u64 key = 0x6b084cde3ed5995e;
    u32 id = 0xffffffff;
    if (model && fn_7100199d88(model->field_0x138->info, &key, &id)) {
        f32 r = EaseInOut_71005fe518(1.0f - value / self->field_0x14a30->field_0x530);
        if (r <= 0.0f)
            r = 0.0f;
        base::math::CVector4D color;
        color.x = r;
        color.y = r;
        color.z = r;
        color.w = 1.0f;
        fn_71001c2764(model->field_0x138, id, 0, &color, 1, true);
    }
}

void fn_71005fe518(UnkKraidAI_71005fe518* self) {
    if (self->field_0x149c0) {
        self->field_0x149c0 = false;
        self->field_0x149d0 = 0;
        SetValue_71005fe518(self, self->field_0x14a30->field_0x530);
    }
}
