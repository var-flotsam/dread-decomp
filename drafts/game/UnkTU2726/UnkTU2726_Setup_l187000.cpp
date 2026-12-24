// Unit 2726 (gui/scripts/msemenu_ingame.lua): the in-game menu's set-up. Builds the "GameOverContinue" and
// "GameOverQuit" labels (digital_medium, centred, added to the GUI menu) unless started in the editor.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CActorComponent.h"
#include "game/CCameraComponent.h"
#include "game/GUI/CLabel.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU315.h"
#include "game/nn/time.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkStruct_71011ebdb4;
struct UnkCamComp7_ovb5;

void fn_7100df6c6c(UnkGameManager* self);
void fn_7100df5e50(UnkGameManager* self, const char* name);
void fn_71011867ec(char* self, const CRntString* name);
void fn_71010e21f0(void* camera);
void fn_7101187644(char* self);
void fn_7101187c30();
void fn_710118f948(char* p0, char* p1, u32 p2);

struct UnkTwoWords_l187000 {
    u64 a;
    u64 b;
};
extern UnkTwoWords_l187000 g_unk_710164d1cc;
extern UnkTwoWords_l187000 g_unk_7172a0b7f8;
extern UnkGuiDisplayObject* g_unk_7172a0b8e0;
extern UnkGuiDisplayObject* g_unk_7172a0b8e8;
extern const char32_t g_unk_7172a0b880[];
extern const char32_t g_unk_7172a0b878[];

struct UnkMenuLabelView_l187000 {
    u8 pad_0x0[0x130];
    CStrId name;
    u8 pad_0x138[4];
    s32 color;  // 0x13c
    u8 pad_0x140[0x44];
    bool field_0x184;
    u8 pad_0x185;
    bool field_0x186;
    bool field_0x187;
    bool field_0x188;
    u8 pad_0x189[0x2f8 - 0x189];
    u32 field_0x2f8;
};

static inline void Setup_l187000(UnkGuiRoot* root, UnkGuiDisplayObject* object, const CStrId& name) {
    object->vf_0x18();
    auto* v = reinterpret_cast<UnkMenuLabelView_l187000*>(object);
    v->name = name;
    if (!v->field_0x187 &&
        (v->field_0x188 || v->field_0x184 ||
         (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object)))))
        fn_71011b5598(root, object);
}

void fn_7101187000(char* self, const CRntString* mode) {
    fn_7100218a1c(g_unk_7101d47300, false);
    fn_7100218b68(g_unk_7101d47300, 1);
    fn_7100df6c6c(g_unk_7101d47310);
    fn_71011867ec(self, mode);
    if (!g_unk_7101d47340) {
        UnkSoundHolder* holder = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    {
        CStrId ingame("Ingame", true);
    }
    fn_71011b3768(g_unk_717271e8f8);
    if (CRntString_EqualsCString(mode, "EDITOR"))
        return;
    if (CRntString_EqualsCString(mode, "LOADING")) {
        void* camera = fn_7100defcec(g_unk_7101d47310);
        if (camera) {
            fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(camera), true);
            fn_71010e21f0(camera);
            fn_71010e51e4(reinterpret_cast<UnkCamComp7_ovb5*>(camera));
        }
    }
    fn_7100df5e50(g_unk_7101d47310, "MainCamera");
    fn_7101187644(self);
    fn_7101187c30();
    {
        UnkCallback_kr callback = {self, reinterpret_cast<void (*)()>(fn_710118f948)};
        fn_71011995c0(g_unk_7101d47330, callback);
    }
    g_unk_7172a0b7f8 = g_unk_710164d1cc;

    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        {
            CStrId id("GameOverContinue", true);
            auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
            fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
            if (label)
                Setup_l187000(root, label, id);
            g_unk_7172a0b8e0 = label;
        }
        fn_71011d0088(g_unk_7172a0b8e0, true);
        fn_71011eec50(g_unk_7172a0b8e0, 1.0f);
        {
            UnkGuiDisplayObject* label = g_unk_7172a0b8e0;
            CStrId font("digital_medium", true);
            CLabel_SetFont(static_cast<UnkGuiLabel*>(label), font);
        }
        fn_71011ed018(static_cast<UnkGuiLabel*>(g_unk_7172a0b8e0), 1);
        fn_71011ed084(g_unk_7172a0b8e0, 1);
        fn_71011d968c(g_unk_717271e8f8->menu, g_unk_7172a0b8e0);
        fn_71011ecfbc(static_cast<UnkGuiLabel*>(g_unk_7172a0b8e0), g_unk_7172a0b880);
        fn_71011cdce8(g_unk_7172a0b8e0, false);
        fn_71011cdc30(g_unk_7172a0b8e0, false);
        auto* view = reinterpret_cast<UnkMenuLabelView_l187000*>(g_unk_7172a0b8e0);
        view->color = -0x7d4;
        view->field_0x186 = true;
        base::math::CVector2D position;
        position.x = 0.0f;
        position.y = 0.0f;
        fn_71011cde64(g_unk_7172a0b8e0, &position, 1, 1);
        fn_71011cde44(g_unk_7172a0b8e0, 2);
        g_unk_7172a0b8e0->vf_0xa0();
        reinterpret_cast<UnkMenuLabelView_l187000*>(g_unk_7172a0b8e0)->field_0x2f8 = 3;
    }

    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        {
            CStrId id("GameOverQuit", true);
            auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
            fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
            if (label)
                Setup_l187000(root, label, id);
            g_unk_7172a0b8e8 = label;
        }
        fn_71011d0088(g_unk_7172a0b8e8, true);
        fn_71011eec50(g_unk_7172a0b8e8, 1.0f);
        {
            UnkGuiDisplayObject* label = g_unk_7172a0b8e8;
            CStrId font("digital_medium", true);
            CLabel_SetFont(static_cast<UnkGuiLabel*>(label), font);
        }
        fn_71011ed018(static_cast<UnkGuiLabel*>(g_unk_7172a0b8e8), 1);
        fn_71011ed084(g_unk_7172a0b8e8, 1);
        fn_71011d968c(g_unk_717271e8f8->menu, g_unk_7172a0b8e8);
        fn_71011ecfbc(static_cast<UnkGuiLabel*>(g_unk_7172a0b8e8), g_unk_7172a0b878);
        fn_71011cdce8(g_unk_7172a0b8e8, false);
        fn_71011cdc30(g_unk_7172a0b8e8, false);
        auto* view = reinterpret_cast<UnkMenuLabelView_l187000*>(g_unk_7172a0b8e8);
        view->color = -0x7d4;
        view->field_0x186 = true;
        base::math::CVector2D position;
        position.x = 0.0f;
        position.y = 0.06f;
        fn_71011cde64(g_unk_7172a0b8e8, &position, 1, 1);
        fn_71011cde44(g_unk_7172a0b8e8, 2);
        g_unk_7172a0b8e8->vf_0xa0();
        reinterpret_cast<UnkMenuLabelView_l187000*>(g_unk_7172a0b8e8)->field_0x2f8 = 3;
    }
}
