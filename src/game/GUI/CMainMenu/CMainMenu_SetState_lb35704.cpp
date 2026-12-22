// CMainMenu (unit 1687): sets the wanted state and, when asked to, leaves the current state, enters the new one
// and takes the focus set of the panel that goes with it. Names and layouts are placeholders.
#include "UnkClone.h"
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CMainMenu.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "types.h"

using base::global::CStrId;

const base::reflection::CClass* fn_7100b369a0();
const base::reflection::CClass* fn_7100b7c7d4();

struct UnkClone_fn_7100b34974;
using UnkMenuStateSlot_lb35704 = UnkCloneElem<UnkClone_fn_7100b34974, 8>;
extern template UnkMenuStateSlot_lb35704& base::global::CRntVector<UnkMenuStateSlot_lb35704>::GrowAt(u32);

struct UnkMenuState_lb35704 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void OnEnter(void* menu);
    virtual void vf_0x20();
    virtual void OnExit(void* menu);
};

struct UnkMenuPanelInfo_lb35704 {
    s32 count;
};

struct UnkMenuPanelHandle_lb35704 {
    UnkMenuPanelInfo_lb35704* info;
    u8 pad_0x8[9];
    bool field_0x11;
};

struct UnkMenuFocusTarget_lb35704 {
    u8 pad_0x0[0x18];
    base::DeferredSet<void> set;  // 0x18
};

struct UnkMenuPanel_lb35704 {
    virtual const base::reflection::CClass* GetClass();
    u8 pad_0x8[0x28];
    UnkMenuPanelHandle_lb35704* handle;  // 0x30

    UnkMenuFocusTarget_lb35704* GetFocusTarget() {
        using Fn = UnkMenuFocusTarget_lb35704* (*)(UnkMenuPanel_lb35704*);
        return (*reinterpret_cast<Fn**>(this))[0x1f8 / 8](this);
    }
};

struct UnkMenuAnimated_lb35704 {
    virtual void vf_0x0();
    void Play(const char* name, bool flag) {
        using Fn = void (*)(UnkMenuAnimated_lb35704*, const char*, bool);
        (*reinterpret_cast<Fn**>(this))[0x1e8 / 8](this, name, flag);
    }
};

struct UnkMenuLock_lb35704 {
    u8 pad_0x0[0xb4];
    bool locked;  // 0xb4
};

struct UnkMainMenu_lb35704 {
    u8 pad_0x0[0x230];
    u8 pad_0x230[0x18];
    base::DeferredSet<void>* focus_in;  // 0x248
    u8 pad_0x250[0x10];
    bool field_0x260;
    u8 pad_0x261[7];
    UnkGuiDisplayObjectContainer* display;  // 0x268
    UnkGuiDisplayObject* composition;       // 0x270
    u32 state;                              // 0x278
    u32 previous;                           // 0x27c
    u32 next;                               // 0x280
    u8 pad_0x284[0x2b8 - 0x284];
    base::global::CRntVector<UnkMenuStateSlot_lb35704> states;  // 0x2b8
    u8 pad_0x2e0[0x358 - 0x2e0];
    UnkGuiDisplayObject* main_panel;  // 0x358
    u8 pad_0x360[0x3a0 - 0x360];
    UnkGuiDisplayObject* slot_panel;  // 0x3a0
    u8 pad_0x3a8[0x540 - 0x3a8];
    UnkMenuLock_lb35704* lock;  // 0x540
};
static_assert(__builtin_offsetof(UnkMainMenu_lb35704, lock) == 0x540, "UnkMainMenu_lb35704");

template <const base::reflection::CClass* (*Class)()>
static inline UnkGuiDisplayObject* As(UnkGuiDisplayObject* obj) {
    return obj && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(obj->GetClass()),
                                reinterpret_cast<const base::reflection::CType*>(Class()))
               ? obj
               : nullptr;
}

void fn_7100b36ee8(UnkGuiDisplayObject* panel);
UnkGuiDisplayObject* fn_7100b36fb8(UnkGuiDisplayObject* panel);
void fn_7100b7ccd0(UnkGuiDisplayObject* panel);

// Takes the panel's focus set when the panel is usable and no set is held yet; returns whether it did.
static inline bool TakeFocus(UnkMainMenu_lb35704* self, UnkMenuPanel_lb35704* panel) {
    if (panel && panel->handle && panel->handle->info->count >= 2 && !panel->handle->field_0x11 && !self->focus_in) {
        fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763718);
        UnkMenuFocusTarget_lb35704* focus_target = panel->GetFocusTarget();
        if (self->focus_in) {
            fn_71004f3ea4(self->focus_in, &self->focus_in);
            self->focus_in = nullptr;
        }
        self->focus_in = &focus_target->set;
        fn_71004f3cf0(&focus_target->set, &self->focus_in);
        return true;
    }
    return false;
}

// Enters the wanted state and takes the focus set of the panel that goes with it.
static inline void EnterNext(UnkMainMenu_lb35704* self) {
    u32 next = self->next;
    self->previous = self->state;
    self->state = next;
    if (next > 13)
        return;
    (*reinterpret_cast<UnkMenuState_lb35704**>(&self->states.GrowAt(next)))->OnEnter(self);
    reinterpret_cast<UnkMenuAnimated_lb35704*>(self->display)->Play("Background_Highlight", false);
    fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763718);
    if (!self->display->field_0xb4) {
        UnkGuiDisplayObject* panel;
        if (self->composition && self->composition->field_0x130 == CStrId("slotselectioncomposition", true) &&
            self->state == 3) {
            UnkGuiDisplayObject* main = As<fn_7100b369a0>(self->main_panel);
            fn_7100b36ee8(main);
            panel = fn_7100b36fb8(main);
        } else if (self->composition && self->composition->field_0x130 == CStrId("mainmenucomposition", true) &&
                   self->state == 4) {
            fn_7100b7ccd0(As<fn_7100b7c7d4>(self->slot_panel));
            panel = self->slot_panel;
        } else {
            reinterpret_cast<UnkMenuAnimated_lb35704*>(self->display)->Play("OnShow", false);
            panel = fn_71011d94d4(self->display, CStrId("Content", true));
            if (!panel)
                panel = fn_71011d94d4(self->display, CStrId("Logo", true));
        }
        fn_71011cdce8(self->display, true);
        if (TakeFocus(self, reinterpret_cast<UnkMenuPanel_lb35704*>(panel)))
            return;
    }
    fn_71011cf2a4(self->display, true);
    if (!self->lock->locked)
        fn_71011b6bbc(g_unk_717271e8f8, self->display, false);
}

void fn_7100b35704(base::reflection::ReflectedObject* object, u32 state, bool change) {
    UnkMainMenu_lb35704* self = reinterpret_cast<UnkMainMenu_lb35704*>(object);
    self->next = state;
    if (!change)
        return;
    self->field_0x260 = false;
    self->composition = nullptr;
    if (self->state <= 13)
        (*reinterpret_cast<UnkMenuState_lb35704**>(&self->states.GrowAt(self->state)))->OnExit(self);
    if (!self->field_0x260)
        EnterNext(self);
}
