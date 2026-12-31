// From unit 2557 of tools/tu_map.py (0x7100e0f028-0x7100e140c0, no reflected class; it reflects the
// ELoadingScreen enum and names "LoadingScreen", "LoadinScreenTip%d" and the loading animations):
// the loading screen. Holds fn_7100e10aac (closes the loading screen) and fn_7100e0fc00 (the tips' labels).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "game/CBossAIComponent.h"
#include "game/GUI/CLabel.h"
#include "game/UnkFadeColor.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU244.h"
#include "game/UnkTU2557.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU286.h"
#include "game/UnkTU315.h"
#include "game/UnkTU58.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/UnkMask.h"
#include "reflected/GUI/CDisplayObject.h"
#include "types.h"

// The object behind +0x20 whose node at +0x18 shows the fade.
struct UnkLoadingFade {
    u8 unk_0x0[0x18];
    u8 node[1];
};

struct UnkLoadingScreen {
    s32 field_0x0;
    u8 unk_0x4[0x14];
    void* field_0x18;  // a render object handed back to the render manager (pool 3)
    UnkLoadingFade* field_0x20;
    s32 field_0x28;  // the loading video's id; 0x50 once it is stopped
    u8 unk_0x2c[0x1bc];
    bool field_0x1e8;
};
static_assert(__builtin_offsetof(UnkLoadingScreen, field_0x1e8) == 0x1e8, "UnkLoadingScreen placeholder layout");

// The video manager (0x150 bytes, created on first use; game/UnkTU2578.h).
struct UnkVideoManager;
static inline UnkVideoManager* VideoManager() {
    UnkVideoManager* s = g_unk_7101d47320;
    if (!s) {
        s = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(s);
        g_unk_7101d47320 = s;
    }
    return s;
}

// The music manager (game/sound/CMusicManager.h), created on first use.
void fn_7100fdca28(void* manager, bool);
static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

struct UnkItemBase_71011a91c4;
void fn_71002199b0(UnkRenderManager* self);
void fn_71002199b4(UnkRenderManager* self);
void fn_7100e13238(UnkLoadingScreen* self);

// Closes the loading screen: the fade node goes from black to clear over 0.3, then is hidden; the
// render objects go back to the render manager, the loading video is stopped once (id 0x50 then) with
// the music brought back on all channels, and the music and the GUI root are reset.
// NON_MATCHING(minor): scheduling only: the fade's 0.3 duration is materialised after the second
// colour's constant and store instead of before them (its constant then lands in x8, not x9).
void fn_7100e10aac(UnkLoadingScreen* self) {
    fn_71002199b0(g_unk_7101d47300);
    void* node = self->field_0x20->node;
    UnkFadeColor to(0.0f, 0.0f, 0.0f, 0.0f);
    UnkFadeColor from(0.0f, 0.0f, 0.0f, 1.0f);
    fn_7100209968(node, 0.3f, &to, &from);
    fn_71002199b4(g_unk_7101d47300);
    fn_71000810b0(1000);
    fn_7100219974(g_unk_7101d47300, 0);
    fn_7100209fec(self->field_0x20->node, false);
    self->field_0x1e8 = false;
    fn_7100e13238(self);
    if (g_unk_71727c0708) {
        fn_71002199d8(g_unk_7101d47300, static_cast<UnkItemBase_71011a91c4*>(g_unk_71727c0708), 0);
        g_unk_71727c0708 = nullptr;
    }
    if (self->field_0x28 != 0x50) {
        fn_7100f011c4(VideoManager(), self->field_0x28);
        fn_7100f00714(VideoManager());
        self->field_0x28 = 0x50;
        fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(MusicManager()), UnkMask(4),
                      UnkMaskOf<UnkMusicMaskTag>::All(), 0.2f);
    }
    if (self->field_0x18) {
        fn_71002199d8(g_unk_7101d47300, static_cast<UnkItemBase_71011a91c4*>(self->field_0x18), 3);
        self->field_0x18 = nullptr;
    }
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(MusicManager()), UnkMask(10), UnkMask(0x100), 0.2f);
    self->field_0x0 = 0;
    fn_7100fdca28(MusicManager(), 0);
    fn_71011b6b5c(g_unk_717271e8f8, 0);
}

// Creating a scene object and keeping it in a set (fn_7100e13928).
#include "base/core/CAsset.h"
#include "base/global/CStrId.h"

using base::global::CStrId;

// The created object (0x210 bytes), seen through the members used here; the set keys it by its +8
// (src/game/CCameraComponent/fn_71010e2278.cpp's UnkSceneObj_71010e2278 is the same object).
struct UnkSceneObj_71010e2278;
struct UnkCullView;
// A counted reference's assignment (the old object is reloaded after the new one's increment).
static inline void AssignCounted(base::core::CAsset*& self, base::core::CAsset* other) {
    if (self != other) {
        if (other)
            ++other->ref_count;
        if (base::core::CAsset* old = self) {
            if (--old->ref_count == 0)
                fn_710001737c(old);
        }
        self = other;
    }
}

// The object's part at +0x20: a polymorphic object showing a model.
struct UnkSceneObjPart {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();  // the model changed

    u8 pad_0x8[0x70];
    base::core::CAsset* model;  // +0x78

    void SetModel(base::core::CAsset* m) {
        AssignCounted(model, m);
        vf_0x90();
    }
};
static_assert(sizeof(UnkSceneObjPart) == 0x80, "UnkSceneObjPart placeholder layout");
struct UnkCreatedSceneObj {
    u8 pad_0x0[0x8];
    u8 key[0x8];  // +0x8: what the set keys
    base::core::CAsset* field_0x10;
    u8 pad_0x18[0x8];
    UnkSceneObjPart part;  // +0x20
    u8 pad_0xa0[0x88];
    UnkCullView* field_0x128;
};
static_assert(__builtin_offsetof(UnkCreatedSceneObj, field_0x128) == 0x128, "UnkCreatedSceneObj placeholder layout");
void fn_710014520c(UnkCreatedSceneObj* self, const CStrId* name);  // the constructor

