// GUI::CButton: creates the next "Button<n>" of a list in one of three styles (plain, lined, subclass),
// adds it to the list and sets its label's text.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CSprite.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU57.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "../../../game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkMissionLogList {
    u8 pad_0x0[0x1c8];
    s32 count;  // 0x1c8
};

struct UnkMissionLogEntry_b59574;
struct UnkDisplayObject_l1d93e4;

char* fn_7100b0023c(char* p0);
void fn_71011f88e8(UnkGuiDisplayObject* self, u32 value);

struct UnkButtonColor_l1c08e4 {
    f32 r, g, b, a;
    UnkButtonColor_l1c08e4(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct UnkGuiButton_l1c08e4 : UnkGuiDisplayObject {
    u8 pad_0x198[0x230 - 0x198];
    CStrId sTopNeighbour;     // 0x230
    CStrId sBottomNeighbour;  // 0x238
    CStrId sLeftNeighbour;    // 0x240
    CStrId sRightNeighbour;   // 0x248
    bool field_0x250;
    bool field_0x251;
    u8 pad_0x252[0x6];
    void* field_0x258;
    void* object;
    void (*fn)();
    u64 field_0x270;
    UnkGuiDisplayObject* sprite;  // 0x278
    UnkGuiDisplayObject* label;   // 0x280
    bool field_0x288;
    u8 pad_0x289[0x3];
    f32 field_0x28c;
    void* field_0x290;
    void* field_0x298;
    bool field_0x2a0;
};
static_assert(__builtin_offsetof(UnkGuiButton_l1c08e4, field_0x28c) == 0x28c, "UnkGuiButton layout");

static inline void Construct_l1c08e4(UnkGuiButton_l1c08e4* self) {
    fn_71011d8d24(self);
    *reinterpret_cast<char**>(self) = g_unk_7101cb5908 + 0x10;
    new (&self->sTopNeighbour) CStrId("", true);
    new (&self->sBottomNeighbour) CStrId("", true);
    new (&self->sLeftNeighbour) CStrId("", true);
    new (&self->sRightNeighbour) CStrId("", true);
    self->field_0x250 = false;
    self->field_0x251 = false;
    self->field_0x258 = nullptr;
    self->object = self;
    self->fn = fn_71011c14e0;
    self->field_0x270 = 0;
    self->sprite = nullptr;
    self->label = nullptr;
    self->field_0x288 = true;
    self->field_0x28c = 0.0f;
    self->field_0x290 = nullptr;
    self->field_0x298 = nullptr;
    self->field_0x2a0 = false;
}

static inline void Setup_l1c08e4(UnkGuiRoot* root, UnkGuiDisplayObject* object, const CStrId& name) {
    object->vf_0x18();
    auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(object);
    v->name = name;
    if (!v->field_0x187 &&
        (v->field_0x188 || v->field_0x184 ||
         (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object)))))
        fn_71011b5598(root, object);
}

static inline void SetColor_l1c08e4(UnkGuiDisplayObject* object, const UnkButtonColor_l1c08e4& color) {
    unk_gui::fn_71011cfc24(object, reinterpret_cast<const unk_gui::UnkColor&>(color), true);
}

static inline void SetSize_l1c08e4(UnkGuiDisplayObject* object, const base::math::CVector2D& size) {
    fn_71011cf8d0(object, &size);
}

