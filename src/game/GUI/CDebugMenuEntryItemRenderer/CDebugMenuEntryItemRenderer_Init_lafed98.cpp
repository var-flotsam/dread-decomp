// GUI::CDebugMenuEntryItemRenderer's unit (tools/tu_map.py): the renderer's set-up. After its base part it creates
// the two buttons of a row, the entry's ("IDButton", +0x230) and its value's ("ValueButton", +0x238), neither of
// which takes the focus, and gives each the "Background" sprite and the "Label" label it lacks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CButton.h"
#include "game/GUI/CLabel.h"
#include "game/GUI/CSprite.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "../../../game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkMenuStates;
struct UnkDebugMenuItem_ovb0112;

void fn_71011d931c(UnkMenuStates* self);
void fn_7100affe40(UnkGuiRoot* root, UnkDebugMenuItem_ovb0112* item, const CStrId* id, PropertyBag* properties);
s32 fn_71011f8750(const base::global::CStrId& id);
char* fn_71011ef384(char* p0, u32 p1);

struct UnkButtonColor_lafed98 {
    f32 r, g, b, a;
    UnkButtonColor_lafed98(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct UnkDebugMenuEntryItemRenderer_lafed98 : UnkGuiDisplayObject {
    u8 pad_0x198[0x230 - 0x198];
    UnkGuiDisplayObject* text;     // 0x230
    UnkGuiDisplayObject* submenu;  // 0x238
};
static_assert(__builtin_offsetof(UnkDebugMenuEntryItemRenderer_lafed98, text) == 0x230, "layout");

// The ids of the game's table that this set-up uses and the table's header does not name.
static inline const CStrId& FocusableId() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0x1010[0x1038 - 0x1010]);
}
static inline const CStrId& IdButtonId() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0x1388[0x13b8 - 0x1388]);
}
static inline const CStrId& RightXId() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0x1df8[0x1e00 - 0x1df8]);
}
static inline const CStrId& ValueButtonId() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0x2460[0x24a0 - 0x2460]);
}

// Creates a button named `id` with `properties` and hands it to the GUI root.
static inline UnkGuiDisplayObject* CreateButton(UnkGuiRoot* root, const CStrId& id, PropertyBag* properties) {
    auto* button = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x2a8, 0xc));
    fn_71011bf0ec(reinterpret_cast<UnkGuiButton*>(button));
    if (button)
        button->vf_0x18();
    fn_7100affe40(root, reinterpret_cast<UnkDebugMenuItem_ovb0112*>(button), &id, properties);
    return button;
}

// Names a new object and hands it to the GUI root.
static inline void Setup(UnkGuiRoot* root, UnkGuiDisplayObject* object, const CStrId& name) {
    object->vf_0x18();
    auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(object);
    v->name = name;
    if (!v->field_0x187 &&
        (v->field_0x188 || v->field_0x184 ||
         (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object)))))
        fn_71011b5598(root, object);
}

// The button's "Background" sprite, or a new one.
static inline UnkGuiDisplayObject* BackgroundOf(UnkGuiDisplayObject* button) {
    UnkGuiDisplayObject* child =
        fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(button), GameManagerIdTable().field_0x8a8);
    if (child && fn_710009d50c(child->GetClass(), fn_71011f6890()))
        return child;
    UnkGuiRoot* root = g_unk_717271e8f8;
    const CStrId& id = GameManagerIdTable().field_0x8a8;
    auto* sprite = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x1f0, 0xc));
    fn_71011f890c(sprite);
    if (sprite)
        Setup(root, sprite, id);
    return sprite;
}

// The button's "Label" label, or a new one.
static inline UnkGuiDisplayObject* LabelOf(UnkGuiDisplayObject* button) {
    UnkGuiDisplayObject* child =
        fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(button), GameManagerIdTable().field_0x1588);
    if (child && fn_710009d50c(child->GetClass(), fn_71011e8dfc()))
        return child;
    UnkGuiRoot* root = g_unk_717271e8f8;
    const CStrId& id = GameManagerIdTable().field_0x1588;
    auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
    fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
    if (label)
        Setup(root, label, id);
    return label;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100afed98(UnkDebugMenuEntryItemRenderer_lafed98* self) {
    fn_71011d931c(reinterpret_cast<UnkMenuStates*>(self));

    PropertyBag text_properties;
    fn_710050f4ac(&text_properties, FocusableId(), false);
    UnkGuiRoot* text_root = g_unk_717271e8f8;
    self->text = CreateButton(text_root, IdButtonId(), &text_properties);
    if (self->text) {
        {
            CVector2D position = {0.0f, 0.0f};
            fn_71011cde64(self->text, &position, 2, 1);
        }
        UnkGuiDisplayObject* background = BackgroundOf(self->text);
        fn_71011f8bdc(static_cast<UnkGuiSprite*>(background), CStrId("global/WhiteSquare", true));
        {
            CVector2D size = {1.0f, 1.0f};
            fn_71011cf8d0(background, &size);
        }
        fn_71011d0088(background, false);
        {
            UnkButtonColor_lafed98 color(0.4f, 0.4f, 0.4f, 1.0f);
            unk_gui::fn_71011cfc24(background, reinterpret_cast<const unk_gui::UnkColor&>(color), true);
        }
        fn_71011ef384(reinterpret_cast<char*>(LabelOf(self->text)), false);
        fn_71011d968c(self, self->text);
    }

    PropertyBag submenu_properties;
    fn_710050f4ac(&submenu_properties, FocusableId(), false);
    fn_710033187c(&submenu_properties, GameManagerIdTable().field_0x1f20, 0.0f);
    fn_710033187c(&submenu_properties, RightXId(), 0.0f);
    UnkGuiRoot* submenu_root = g_unk_717271e8f8;
    self->submenu = CreateButton(submenu_root, ValueButtonId(), &submenu_properties);
    if (self->submenu) {
        BackgroundOf(self->submenu);
        fn_71011f8750(CStrId("WhiteSquare", true));
        fn_71011ef384(reinterpret_cast<char*>(LabelOf(self->submenu)), false);
        fn_71011d968c(self, self->submenu);
    }
}
