// UnkTU2566 (the minimap's unit): sets the minimap's scene up for the map just taken: resets its viewport, makes
// the map menu and shows the scenario in it, creates the draw objects with their depths and materials, applies the
// three fade styles, then draws the shapes, loads the room's model and passes the colours on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkMinimapView.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU140.h"
#include "game/UnkTU252.h"
#include "game/UnkTU254.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU287.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;

extern const CVector2D g_unk_7101ca9e98 __attribute__((visibility("hidden")));  // the viewport's scale

// Creates a draw object of the minimap in `slot`, with room for `size` shapes.
struct UnkMinimapOwner_le98a38;
void fn_7100e99d0c(UnkMinimapOwner_le98a38* self, UnkSceneObject** slot, u32 size, u32 mode, bool flag);
struct UnkMapMenu_lb3d2c8;
void fn_7100b3d2c8(UnkMapMenu_lb3d2c8* self, const CStrId* id, bool refresh);
struct UnkMinimapScene_le90c28;
void fn_7100e90c28(UnkMinimapScene_le90c28* self);
struct UnkMinimapOwner_v;
void fn_7100e99e18(UnkMinimapOwner_v* self, const CFilePathStrId* room);

// The map's on-screen viewport (as src/game/CMinimapManager.cpp has it).
struct UnkMinimapViewport_le98a38 {
    u8 pad_0x0[0x18];
    u8 node[0xfb];  // 0x18
    bool dirty;     // 0x113
    u8 pad_0x114[0x64];
    UnkMinimapView* view;  // 0x178

    void SetViewSize(const CVector2D& size) {
        UnkMinimapView* v = view;
        v->size = size;
        fn_71001c36c0(v, &v->pos, &v->size);
        dirty = true;
    }
    void SetViewPos(const CVector2D& pos) {
        UnkMinimapView* v = view;
        v->pos = pos;
        fn_71001c36c0(v, &v->pos, &v->size);
        dirty = true;
    }
};
static_assert(__builtin_offsetof(UnkMinimapViewport_le98a38, view) == 0x178, "layout");

// The numbers of a fade style.
struct UnkFadeParams_le98a38 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
};

// A fade style: its numbers, a name and a word.
struct UnkFadeStyle_le98a38 {
    UnkFadeParams_le98a38 params;
    UnkBufferString<0x20, g_unk_7101a1b5a0> name;  // 0x10
    u32 field_0x78;

    UnkFadeStyle_le98a38(f32 a, f32 b, f32 c, const char* text) : params{a, b, c}, name(text), field_0x78(0) {}

    bool operator!=(const UnkFadeStyle_le98a38& other) const {
        return params.field_0x4 != other.params.field_0x4 || CRntString_KeysDiffer(name.Str(), other.name.Str()) ||
               params.field_0x8 != other.params.field_0x8;
    }
    UnkFadeStyle_le98a38& operator=(const UnkFadeStyle_le98a38& other) {
        params = other.params;
        CRntString_Assign(name.Str(), other.name.Str());
        field_0x78 = other.field_0x78;
        return *this;
    }
};
static_assert(__builtin_offsetof(UnkFadeStyle_le98a38, field_0x78) == 0x78, "layout");

extern const UnkFadeStyle_le98a38 g_unk_71727cbf10;
extern const UnkFadeStyle_le98a38 g_unk_71727cbf90;

// A fade of the minimap's (0xd8 bytes), refreshed when its style changes.
struct UnkFade_le98a38 {
    u8 pad_0x0[0x50];
    UnkFadeStyle_le98a38 style;  // 0x50
    u8 pad_0xd0[5];
    u8 in_use;  // 0xd5

    // Takes a style over and refreshes the fade when it is in use and the style changed.
    void SetStyle(const UnkFadeStyle_le98a38& value) {
        const bool changed = value != style;
        style = value;
        if (changed & (in_use != 0))
            fn_7100eb7358(this, 0, 1);
    }
};
static_assert(sizeof(UnkFade_le98a38) == 0xd8, "layout");

struct UnkMaterial_le98a38 {
    CStrId name;
    CFilePathStrId path;
};

struct UnkMinimapDef_le98a38 {
    u8 pad_0x0[0x60];
    UnkMaterial_le98a38 material_a;  // 0x60
    u8 pad_0x70[8];
    UnkMaterial_le98a38 material_b;  // 0x78
};

// This function's own view of the owner.
struct UnkMinimapOwner_le98a38 {
    u8 pad_0x0[0x60];
    UnkMinimapDef_le98a38* def;  // 0x60
    u8 pad_0x68[0x110 - 0x68];
    CStrId area;  // 0x110
    u8 pad_0x118[0xd63d50 - 0x118];
    CVector2D offset;  // 0xd63d50
    u8 pad_0xd63d58[0x13];
    bool field_0xd63d6b;
    u8 pad_0xd63d6c[0xd63f40 - 0xd63d6c];
    WeakHandle* menu;  // 0xd63f40: the map menu's
    void* camera;
    UnkMinimapViewport_le98a38* viewport;  // 0xd63f50
    u8 pad_0xd63f58[0xd63f88 - 0xd63f58];
    UnkSceneObject* object_0xd63f88;
    UnkSceneObject* object_0xd63f90;
    UnkSceneObject* object_0xd63f98;
    UnkSceneObject* object_0xd63fa0;
    UnkSceneObject* object_0xd63fa8;
    UnkSceneObject* object_0xd63fb0;
    UnkSceneObject* object_0xd63fb8;
    u8 pad_0xd63fc0[0xd64470 - 0xd63fc0];
    UnkFade_le98a38 fade_a;  // 0xd64470
    UnkFade_le98a38 fade_b;  // 0xd64548
    u8 pad_0xd64620[0x50];
    UnkFade_le98a38 fade_c;  // 0xd64670
};
static_assert(__builtin_offsetof(UnkMinimapOwner_le98a38, offset) == 0xd63d50, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le98a38, viewport) == 0xd63f50, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le98a38, object_0xd63fb8) == 0xd63fb8, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le98a38, fade_a) == 0xd64470, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le98a38, fade_c) == 0xd64670, "layout");

