// Unit 2667 (lua_bind): a GUI script call that adds a named container to the display object at
// argument 1, with a black "Background" sprite and a list composition inside it.
// Names and layouts are placeholders.
#include "../../../lib/lua/lua.h"
#include "base/global/CRntVector.h"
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
#include "../../../src/game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;

UnkGuiDisplayObject* fn_710109b870(lua_State* L, int index);
void fn_71011cfdb8(UnkGuiDisplayObject* self, const base::math::CVector2D* scale);
void fn_71011f88e8(UnkGuiDisplayObject* self, bool value);
UnkGuiDisplayObject* CList_CreateListComposition();
int fn_7101075ad0(lua_State* L, UnkGuiDisplayObject* object);

struct UnkVec2_l0981d0 {
    f32 x, y;
    UnkVec2_l0981d0(f32 x_, f32 y_) : x(x_), y(y_) {}
};

struct UnkColor_l0981d0 {
    f32 r, g, b, a;
    UnkColor_l0981d0(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct UnkPanelFlags_l0981d0 {
    void* vtable;
    u8 pad_0x8[0x17c];
    bool field_0x184;
    u8 pad_0x185[0x3b];
    u32 field_0x1c0;
    u32 field_0x1c4;
    u8 pad_0x1c8[0x98];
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

static inline void Activate_l0981d0(UnkGuiDisplayObject* object) {
    auto* v = reinterpret_cast<UnkPanelFlags_l0981d0*>(object);
    if (!v->field_0x184) {
        v->field_0x184 = true;
        object->vf_0xa0();
    }
}

int fn_71010981d0(lua_State* L) {
    UnkGuiDisplayObject* parent = fn_710109b870(L, 1);
    if (!parent)
        return 0;
    const char* name = g_empty_text;
    s32 found = fn_71010c0270(L, "_s", &name);
    if (!fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(parent->GetClass()),
                       reinterpret_cast<const base::reflection::CType*>(fn_71011d7b84())))
        return 0;
    UnkGuiDisplayObject* panel;
    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        CStrId id(name, true);
        panel = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x230, 0xc));
        fn_71011d8d24(panel);
        if (panel)
            Setup_l0981d0(root, panel, id);
    }
    if (!panel)
        return 0;
    fn_71011cdce8(panel, false);
    fn_71011cf2a4(panel, false);
    fn_71011cf364(panel, -1);
    fn_71011cde44(panel, 2);
    fn_71011d968c(parent, panel);
    if (!found)
        return 0;

    UnkGuiRoot* root = g_unk_717271e8f8;
    UnkGuiDisplayObject* sprite;
    {
        CStrId id("Background", true);
        sprite = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x1f0, 0xc));
        fn_71011f890c(sprite);
        if (sprite)
            Setup_l0981d0(root, sprite, id);
    }
    {
        UnkVec2_l0981d0 zero(0.0f, 0.0f);
        fn_71011cde64(sprite, reinterpret_cast<const base::math::CVector2D*>(&zero), 0, 0);
    }
    {
        UnkVec2_l0981d0 one(1.0f, 1.0f);
        fn_71011cfdb8(sprite, reinterpret_cast<const base::math::CVector2D*>(&one));
    }
    {
        UnkVec2_l0981d0 one(1.0f, 1.0f);
        fn_71011cf8d0(reinterpret_cast<UnkSprite_spr*>(sprite), reinterpret_cast<const base::math::CVector2D*>(&one));
    }
    fn_71011d0088(sprite, false);
    fn_71011f88e8(sprite, false);
    auto* flags = reinterpret_cast<UnkPanelFlags_l0981d0*>(sprite);
    flags->field_0x1c0 = 0;
    Activate_l0981d0(sprite);
    flags->field_0x1c4 = 0;
    Activate_l0981d0(sprite);
    fn_71011f8bdc(sprite, CStrId("global/WhiteSquare", true));
    UnkColor_l0981d0 color(0.0f, 0.0f, 0.0f, 1.0f);
    unk_gui::fn_71011cfc24(sprite, reinterpret_cast<const unk_gui::UnkColor&>(color), true);
    fn_71011d968c(panel, sprite);
    UnkGuiDisplayObject* list = CList_CreateListComposition();
    reinterpret_cast<UnkPanelFlags_l0981d0*>(list)->field_0x260 = true;
    fn_71011d968c(panel, list);
    return fn_7101075ad0(L, panel);
}