// The set: the objects by their key.
using UnkSceneObjSet = base::global::CRntDictionary<void*, UnkCreatedSceneObj*>;

// Creates a scene object named `name` showing `model` (when there is one), adds it to `set` and
// stores it in `*out` (when given). Returns the object's key, null when the allocation failed.
void* fn_7100e13928(void* set_, void* model_, UnkSceneObj_71010e2278** out, const CStrId* name) {
    auto* set = static_cast<UnkSceneObjSet*>(set_);
    auto* model = static_cast<base::core::CAsset*>(model_);
    auto* obj = static_cast<UnkCreatedSceneObj*>(AllocateObject(0x210, 0x38));
    fn_710014520c(obj, name);
    void* key = nullptr;
    if (obj) {
        fn_71001b7a60(obj->field_0x128);
        AssignCounted(obj->field_0x10, model);
        key = obj->key;
        if (model)
            obj->part.SetModel(model);
        set->Insert(key, obj);
    }
    if (out)
        *out = reinterpret_cast<UnkSceneObj_71010e2278*>(obj);
    return key;
}

// ---- fn_7100e0fc00: the loading screen's tip labels ----

#include <stdio.h>

#include "base/math/CVector.h"
#include "../game_s7/UnkGuiS7.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"

struct UnkStruct_71011ebdb4;

// Names a newly built label and hands it to the root when it is to be shown.
static inline void Setup(UnkGuiRoot* root, UnkGuiLabel* label, const CStrId& id) {
    label->vf_0x18();
    auto* object = reinterpret_cast<GUI::CDisplayObject*>(label);
    object->sID = id;
    if (!object->queued_for_update &&
        (object->keep_updating || object->dirty ||
         (fn_71011cde14(label)->field_0x3c && (fn_71011ceac0(label) || fn_71011ceb34(label)))))
        fn_71011b5598(root, label);
}

static inline void SetFont(UnkGuiLabel* label, const char* name) {
    CStrId font(name, true);
    CLabel_SetFont(label, font);
}

static inline void Place(UnkGuiLabel* label, const base::math::CVector2D& position, u32 v_mode) {
    fn_71011cde64(label, &position, 1, v_mode);
}

static inline void SetColor(UnkGuiLabel* label, const UnkFadeColor& color) {
    fn_71011cfc24(label, reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
}

static inline void SetSortKey(UnkGuiLabel* label, s32 value) {
    auto* object = reinterpret_cast<GUI::CDisplayObject*>(label);
    object->sort_key = value;
    object->sort_key_changed = true;
}

// The tips' labels at +0x30 (three words each: the tip and its help, then a word not set here).
struct UnkLoadingTips {
    u8 pad_0x0[0x30];
    struct {
        UnkGuiLabel* tip;
        UnkGuiLabel* help;
        u64 field_0x10;
    } tips[16];
};

// Creates the 16 tips' labels ("LoadinScreenTip%d" in digital_medium, and "LoadinScreenTipHelp%d"
// in digital_small, right-aligned).
void fn_7100e0fc00(UnkLoadingTips* self) {
    char name[64];
    for (u32 i = 0; i < 16; ++i) {
        base::math::CVector2D position;
        sprintf(name, "LoadinScreenTip%d", i);
        {
            UnkGuiRoot* root = g_unk_717271e8f8;
            CStrId id(name, true);
            auto* label = static_cast<UnkGuiLabel*>(AllocateObject(sizeof(UnkGuiLabel), 0xc));
            fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
            if (label)
                Setup(root, label, id);
            self->tips[i].tip = label;
        }
        UnkGuiLabel* tip = self->tips[i].tip;
        fn_71011cdce8(tip, true);
        fn_71011cdc30(tip, true);
        fn_71011d0088(tip, false);
        fn_71011eec50(tip, 0.9f);
        SetFont(tip, "digital_medium");
        fn_71011ed018(tip, 0);
        fn_71011ed084(tip, 0);
        fn_71011cde44(tip, 3);
        position = {0.05f, -0.007f};
        Place(tip, position, 1);
        SetColor(tip, UnkFadeColor(1.0f, 1.0f, 1.0f, 1.0f));
        SetSortKey(tip, -49999);
        fn_71011cdce8(tip, false);
        fn_71011cdc30(tip, false);
        sprintf(name, "LoadinScreenTipHelp%d", i);
        {
            UnkGuiRoot* root = g_unk_717271e8f8;
            CStrId id(name, true);
            auto* label = static_cast<UnkGuiLabel*>(AllocateObject(sizeof(UnkGuiLabel), 0xc));
            fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
            if (label)
                Setup(root, label, id);
            self->tips[i].help = label;
        }
        UnkGuiLabel* help = self->tips[i].help;
        fn_71011cdce8(help, true);
        fn_71011cdc30(help, true);
        fn_71011d0088(help, false);
        fn_71011eec50(help, 0.9f);
        SetFont(help, "digital_small");
        fn_71011ed018(help, 0);
        fn_71011ed084(help, 2);
        fn_71011cde44(help, 3);
        position = {0.05f, -0.007f};
        Place(help, position, 3);
        SetColor(help, UnkFadeColor(1.0f, 1.0f, 1.0f, 1.0f));
        SetSortKey(help, -49999);
    }
}
