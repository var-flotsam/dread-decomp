// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/color/CColor4F.h"
#include "game/UnkSphere.h"
#include "game/UnkTU223.h"
#include "game/UnkTU254.h"
#include "game/UnkXformNode.h"

struct Unk1_710020974c {
    u8 pad_0x0[0x104];
    f32 field_0x104;  // 0x104
    u8 pad_0x108[0x7b];
    bool field_0x183;  // 0x183
};

struct Unk2_710020974c {
    u8 pad_0x0[0x78];
    Unk1_710020974c* field_0x78;  // 0x78
};

struct Unk0_710020974c {
    u8 pad_0x0[0x18];
    Transform field_0x18;  // 0x18
    u8 pad_0x74[0xc];
    UnkSphere field_0x80;  // 0x80
    u8 pad_0xd0[0x29];
    bool field_0xf9;  // 0xf9
    bool field_0xfa;  // 0xfa
    bool field_0xfb;  // 0xfb
    u8 pad_0xfc;
    bool field_0xfd;  // 0xfd
    u8 pad_0xfe[0xa];
    Unk2_710020974c* field_0x108;  // 0x108
    f32 field_0x110;  // 0x110
    f32 field_0x114;  // 0x114
    base::color::CColor4F field_0x118;  // 0x118
    base::color::CColor4F field_0x128;  // 0x128
    bool field_0x138;  // 0x138
};

// Advances the fade by dt: refreshes the sphere position when flagged, then either blends the two
// colours by elapsed/duration and applies the result, or sets the model's flag from its value at 0x104.
bool fn_710020974c(Unk0_710020974c* self, f32 dt) {
    self->field_0xfd = self->field_0x114 > 0.0f;
    if (self->field_0xf9) {
        if (self->field_0xfa) {
            self->field_0xfa = false;
            base::math::Vector3 pos = self->field_0x18.GetTranslation();
            fn_7100216978(&self->field_0x80, &pos);
        }
        if (self->field_0xfb || self->field_0x114 > 0.0f) {
            self->field_0x108->field_0x78->field_0x183 = true;
            if (self->field_0x114 > 0.0f && !self->field_0x138) {
                self->field_0x110 += dt;
                f32 duration = self->field_0x114 < 0.0f ? 0.0f : self->field_0x114;
                f32 t = duration > 0.0f ? self->field_0x110 / duration : 1.0f;
                if (self->field_0x110 > self->field_0x114) {
                    self->field_0x110 = 0.0f;
                    self->field_0x114 = 0.0f;
                }
                t = t <= 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
                base::color::CColor4F color = LerpColor4FClampedNonNegative(t, self->field_0x118, self->field_0x128);
                fn_710019c564(self->field_0x108->field_0x78, color.r, color.g, color.b, color.a);
            }
            fn_71001c34f4(self->field_0x108, 0.0f);
            self->field_0xfb = false;
        } else {
            Unk1_710020974c* model = self->field_0x108->field_0x78;
            model->field_0x183 = model->field_0x104 > 0.001f;
        }
    }
    return self->field_0xf9;
}
