// GUI::CButton's set-up of its children: creates the "Background" sprite (white square, grey) and the "Label"
// label (digital_medium font) when missing, takes the weak handle of its owner and runs vtable slot 0x230.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CSprite.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "../../../game_s7/UnkGuiS7.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkStruct_71011ebdb4;

struct UnkButtonColor_l1c0158 {
    f32 r, g, b, a;
    UnkButtonColor_l1c0158(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct UnkGuiButton_l1c0158 : UnkGuiDisplayObject {
    u8 pad_0x198[0x270 - 0x198];
    WeakHandle* owner;            // 0x270
    UnkGuiDisplayObject* sprite;  // 0x278
    UnkGuiDisplayObject* label;   // 0x280
    u8 pad_0x288[0x28c - 0x288];
    f32 alpha;  // 0x28c

    void vf_0x230() { (*reinterpret_cast<void (***)(UnkGuiButton_l1c0158*)>(this))[0x230 / 8](this); }
};

static inline void Setup_l1c0158(UnkGuiRoot* root, UnkGuiDisplayObject* object, const CStrId& name) {
    object->vf_0x18();
    auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(object);
    v->name = name;
    if (!v->field_0x187 &&
        (v->field_0x188 || v->field_0x184 ||
         (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object)))))
        fn_71011b5598(root, object);
}

void fn_71011c0158(UnkGuiDisplayObject* button) {
    UnkGuiButton_l1c0158* self = static_cast<UnkGuiButton_l1c0158*>(button);
    if (!self->sprite) {
        UnkGuiRoot* root = g_unk_717271e8f8;
        {
            CStrId id("Background", true);
            auto* sprite = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x1f0, 0xc));
            fn_71011f890c(sprite);
            if (sprite)
                Setup_l1c0158(root, sprite, id);
            self->sprite = sprite;
        }
        fn_71011cdce8(self->sprite, true);
        fn_71011d0088(self->sprite, false);
        fn_71011f8bdc(static_cast<UnkGuiSprite*>(self->sprite), CStrId("global/WhiteSquare", true));
        UnkGuiDisplayObject* background = self->sprite;
        UnkButtonColor_l1c0158 color(0.4f, 0.4f, 0.4f, 1.0f);
        unk_gui::fn_71011cfc24(background, reinterpret_cast<const unk_gui::UnkColor&>(color), true);
        fn_71011f9878(self->sprite);
        self->alpha = 1.0f;
        fn_71011d968c(self, self->sprite);
    }
    if (!self->label) {
        UnkGuiRoot* root = g_unk_717271e8f8;
        {
            CStrId id("Label", true);
            auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
            fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
            if (label)
                Setup_l1c0158(root, label, id);
            self->label = label;
        }
        fn_71011cdce8(self->label, true);
        {
            UnkGuiDisplayObject* label = self->label;
            CStrId font("digital_medium", true);
            CLabel_SetFont(static_cast<UnkGuiLabel*>(label), font);
        }
        fn_71011d0088(self->label, false);
        fn_71011ed018(static_cast<UnkGuiLabel*>(self->label), 0);
        fn_71011d968c(self, self->label);
    }
    if (!self->owner || !self->owner->target) {
        WeakHandle* handle = GetWeakHandle(fn_71011cef5c(self));
        AssignRef(&self->owner, handle);
    }
    self->vf_0x230();
}
