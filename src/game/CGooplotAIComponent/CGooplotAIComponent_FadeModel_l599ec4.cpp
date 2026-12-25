// CGooplotAIComponent (unit 851): sets the first colour component of each of the owner's model
// materials from the remaining count, then reapplies the "gooplottail" effect part's first
// material colour.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CCharClassGooplotAIComponent.h"
#include "game/CFXComponent.h"
#include "types.h"

using base::math::CVector4D;
using base::math::UnkVector4D;

struct UnkGooplotAI_A3_b66;

struct UnkGooplotTunable_l599ec4 {
    u8 pad_0x0[0x2c];
    s32 field_0x2c;
};

struct UnkGooplotShaderConst_l599ec4 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

struct UnkGooplotMaterial_l599ec4 {
    u8 pad_0x0[0x15c];
    CVector4D color;  // 0x15c
    u8 pad_0x16c[0x1f8 - 0x16c];
    UnkGooplotShaderConst_l599ec4* colorConst;  // 0x1f8

    void SetColor(const CVector4D& c) {
        fn_710007b518(&color, &c);
        if (colorConst)
            *colorConst->value = c;
    }
};

struct UnkGooplotMaterialList_l599ec4 {
    u8 pad_0x0[0x2c];
    u32 count;  // 0x2c
    u8 pad_0x30[0x18];
    UnkGooplotMaterial_l599ec4** items;  // 0x48
};

struct UnkGooplotMaterialSet_l599ec4 {
    u8 pad_0x0[0x78];
    UnkGooplotMaterialList_l599ec4* list;  // 0x78
};

struct UnkGooplotModel_l599ec4 {
    u8 pad_0x0[0x138];
    UnkGooplotMaterialSet_l599ec4* materials;  // 0x138

    UnkGooplotMaterial_l599ec4* Material(u32 index) { return materials->list->items[index]; }
};

struct UnkGooplotFxPart_l599ec4 {
    u8 pad_0x0[0xb];
    u8 index;  // 0xb
    u8 pad_0xc[0x160 - 0xc];
    UnkGooplotMaterialSet_l599ec4* materials;  // 0x160

    UnkGooplotMaterial_l599ec4* Material(u32 i) { return materials->list->items[i]; }
};

struct UnkGooplotShape_l599ec4 {
    u8 pad_0x0[0x50];
    UnkGooplotModel_l599ec4* model;  // 0x50
};

struct UnkGooplotOwner_l599ec4 {
    u8 pad_0x0[0x228];
    UnkGooplotShape_l599ec4* shape;  // 0x228
    u8 pad_0x230[0x50];
    UnkObject* fx;  // 0x280
};

struct UnkGooplotAI_l599ec4 {
    u8 pad_0x0[0x30];
    UnkGooplotOwner_l599ec4* owner;  // 0x30
    u8 pad_0x38[0x147f8 - 0x38];
    s32 field_0x147f8;
};
static_assert(__builtin_offsetof(UnkGooplotAI_l599ec4, field_0x147f8) == 0x147f8, "field_0x147f8");

static inline UnkGooplotFxPart_l599ec4* ShownPart(UnkObject* fx, u64 hash) {
    auto* part = reinterpret_cast<UnkGooplotFxPart_l599ec4*>(fn_7101152b90(reinterpret_cast<UnkWorld*>(fx), hash));
    return part && fn_710114e680(fx, part->index) ? part : nullptr;
}

void fn_7100599ec4(UnkGooplotAI_A3_b66* ai) {
    UnkGooplotAI_l599ec4* self = reinterpret_cast<UnkGooplotAI_l599ec4*>(ai);
    UnkGooplotModel_l599ec4* model = self->owner->shape->model;
    u32 count = model->materials->list->count;
    if (count != 0) {
        const UnkGooplotTunable_l599ec4& tunable =
            reinterpret_cast<UnkGooplotTunable_l599ec4&>(g_tunable_char_class_gooplot_ai_component);
        f32 alpha = 1.0f - static_cast<f32>(self->field_0x147f8 - 1) / static_cast<f32>(tunable.field_0x2c);
        for (u32 i = 0; i < count; ++i) {
            UnkVector4D color(model->Material(i)->color);
            color.x = alpha;
            model->Material(i)->SetColor(color);
        }
    }

    if (UnkObject* fx = self->owner->fx) {
        UnkGooplotFxPart_l599ec4* part = ShownPart(fx, StringCrc64("gooplottail", 11));
        UnkVector4D color(part->Material(0)->color);
        part->Material(0)->SetColor(color);
    }
}
