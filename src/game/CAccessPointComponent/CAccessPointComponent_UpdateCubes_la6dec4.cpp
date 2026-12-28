// CAccessPointComponent unit: eases the access point's glow values towards their targets and uploads them as
// the colour of the "accesspointcubes" effect's material.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CFXComponent.h"
#include "types.h"

using base::math::CVector4D;

struct UnkShaderConst_la6dec4 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

struct UnkMaterial_la6dec4 {
    u8 pad_0x0[0x240];
    CVector4D color;  // 0x240
    u8 pad_0x250[0x2e0 - 0x250];
    UnkShaderConst_la6dec4* colorConst;  // 0x2e0

    void SetColor(const CVector4D& c) {
        fn_710007b518(&color, &c);
        if (colorConst)
            *colorConst->value = c;
    }
};

struct UnkMaterialList_la6dec4 {
    u8 pad_0x0[0x48];
    UnkMaterial_la6dec4** items;  // 0x48
};

struct UnkMaterialSet_la6dec4 {
    u8 pad_0x0[0x78];
    UnkMaterialList_la6dec4* list;  // 0x78
};

struct UnkFxPart_la6dec4 {
    u8 pad_0x0[0xb];
    u8 index;  // 0xb
    u8 pad_0xc[0x160 - 0xc];
    UnkMaterialSet_la6dec4* materials;  // 0x160
};

struct UnkOwner_la6dec4 {
    u8 pad_0x0[0x280];
    UnkObject* fx;  // 0x280
};

struct UnkAccessPoint_la6dec4 {
    u8 pad_0x0[0x30];
    UnkOwner_la6dec4* owner;  // 0x30
    u8 pad_0x38[0xf8 - 0x38];
    u8 active;  // 0xf8
    u8 pad_0xf9[0x960 - 0xf9];
    f32 field_0x960;
    f32 glow;  // 0x964
    f32 trail;  // 0x968
    f32 target;  // 0x96c
};

static inline f32 Saturate(f32 v) {
    if (v <= 0.0f)
        return 0.0f;
    if (v >= 1.0f)
        return 1.0f;
    return v;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100a6dec4(UnkAccessPoint_la6dec4* self) {
    f32 glowTarget = 0.0f;
    f32 glowRate = 1.0f;
    if (self->active) {
        glowTarget = 0.2f;
        glowRate = 0.1f;
    }
    f32 trailRate = self->target > 0.0001f ? 0.7f : 0.1f;
    f32 oldGlow = self->glow;
    f32 trail = self->target * trailRate;
    self->field_0x960 = glowTarget;
    f32 glow = glowTarget * glowRate + (1.0f - glowRate) * oldGlow;
    trail += self->trail * (1.0f - trailRate);
    self->glow = Saturate(glow);
    self->trail = Saturate(trail);

    f32 trailStrength = self->trail * 7.0f;
    CVector4D color = {self->glow, 0.0f, 0.0f, trailStrength};
    UnkObject* fx = self->owner->fx;
    UnkFxPart_la6dec4* part =
        reinterpret_cast<UnkFxPart_la6dec4*>(fn_7101152b90(reinterpret_cast<UnkWorld*>(fx), StringCrc64("accesspointcubes", 16)));
    if (part && fn_710114e680(fx, part->index)) {
        UnkMaterial_la6dec4* material = part->materials->list->items[0];
        if (material)
            material->SetColor(color);
    }
}
