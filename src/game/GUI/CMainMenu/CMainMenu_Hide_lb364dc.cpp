// GUI::CMainMenu's unit (tools/tu_map.py): hides the menu's display object (fn_71011cf2a4) and picks the panel
// that goes with the menu's state (the main menu composition or the slot selected composition), or the
// "Content" / "Logo" child when neither fits. The key is registered with the GUI root again and, when the panel is
// usable and nothing holds the focus, the menu takes the panel's focus set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CMainMenu.h"
#include "game/GUI/CMainMenuComposition.h"
#include "game/GUI/CSlotSelectedComposition.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "types.h"

using base::global::CStrId;

struct UnkMenuPanelInfo_lb364dc {
    s32 count;
};

struct UnkMenuPanelHandle_lb364dc {
    UnkMenuPanelInfo_lb364dc* info;
    u8 pad_0x8[9];
    bool field_0x11;
};

struct UnkMenuFocusTarget_lb364dc {
    u8 pad_0x0[0x18];
    base::DeferredSet<void> set;  // 0x18
};

struct UnkMenuPanel_lb364dc {
    virtual const base::reflection::CClass* GetClass();
    u8 pad_0x8[0x28];
    UnkMenuPanelHandle_lb364dc* handle;  // 0x30

    UnkMenuFocusTarget_lb364dc* GetFocusTarget() {
        using Fn = UnkMenuFocusTarget_lb364dc* (*)(UnkMenuPanel_lb364dc*);
        return (*reinterpret_cast<Fn**>(this))[0x1f8 / 8](this);
    }
};

struct UnkMenuAnimated_lb364dc {
    virtual void vf_0x0();
    void Play(const char* name, bool flag) {
        using Fn = void (*)(UnkMenuAnimated_lb364dc*, const char*, bool);
        (*reinterpret_cast<Fn**>(this))[0x1e8 / 8](this, name, flag);
    }
};

struct UnkMenuHidden_lb364dc {
    u8 pad_0x0[0x230];
    base::DeferredSet<void>* focus;  // 0x230
    u8 pad_0x238[0x260 - 0x238];
    bool field_0x260;
    u8 pad_0x261[0x268 - 0x261];
    UnkGuiDisplayObjectContainer* display;  // 0x268
    u8 pad_0x270[8];
    u32 state;  // 0x278
    u8 pad_0x27c[4];
    u32 mode;   // 0x280
    u8 pad_0x284[0x358 - 0x284];
    UnkMenuPanel_lb364dc* main_panel;  // 0x358
    u8 pad_0x360[0x3a0 - 0x360];
    UnkMenuPanel_lb364dc* slot_panel;  // 0x3a0
};

template <const base::reflection::CClass* (*Class)()>
static inline UnkMenuPanel_lb364dc* As(UnkMenuPanel_lb364dc* obj) {
    return obj && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(obj->GetClass()),
                                reinterpret_cast<const base::reflection::CType*>(Class()))
               ? obj
               : nullptr;
}

void fn_7100b36fe4(UnkMenuPanel_lb364dc* panel);
void fn_7100b7ce94(UnkMenuPanel_lb364dc* panel);

void fn_7100b364dc(UnkMenuTarget* target) {
    UnkMenuHidden_lb364dc* self = reinterpret_cast<UnkMenuHidden_lb364dc*>(target);
    fn_71011cf2a4(self->display, false);
    UnkMenuPanel_lb364dc* panel;
    if (self->mode == 4 && self->state == 3) {
        fn_7100b36fe4(As<fn_7100b369a0>(self->main_panel));
        panel = self->main_panel;
    } else if (self->mode == 3 && self->state == 4) {
        fn_7100b7ce94(As<fn_7100b7c7d4>(self->slot_panel));
        panel = self->slot_panel;
    } else {
        reinterpret_cast<UnkMenuAnimated_lb364dc*>(self->display)->Play("OnHide", false);
        panel = reinterpret_cast<UnkMenuPanel_lb364dc*>(fn_71011d94d4(self->display, CStrId("Content", true)));
        if (!panel)
            panel = reinterpret_cast<UnkMenuPanel_lb364dc*>(fn_71011d94d4(self->display, CStrId("Logo", true)));
    }
    fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763718);
    if (panel && panel->handle && panel->handle->info->count >= 2 && !panel->handle->field_0x11 && !self->focus) {
        fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763718);
        self->field_0x260 = true;
        UnkMenuFocusTarget_lb364dc* focus_target = panel->GetFocusTarget();
        if (self->focus) {
            fn_71004f3ea4(self->focus, &self->focus);
            self->focus = nullptr;
        }
        self->focus = &focus_target->set;
        fn_71004f3cf0(&focus_target->set, &self->focus);
        return;
    }
    fn_71011cdce8(self->display, false);
}