// The object as the map menu, or null when it is of another class.
static inline UnkGuiDisplayObject* AsMapMenu(UnkGuiDisplayObject* object) {
    return object && fn_710009d50c(object->GetClass(), fn_7100b37430()) ? object : nullptr;
}

// Whether the object's sub-object has the flag at +0x122 (a byte of its own) off from now on.
static inline void ClearFlag(UnkSceneObject* object) {
    struct SubFlags {
        u8 pad_0x0[0x122];
        bool field_0x122;
    };
    reinterpret_cast<SubFlags*>(object->field_0x130)->field_0x122 = false;
}

// Places the object at a depth.
static inline void SetDepth(UnkSceneObject* object, f32 z) {
    const base::math::Vector3 position(0.0f, 0.0f, z);
    fn_7100149460(object, &position);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100e98a38(UnkMinimapOwner_le98a38* self) {
    fn_710020ac34(reinterpret_cast<UnkToggle*>(self->viewport->node), false);
    fn_710020a4c4(self->viewport->node, UnkMinimapVec3(0.79f, -0.4f, 0.0f));
    fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(self->viewport->node), &g_unk_7101ca9e98);
    self->viewport->SetViewSize({1.0f, 1.0f});
    self->viewport->SetViewPos({0.0f, 0.0f});

    if (!self->menu || !self->menu->target) {
        UnkGuiDisplayObject* menu =
            AsMapMenu(fn_71011b69d8(g_unk_717271e8f8, CRntString("MapMenuComposition")).Get());
        fn_71011d968c(reinterpret_cast<UnkGuiDisplayObject*>(fn_7100deac84(g_unk_7101d47310)), menu);
        AssignRef(&self->menu, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(menu)));
    }
    fn_7100b3d2c8(reinterpret_cast<UnkMapMenu_lb3d2c8*>(self->menu ? self->menu->target : nullptr), &self->area,
                  false);
    self->offset.x = g_unk_7101647780.x;
    self->offset.y = g_unk_7101647780.y;

    fn_7100e99d0c(self, &self->object_0xd63f90, 400, 2, true);
    fn_7100e99d0c(self, &self->object_0xd63f88, 1000, 0, false);
    fn_7100e99d0c(self, &self->object_0xd63f98, 500, 4, true);
    fn_7100e99d0c(self, &self->object_0xd63fa8, 200, 4, true);
    fn_7100e99d0c(self, &self->object_0xd63fa0, 1800, 4, true);
    ClearFlag(self->object_0xd63f98);
    ClearFlag(self->object_0xd63fa0);
    ClearFlag(self->object_0xd63fa8);
    SetDepth(self->object_0xd63f98, 0.0f);
    SetDepth(self->object_0xd63fb0, 100.0f);
    SetDepth(self->object_0xd63fb8, 200.0f);
    SetDepth(self->object_0xd63fa0, 900.0f);
    SetDepth(self->object_0xd63fa8, 1000.0f);
    {
        UnkSceneObject* object = self->object_0xd63f98;
        const UnkMaterial_le98a38 material = self->def->material_a;
        fn_71001be020(object->field_0x130, reinterpret_cast<const u64*>(&material.path));
    }
    {
        UnkSceneObject* object = self->object_0xd63fa8;
        const UnkMaterial_le98a38 material = self->def->material_a;
        fn_71001be020(object->field_0x130, reinterpret_cast<const u64*>(&material.path));
    }
    {
        UnkSceneObject* object = self->object_0xd63fa0;
        const UnkMaterial_le98a38 material = self->def->material_b;
        fn_71001be020(object->field_0x130, reinterpret_cast<const u64*>(&material.path));
    }

    self->fade_a.SetStyle(g_unk_71727cbf10);
    fn_7100eb7358(&self->fade_a, 1, 0);
    self->fade_b.SetStyle(g_unk_71727cbf90);
    fn_7100eb7358(&self->fade_b, self->field_0xd63d6b, 1);
    self->fade_c.SetStyle(UnkFadeStyle_le98a38(0.2f, 0.7f, 0.3f, "s"));
    fn_7100eb7358(&self->fade_c, 0, 0);

    fn_7100e90c28(reinterpret_cast<UnkMinimapScene_le90c28*>(self));
    fn_7100e99e18(reinterpret_cast<UnkMinimapOwner_v*>(self), reinterpret_cast<const CFilePathStrId*>(&self->area));
    fn_7100e8fb5c(reinterpret_cast<UnkMinimapSetter_le8fb5c*>(self), true, true);
}