UnkMissionLogEntry_b59574* fn_71011c08e4(UnkMissionLogList* list, CStrId* text, s32 mode, bool flag) {
    CRntString name("Button");
    if (list)
        fn_710007f688(reinterpret_cast<UnkMissionLogName_ovb0079*>(&name), list->count);
    UnkGuiButton_l1c08e4* button = nullptr;
    switch (mode) {
    case 0: {
        UnkGuiRoot* root = g_unk_717271e8f8;
        {
            CStrId id(name.data ? name.data : "", true);
            button = static_cast<UnkGuiButton_l1c08e4*>(AllocateObject(0x2a8, 0xc));
            Construct_l1c08e4(button);
            if (button)
                Setup_l1c08e4(root, button, id);
        }
        fn_71011c0158(button);
        break;
    }
    case 2: {
        UnkGuiRoot* root = g_unk_717271e8f8;
        {
            CStrId id(name.data ? name.data : "", true);
            button = static_cast<UnkGuiButton_l1c08e4*>(AllocateObject(0x2a8, 0xc));
            Construct_l1c08e4(button);
            if (button)
                Setup_l1c08e4(root, button, id);
        }
        fn_71011c0158(button);
        button->field_0x251 = true;
        base::math::CVector2D size = {0.7f, 0.075f};
        SetSize_l1c08e4(button, size);
        SetColor_l1c08e4(button->sprite, UnkButtonColor_l1c08e4(0.1686275f, 0.3058824f, 0.3686275f, 0.9019608f));
        SetSize_l1c08e4(button->sprite, size);
        SetColor_l1c08e4(button->label, UnkButtonColor_l1c08e4(1.0f, 1.0f, 1.0f, 1.0f));
        SetSize_l1c08e4(button->label, size);
        fn_71011ed018(static_cast<UnkGuiLabel*>(button->label), 0);
        fn_71011ed084(button->label, 1);
        {
            UnkGuiRoot* line_root = g_unk_717271e8f8;
            UnkGuiDisplayObject* line;
            {
                CStrId id("LineT", true);
                line = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x1f0, 0xc));
                fn_71011f890c(line);
                if (line)
                    Setup_l1c08e4(line_root, line, id);
            }
            {
                base::math::CVector2D position = {0.0f, 0.0f};
                fn_71011cde64(line, &position, 0, 0);
            }
            {
                base::math::CVector2D line_size = {size.x, 0.003f};
                SetSize_l1c08e4(line, line_size);
            }
            fn_71011f8bdc(static_cast<UnkGuiSprite*>(line), CStrId("WhiteSquare", true));
            fn_71011f88e8(line, 0);
            SetColor_l1c08e4(line, UnkButtonColor_l1c08e4(0.9198113f, 0.990566f, 1.0f, 1.0f));
            fn_71011d0088(line, false);
            fn_71011d968c(button, line);
        }
        {
            UnkGuiRoot* line_root = g_unk_717271e8f8;
            UnkGuiDisplayObject* line;
            {
                CStrId id("LineB", true);
                line = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x1f0, 0xc));
                fn_71011f890c(line);
                if (line)
                    Setup_l1c08e4(line_root, line, id);
            }
            {
                base::math::CVector2D position = {0.0f, 0.075f};
                fn_71011cde64(line, &position, 0, 0);
            }
            {
                base::math::CVector2D line_size = {size.x, 0.003f};
                SetSize_l1c08e4(line, line_size);
            }
            fn_71011f8bdc(static_cast<UnkGuiSprite*>(line), CStrId("WhiteSquare", true));
            fn_71011f88e8(line, 0);
            SetColor_l1c08e4(line, UnkButtonColor_l1c08e4(0.9198113f, 0.990566f, 1.0f, 1.0f));
            fn_71011d0088(line, false);
            fn_71011d968c(button, line);
        }
        break;
    }
    case 1: {
        UnkGuiRoot* root = g_unk_717271e8f8;
        {
            CStrId id(name.data ? name.data : "", true);
            button = static_cast<UnkGuiButton_l1c08e4*>(AllocateObject(0x2b0, 0xc));
            fn_7100b0023c(reinterpret_cast<char*>(button));
            if (button)
                Setup_l1c08e4(root, button, id);
        }
        fn_71011c0158(button);
        break;
    }
    }
    if (list) {
        if (flag)
            fn_71011d93e4(reinterpret_cast<UnkDisplayObject_l1d93e4*>(list),
                          reinterpret_cast<UnkDisplayObject_l1d93e4*>(button));
        else
            fn_71011d968c(reinterpret_cast<UnkGuiDisplayObject*>(list), button);
    }
    fn_71011cdce8(button, true);
    fn_71011ecfbc(static_cast<UnkGuiLabel*>(button->label), *text);
    return reinterpret_cast<UnkMissionLogEntry_b59574*>(button);
}
