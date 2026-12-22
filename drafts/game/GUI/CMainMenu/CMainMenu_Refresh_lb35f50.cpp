// CMainMenu (unit 1687): hides the current composition, enters the already chosen state and shows the display
// object again; like the state switch it then registers the menu's key and the composition's target for updates.
// Returns false when it registered one. Names and layouts are placeholders.
#include "UnkClone.h"
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CMainMenu.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "reflected/GUI/CMainMenuComposition.h"
#include "reflected/GUI/CSlotSelectedComposition.h"
#include "types.h"

using base::global::CStrId;

struct UnkClone_fn_7100b34974;
using UnkMenuStateSlot_lb35f50 = UnkCloneElem<UnkClone_fn_7100b34974, 8>;
extern template UnkMenuStateSlot_lb35f50& base::global::CRntVector<UnkMenuStateSlot_lb35f50>::GrowAt(u32);

struct UnkMenuState_lb35f50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void OnEnter(void* menu);
};

struct UnkMenuTargetHolder_lb35f50 {
    s32** counts;
    u8 pad_0x8[9];
    bool field_0x11;
};

struct UnkMenuUpdater_lb35f50 {
    u8 pad_0x0[0x18];
    base::DeferredSet<void> set;
};

struct UnkMenuTarget_lb35f50 {
    virtual void vf_0x0();
    u8 pad_0x8[0x28];
    UnkMenuTargetHolder_lb35f50* field_0x30;
    virtual UnkMenuUpdater_lb35f50* GetUpdater();
};

void fn_7100b36ee8(GUI::CMainMenuComposition* composition);
UnkMenuTarget_lb35f50* fn_7100b36fb8(GUI::CMainMenuComposition* composition);
void fn_7100b7ccd0(GUI::CSlotSelectedComposition* composition);

struct UnkMenuAnimated_lb35f50 {
    virtual void vf_0x0();
    void Play(const char* name, bool flag) {
        using Fn = void (*)(UnkMenuAnimated_lb35f50*, const char*, bool);
        (*reinterpret_cast<Fn**>(this))[0x1e8 / 8](this, name, flag);
    }
};

struct UnkMenuLock_lb35f50 {
    u8 pad_0x0[0xb4];
    bool locked;  // 0xb4
};

struct UnkMainMenu_lb35f50 {
    u8 pad_0x0[0x230];
    base::DeferredSet<void>* registered_0x230;  // 0x230
    u8 pad_0x238[0x10];
    base::DeferredSet<void>* registered_in;  // 0x248
    u8 pad_0x250[0x18];
    UnkGuiDisplayObject* display;  // 0x268
    UnkGuiDisplayObject* composition;  // 0x270
    u32 state;  // 0x278
    u32 previous;  // 0x27c
    u32 next;  // 0x280
    u8 pad_0x284[0x2b8 - 0x284];
    base::global::CRntVector<UnkMenuStateSlot_lb35f50> states;  // 0x2b8
    u8 pad_0x2e0[0x358 - 0x2e0];
    UnkGuiDisplayObject* mainComposition;  // 0x358
    u8 pad_0x360[0x3a0 - 0x360];
    UnkGuiDisplayObject* slotComposition;  // 0x3a0
    u8 pad_0x3a8[0x540 - 0x3a8];
    UnkMenuLock_lb35f50* lock;  // 0x540
};
static_assert(__builtin_offsetof(UnkMainMenu_lb35f50, lock) == 0x540, "UnkMainMenu_lb35f50");

template <class T, class Getter>
static inline T* CastTo(UnkGuiDisplayObject* object, Getter getter) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->GetClass(), getter()) ? reinterpret_cast<T*>(object) : nullptr;
}

// Registers the menu for the target's updates when the target has a source that is not yet registered;
// returns whether it did.
static inline bool Register(UnkMainMenu_lb35f50* self, UnkMenuTarget_lb35f50* target) {
    if (!target || !target->field_0x30)
        return false;
    UnkMenuTargetHolder_lb35f50* holder = target->field_0x30;
    if (**holder->counts < 2 || holder->field_0x11 || self->registered_in)
        return false;
    if (self->registered_0x230) {
        fn_71004f3ea4(self->registered_0x230, &self->registered_0x230);
        self->registered_0x230 = nullptr;
    }
    fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763718);
    UnkMenuUpdater_lb35f50* updater = target->GetUpdater();
    if (self->registered_in) {
        fn_71004f3ea4(self->registered_in, &self->registered_in);
        self->registered_in = nullptr;
    }
    self->registered_in = &updater->set;
    fn_71004f3cf0(self->registered_in, &self->registered_in);
    return true;
}

bool fn_7100b35f50(UnkMainMenu_lb35f50* self) {
    if (self->composition) {
        fn_71011cdce8(self->composition, false);
        fn_71011cd5a0(self->composition);
    }
    u32 next = self->next;
    self->previous = self->state;
    self->state = next;
    if (next > 13)
        return true;
    (*reinterpret_cast<UnkMenuState_lb35f50**>(&self->states.GrowAt(next)))->OnEnter(self);
    reinterpret_cast<UnkMenuAnimated_lb35f50*>(self->display)->Play("Background_Highlight", false);
    fn_710002ffb4(&g_unk_717271e8f8->field_0xca8, &g_unk_7172763718);
    if (!self->display->field_0xb4) {
        if (self->composition && self->composition->field_0x130 == CStrId("slotselectioncomposition", true) &&
            self->state == 3) {
            GUI::CMainMenuComposition* main =
                CastTo<GUI::CMainMenuComposition>(self->mainComposition, GUI::CMainMenuComposition::refl_GetClass);
            fn_7100b36ee8(main);
            UnkMenuTarget_lb35f50* target = fn_7100b36fb8(main);
            fn_71011cdce8(self->display, true);
            if (Register(self, target))
                return false;
        } else if (self->composition && self->composition->field_0x130 == CStrId("mainmenucomposition", true) &&
                   self->state == 4) {
            fn_7100b7ccd0(CastTo<GUI::CSlotSelectedComposition>(self->slotComposition,
                                                                GUI::CSlotSelectedComposition::refl_GetClass));
            UnkMenuTarget_lb35f50* target = reinterpret_cast<UnkMenuTarget_lb35f50*>(self->slotComposition);
            fn_71011cdce8(self->display, true);
            if (Register(self, target))
                return false;
        } else {
            reinterpret_cast<UnkMenuAnimated_lb35f50*>(self->display)->Play("OnShow", false);
            UnkMenuTarget_lb35f50* target =
                reinterpret_cast<UnkMenuTarget_lb35f50*>(fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(self->display), CStrId("Content", true)));
            if (target) {
                fn_71011cdce8(self->display, true);
            } else {
                target = reinterpret_cast<UnkMenuTarget_lb35f50*>(fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(self->display), CStrId("Logo", true)));
                fn_71011cdce8(self->display, true);
            }
            if (Register(self, target))
                return false;
        }
    }
    fn_71011cf2a4(self->display, true);
    if (!self->lock->locked)
        fn_71011b6bbc(g_unk_717271e8f8, self->display, false);
    return true;
}
