// CMainMenu (unit 1687): switches the menu to another state. The old state's exit handler runs, the new state's
// enter handler runs, the menu registers its key and then the composition's content (or logo, or the slot
// selection's or main composition's target) is shown and registered for updates. Names and layouts are placeholders.
#include "UnkClone.h"
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CMainMenu.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "reflected/GUI/CMainMenuComposition.h"
#include "reflected/GUI/CSlotSelectedComposition.h"
#include "types.h"

using base::global::CStrId;

struct UnkClone_fn_7100b34974;
using UnkMenuStateSlot_lb35704 = UnkCloneElem<UnkClone_fn_7100b34974, 8>;
extern template UnkMenuStateSlot_lb35704& base::global::CRntVector<UnkMenuStateSlot_lb35704>::GrowAt(u32);

struct UnkMenuState_lb35704;

struct UnkMenuState_lb35704 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void OnEnter(void* menu);
    virtual void vf_0x20();
    virtual void OnExit(void* menu);
};

struct UnkMenuTargetHolder_lb35704 {
    s32** counts;
    u8 pad_0x8[9];
    bool field_0x11;
};

struct UnkMenuUpdater_lb35704 {
    u8 pad_0x0[0x18];
    base::DeferredSet<void> set;
};

struct UnkMenuTarget_lb35704 {
    virtual void vf_0x0();
    u8 pad_0x8[0x28];
    UnkMenuTargetHolder_lb35704* field_0x30;
    virtual UnkMenuUpdater_lb35704* GetUpdater();
};

void fn_7100b36ee8(GUI::CMainMenuComposition* composition);
UnkMenuTarget_lb35704* fn_7100b36fb8(GUI::CMainMenuComposition* composition);
void fn_7100b7ccd0(GUI::CSlotSelectedComposition* composition);

struct UnkMenuAnimated_lb35704 {
    virtual void vf_0x0();
    void Play(const char* name, bool flag) {
        using Fn = void (*)(UnkMenuAnimated_lb35704*, const char*, bool);
        (*reinterpret_cast<Fn**>(this))[0x1e8 / 8](this, name, flag);
    }
};

struct UnkMenuNamed_lb35704 {
    u8 pad_0x0[0x130];
    CStrId name;  // 0x130
};

struct UnkMenuLock_lb35704 {
    u8 pad_0x0[0xb4];
    bool locked;  // 0xb4
};

struct UnkMainMenu_lb35704 {
    u8 pad_0x0[0x248];
    base::DeferredSet<void>* registered_in;  // 0x248
    u8 pad_0x250[0x10];
    bool flag_0x260;
    u8 pad_0x261[7];
    UnkGuiDisplayObject* display;  // 0x268
    UnkMenuNamed_lb35704* composition;  // 0x270
    u32 state;  // 0x278
    u32 previous;  // 0x27c
    u32 next;  // 0x280
    u8 pad_0x284[0x2b8 - 0x284];
    base::global::CRntVector<UnkMenuStateSlot_lb35704> states;  // 0x2b8
    u8 pad_0x2e0[0x358 - 0x2e0];
    UnkGuiDisplayObject* mainComposition;  // 0x358
    u8 pad_0x360[0x3a0 - 0x360];
    UnkGuiDisplayObject* slotComposition;  // 0x3a0
    u8 pad_0x3a8[0x540 - 0x3a8];
    UnkMenuLock_lb35704* lock;  // 0x540
};
static_assert(__builtin_offsetof(UnkMainMenu_lb35704, lock) == 0x540, "UnkMainMenu_lb35704");

template <class T, class Getter>
static inline T* CastTo(UnkGuiDisplayObject* object, Getter getter) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->GetClass(), getter()) ? reinterpret_cast<T*>(object) : nullptr;
}

static inline UnkMenuState_lb35704* StateAt(UnkMainMenu_lb35704* self, u32 index) {
    return *reinterpret_cast<UnkMenuState_lb35704**>(&self->states.GrowAt(index));
}

void fn_7100b35704(base::reflection::ReflectedObject* menu, u32 newState, bool apply) {
    UnkMainMenu_lb35704* self = reinterpret_cast<UnkMainMenu_lb35704*>(menu);
    self->next = newState;
    if (!apply)
        return;
    self->flag_0x260 = false;
    self->composition = nullptr;
    u32 current = self->state;
    if (current <= 13) {
        StateAt(self, current)->OnExit(self);
        if (self->flag_0x260)
            return;
    }
    u32 next = self->next;
    self->previous = self->state;
    self->state = next;
    if (next > 13)
        return;
    StateAt(self, next)->OnEnter(self);
    reinterpret_cast<UnkMenuAnimated_lb35704*>(self->display)->Play("Background_Highlight", false);
    fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763718);
    if (!self->display->field_0xb4) {
        UnkMenuTarget_lb35704* target;
        if (self->composition && self->composition->name == CStrId("slotselectioncomposition", true) &&
            self->state == 3) {
            GUI::CMainMenuComposition* main =
                CastTo<GUI::CMainMenuComposition>(self->mainComposition, GUI::CMainMenuComposition::refl_GetClass);
            fn_7100b36ee8(main);
            target = fn_7100b36fb8(main);
            fn_71011cdce8(self->display, true);
        } else if (self->composition && self->composition->name == CStrId("mainmenucomposition", true) &&
                   self->state == 4) {
            fn_7100b7ccd0(CastTo<GUI::CSlotSelectedComposition>(self->slotComposition,
                                                                GUI::CSlotSelectedComposition::refl_GetClass));
            target = reinterpret_cast<UnkMenuTarget_lb35704*>(self->slotComposition);
            fn_71011cdce8(self->display, true);
        } else {
            reinterpret_cast<UnkMenuAnimated_lb35704*>(self->display)->Play("OnShow", false);
            target = reinterpret_cast<UnkMenuTarget_lb35704*>(fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(self->display), CStrId("Content", true)));
            if (target) {
                fn_71011cdce8(self->display, true);
            } else {
                target = reinterpret_cast<UnkMenuTarget_lb35704*>(fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(self->display), CStrId("Logo", true)));
                fn_71011cdce8(self->display, true);
            }
        }
        if (target && target->field_0x30) {
            UnkMenuTargetHolder_lb35704* holder = target->field_0x30;
            if (**holder->counts >= 2 && !holder->field_0x11 && !self->registered_in) {
                fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763718);
                UnkMenuUpdater_lb35704* updater = target->GetUpdater();
                if (self->registered_in) {
                    fn_71004f3ea4(self->registered_in, &self->registered_in);
                    self->registered_in = nullptr;
                }
                self->registered_in = &updater->set;
                fn_71004f3cf0(self->registered_in, &self->registered_in);
                return;
            }
        }
    }
    fn_71011cf2a4(self->display, true);
    if (!self->lock->locked)
        fn_71011b6bbc(g_unk_717271e8f8, self->display, false);
}
