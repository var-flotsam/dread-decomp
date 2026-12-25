// Unit 2727 (gui/scripts/msemenu_mainmenu.lua): reports a finished copy into one of the three profile slots.
// Shows the copy-report prompt on the main menu's pop-up and fills the slot's empty property bag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/PropertyBag.h"
#include "game/UnkAmiiboCallback_laf0d38.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2727.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkMainMenu_l191684 {
    u8 pad_0x0[0x540];
    ReflectedObject* popup;  // 0x540
};

// One profile slot: its property bag and the rest of the slot.
struct UnkProfileSlot_l191684 {
    PropertyBag bag;
    u8 pad[0x140 - sizeof(PropertyBag)];
};

struct UnkFileMenu_l191684 {
    u8 pad_0x0[0x50];
    ReflectedObject* menu;  // 0x50
    u8 pad_0x58[0x20];
    UnkProfileSlot_l191684 slots[3];  // 0x78
};
static_assert(__builtin_offsetof(UnkFileMenu_l191684, slots) == 0x78, "slots");
static_assert(sizeof(UnkProfileSlot_l191684) == 0x140, "slot");

// Whether the profile id is the one of the slot at index.
static inline bool IsSlotProfile(const CRntString* profile, u32 index) {
    CRntString id = fn_7100df703c(index);
    return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(profile),
                         reinterpret_cast<const UnkCompared_0x30*>(&id));
}

// The bag of slot 0, 1 or 2 (index is one of them).
static inline PropertyBag* SlotBag(UnkFileMenu_l191684* self, u32 index) {
    switch (index) {
    case 0:
        return &self->slots[0].bag;
    case 1:
        return &self->slots[1].bag;
    case 2:
        return &self->slots[2].bag;
    }
    __builtin_unreachable();
}

void fn_7101191684(UnkFileMenu_l191684* self, void* source, const CRntString* profile) {
    u32 index;
    if (IsSlotProfile(profile, 0))
        index = 0;
    else if (IsSlotProfile(profile, 1))
        index = 1;
    else if (IsSlotProfile(profile, 2))
        index = 2;
    else
        return;

    ReflectedObject* menu = self->menu;
    if (menu && fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230())) {
        ReflectedObject* popup = reinterpret_cast<UnkMainMenu_l191684*>(menu)->popup;
        if (popup && fn_710009d50c(popup->refl_GetDynamicClass(), fn_7100b5e368())) {
            fn_7100b5fd9c(reinterpret_cast<UnkAmiiboMessages_laf0d38*>(popup),
                          CStrId("#GUI_FILESELECT_OPTIONS_PROMPT_COPY_REPORT_OK", true),
                          UnkAmiiboCallback_laf0d38(
                              reinterpret_cast<UnkAmiiboComposition_laf0d38*>(self),
                              reinterpret_cast<void (*)(UnkAmiiboComposition_laf0d38*)>(fn_7101192390)),
                          true, false);
        }
    }

    PropertyBag* bag = SlotBag(self, index);
    if (bag->records.count != 0)
        return;
    fn_710050e4dc(bag, CStrId("ProfileID", true), profile->data ? profile->data : g_empty_text);
    fn_710050e4dc(bag, CStrId("Description", true),
                  g_empty_rnt_string.data ? g_empty_rnt_string.data : g_empty_text);
    fn_710050f4ac(bag, CStrId("ValidData", true), true);
}
