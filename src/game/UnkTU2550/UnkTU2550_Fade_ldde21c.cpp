// Unit 2550: fades the two marker pools' colours by their alpha, hiding the markers that faded out.
// Names and layouts are placeholders.
#include "base/math/CVector4D.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkTU274.h"
#include "types.h"

using base::math::CVector4D;

struct UnkMaterial_dde21c {
    u8 pad_0x0[0x70];
    f32 field_0x70;
};

struct UnkModel_dde21c {
    u8 pad_0x0[0x78];
    UnkMaterial_dde21c* field_0x78;
};

struct UnkMarker_dde21c {
    u8 pad_0x0[0x18];
    u8 field_0x18[0xf9];
    bool field_0x111;
    u8 pad_0x112[0x16];
    UnkModel_dde21c* field_0x128;
};
static_assert(__builtin_offsetof(UnkMarker_dde21c, field_0x111) == 0x111, "layout");
static_assert(__builtin_offsetof(UnkMarker_dde21c, field_0x128) == 0x128, "layout");

struct UnkGameObject_0x150 {
    UnkMarker_dde21c* first[20];   // 0x0
    UnkMarker_dde21c* second[20];  // 0xa0
    u32 field_0x140;
    u32 field_0x144;
    bool field_0x148;
    u8 pad_0x149[0x7];
};
static_assert(sizeof(UnkGameObject_0x150) == 0x150, "layout");

const CVector4D* fn_710019a404(UnkMaterial_dde21c* self, u32 index);
void fn_710019a3d8(UnkMaterial_dde21c* self, u32 index, const CVector4D* value);

static inline void Hide(UnkMarker_dde21c* marker) {
    UnkToggle* toggle = reinterpret_cast<UnkToggle*>(marker->field_0x18);
    fn_71001f4c94(toggle, false);
    fn_71001f4338(toggle, false);
}

static inline void Fade(UnkMarker_dde21c* marker, UnkMaterial_dde21c* material, f32 alpha) {
    base::math::UnkVector4D color(*fn_710019a404(material, 0));
    fn_710007b53c(&color, alpha * (alpha * (alpha * alpha)));
    fn_710019a3d8(marker->field_0x128->field_0x78, 0, &color);
}

void fn_7100dde21c(UnkGameObject_0x150* self, f32 dt) {
    if (!self->field_0x148)
        return;
    for (u32 i = 0; i < 20; ++i) {
        UnkMarker_dde21c* marker = self->first[i];
        if (!marker->field_0x111)
            continue;
        UnkMaterial_dde21c* material = marker->field_0x128->field_0x78;
        f32 alpha = material->field_0x70;
        if (alpha < 0.001f)
            Hide(marker);
        else
            Fade(marker, material, alpha);
    }
    for (u32 i = 0; i < 20; ++i) {
        UnkMarker_dde21c* marker = self->second[i];
        if (!marker->field_0x111)
            continue;
        UnkMaterial_dde21c* material = marker->field_0x128->field_0x78;
        f32 alpha = material->field_0x70;
        if (!(alpha < 0.001f))
            Fade(marker, material, alpha);
        else
            Hide(marker);
    }
}
