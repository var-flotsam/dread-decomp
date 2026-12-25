// lua_bind unit: a GUI script call that adds a named container to the display object at argument 1 and, when a
// name was given, fills it with a black white-square "Background" sprite and a list composition.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CSprite.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "../../game_s7/UnkGuiS7.h"
#include "game/lua_bind.h"
#include "game/lua_lib.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

// The GUI objects and their 2D values, as src/game/GUI/CMapMenuController.cpp names them.
using UnkGuiObj = UnkGuiDisplayObject;
using UnkVec2f = base::math::CVector2D;

void fn_71011cfdb8(UnkGuiObj* object, const UnkVec2f* scale);
void fn_71011f88e8(UnkGuiDisplayObject* self, u32 value);

struct UnkList_ovb0059;
UnkList_ovb0059* CList_CreateListComposition();

struct UnkPanelColor_l0981d0 {
    f32 r, g, b, a;
    UnkPanelColor_l0981d0(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct UnkPanelSpriteView_l0981d0 {
    u8 pad_0x0[0x184];
    bool field_0x184;
    u8 pad_0x185[0x1c0 - 0x185];
    u32 field_0x1c0;
    u32 field_0x1c4;
};
static_assert(__builtin_offsetof(UnkPanelSpriteView_l0981d0, field_0x1c4) == 0x1c4, "layout");

struct UnkPanelList_l0981d0 {
    u8 pad_0x0[0x260];
    bool field_0x260;
};

static inline void Setup_l0981d0(UnkGuiRoot* root, UnkGuiDisplayObject* object, const CStrId& name) {
    object->vf_0x18();
    auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(object);
    v->name = name;
    if (!v->field_0x187 &&
        (v->field_0x188 || v->field_0x184 ||
         (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object)))))
        fn_71011b5598(root, object);
}

// Makes a named display object container; true when it could not be made.
static inline bool PanelFails_l0981d0(UnkGuiRoot* root, const CStrId& name, UnkGuiDisplayObject*& panel) {
    panel = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x230, 0xc));
    fn_71011d8d24(panel);
    if (!panel)
        return true;
    Setup_l0981d0(root, panel, name);
    return false;
}

static inline void Activate_l0981d0(UnkGuiDisplayObject* object) {
    auto* v = reinterpret_cast<UnkPanelSpriteView_l0981d0*>(object);
    if (!v->field_0x184) {
        v->field_0x184 = true;
        object->vf_0xa0();
    }
}

static inline void SetField1c0_l0981d0(UnkGuiDisplayObject* object, u32 value) {
    reinterpret_cast<UnkPanelSpriteView_l0981d0*>(object)->field_0x1c0 = value;
    Activate_l0981d0(object);
}

static inline void SetField1c4_l0981d0(UnkGuiDisplayObject* object, u32 value) {
    reinterpret_cast<UnkPanelSpriteView_l0981d0*>(object)->field_0x1c4 = value;
    Activate_l0981d0(object);
}

int fn_71010981d0(lua_State* L) {
    const char* name = g_empty_text;
    UnkGuiDisplayObject* parent = fn_710109b870(L, 1);
    if (!parent)
        return 0;
    s32 with_background = fn_71010c0270(L, "_s", &name);
    if (!fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(parent->GetClass()),
                       reinterpret_cast<const base::reflection::CType*>(fn_71011d7b84())))
        return 0;
    UnkGuiDisplayObject* panel;
    bool failed;
    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        CStrId id(name, true);
        failed = PanelFails_l0981d0(root, id, panel);
    }
    if (failed)
        return 0;
    fn_71011cdce8(panel, false);
    fn_71011cf2a4(panel, false);
    fn_71011cf364(panel, -1);
    fn_71011cde44(panel, 2);
    fn_71011d968c(parent, panel);
    if (!with_background)
        return 0;

    UnkGuiDisplayObject* sprite;
    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        CStrId id("Background", true);
        sprite = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x1f0, 0xc));
        fn_71011f890c(sprite);
        if (sprite)
            Setup_l0981d0(root, sprite, id);
    }
    {
        CVector2D position{0.0f, 0.0f};
        fn_71011cde64(sprite, &position, 0, 0);
    }
    {
        CVector2D scale{1.0f, 1.0f};
        fn_71011cfdb8(sprite, &scale);
    }
    {
        CVector2D size{1.0f, 1.0f};
        fn_71011cf8d0(sprite, &size);
    }
    fn_71011d0088(sprite, false);
    fn_71011f88e8(sprite, 0);
    SetField1c0_l0981d0(sprite, 0);
    SetField1c4_l0981d0(sprite, 0);
    fn_71011f8bdc(static_cast<UnkGuiSprite*>(sprite), CStrId("global/WhiteSquare", true));
    UnkPanelColor_l0981d0 color(0.0f, 0.0f, 0.0f, 1.0f);
    unk_gui::fn_71011cfc24(sprite, reinterpret_cast<const unk_gui::UnkColor&>(color), true);
    fn_71011d968c(panel, sprite);
    UnkList_ovb0059* list = CList_CreateListComposition();
    reinterpret_cast<UnkPanelList_l0981d0*>(list)->field_0x260 = true;
    fn_71011d968c(panel, reinterpret_cast<UnkGuiDisplayObject*>(list));
    return fn_7101075ad0(L, panel);
}
