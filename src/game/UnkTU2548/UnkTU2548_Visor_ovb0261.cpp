// Unit 2548 (tools/tu_map.py, no reliable name): sets up the visor texture's scene node once (the
// texture "system/dev/visor_samus.bctex", on layer 2, hidden, additive-less, white) and stores the
// HUD's size and position values.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/math/CVector.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkBlendLayer_710019c284.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU223.h"
#include "game/UnkTU287.h"
#include "game/UnkTU441.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkQuadNode_ovb0259;
struct UnkStruct_710020a5a0;
struct UnkMinimapVec3;

struct UnkVisorRender_b0261 {
    u8 pad_0x0[0x78];
    UnkBlendLayer_710019c284* field_0x78;
    u8 pad_0x80[8];
    u32 field_0x88;
};

struct UnkVisorWidget_b0261 {
    u8 pad_0x0[0x18];
    u8 field_0x18[0x160];
    UnkVisorRender_b0261* render;  // 0x178
};

struct UnkVisorZero_b0261 {
    u64 a;
    u32 b;
    UnkVisorZero_b0261() : a(0), b(0) {}
};

struct UnkVisorHud_b0261 {
    UnkVisorWidget_b0261* widget;  // 0x0
    u8 pad_0x8[0x14];
    f32 field_0x1c;
    f32 field_0x20;
    f32 field_0x24;
    f32 field_0x28;
    u16 field_0x2c;
};

void fn_7100ddbd18(UnkVisorHud_b0261* self) {
    if (!self->widget) {
        CFilePathStrId path(base::global::StrIdInline(), "system/dev/visor_samus.bctex", true);
        UnkRenderManager* manager;
        {
            UnkQuadNode_ovb0259* created = nullptr;
            manager = g_unk_7101d47300;
            fn_710035d9e0(manager->field_0x218, &path, &created, &base::global::CStrId::Empty());
            fn_7100219ae0(manager, reinterpret_cast<UnkSceneNode*>(created), 2);
            self->widget = reinterpret_cast<UnkVisorWidget_b0261*>(created);
        }
        fn_710020ac34(reinterpret_cast<UnkToggle*>(self->widget->field_0x18), false);
        UnkBlendLayer_710019c284* layer = self->widget->render->field_0x78;
        layer->additive = false;
        fn_710019c284(layer);
        self->widget->render->field_0x88 = 0;
        fn_710019c564(self->widget->render->field_0x78, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_710020ad90(self->widget->field_0x18, -21);
        {
            void* node = self->widget->field_0x18;
            UnkVisorZero_b0261 zero;
            fn_710020a4c4(node, *reinterpret_cast<const UnkMinimapVec3*>(&zero));
        }
        {
            UnkVisorWidget_b0261* widget = self->widget;
            base::math::CVector2D scale;
            scale.x = 1.0f;
            scale.y = 0.5625f;
            fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(widget->field_0x18), &scale);
        }
    }
    self->field_0x1c = 600.0f;
    self->field_0x20 = 5.0f;
    self->field_0x24 = 0.5f;
    self->field_0x28 = 0.0f;
    self->field_0x2c = 0;
}
