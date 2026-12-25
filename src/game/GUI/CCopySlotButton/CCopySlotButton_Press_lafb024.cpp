// GUI::CCopySlotButton's unit (tools/tu_map.py unit 1658): the press on a target slot. The main menu's display
// is switched off; when the main menu's save screen shows the target slot (+0x2c4) as used, the pop-up
// asks "#GUI_FILESELECT_OPTIONS_PROMPT_OVWR_CONFIRM_<slot + 1>" with the button's two callbacks
// (fn_7100afb870 on accept, fn_7100afb874 on back); otherwise the copy goes ahead (fn_7100afb2b8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CCopySlotButton.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMainMenuSlots.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkMapCallback_ovb0090;
struct UnkGuiComposition_ovb0090;

struct UnkCopySlotButton_ovb0131 {
    u8 pad_0x0[0x2c0];
    s32 source;  // 0x2c0
    s32 target;  // 0x2c4
};

void fn_7100afb2b8(UnkCopySlotButton_ovb0131* self);
void fn_7100afb870(UnkCopySlotButton_ovb0131* self);

// A callback: an object and a function to call on it.
struct UnkCopySlotCallback_ovb0131 {
    UnkCopySlotButton_ovb0131* object;
    void (*function)(UnkCopySlotButton_ovb0131*);
};

struct UnkCopySlotMenu_ovb0131 {
    u8 unk_0x0[0x540];
    ReflectedObject* popup;  // 0x540
};

struct UnkCopySlotPopUp_lafb024 {
    u8 pad_0x0[0x3a1];
    bool asking;  // 0x3a1
};

// Whether a save slot is empty (true also when there is no main menu), as fn_7100b7c598 tells it.
static inline bool IsSlotEmpty(s8 slot) {
    auto* menu = static_cast<UnkMainMenuMode*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")));
    if (!menu)
        return true;
    UnkSaveSlotEntryCopy entry(menu->GetSlot(slot).entry);
    return !entry.IsUsed();
}

void fn_7100afb024(UnkCopySlotButton_ovb0131* self) {
    ReflectedObject* menu = fn_7100e033a8(g_unk_7101d47310);
    if (menu) {
        if (fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230()))
            fn_71011cf2a4(reinterpret_cast<UnkGuiDisplayObject*>(menu), false);
        else
            menu = nullptr;
    }
    if (IsSlotEmpty(self->target)) {
        fn_7100afb2b8(self);
        return;
    }
    ReflectedObject* popup = reinterpret_cast<UnkCopySlotMenu_ovb0131*>(menu)->popup;
    if (!popup || !fn_710009d50c(popup->refl_GetDynamicClass(), fn_7100b5e368()))
        return;
    reinterpret_cast<UnkCopySlotPopUp_lafb024*>(popup)->asking = true;
    alignas(8) u8 prompt_storage[sizeof(CRntString)];
    CRntString* prompt = reinterpret_cast<CRntString*>(prompt_storage);
    fn_710007e6c4(prompt);
    CRntString_AppendCString(prompt, "#GUI_FILESELECT_OPTIONS_PROMPT_OVWR_CONFIRM_");
    fn_710007f634(prompt, self->target + 1);
    {
        CStrId back("#GUI_B_BACK", true);
        CStrId accept("#GUI_A_ACCEPT", true);
        CStrId text(prompt->data ? prompt->data : g_empty_text, true);
        UnkCopySlotCallback_ovb0131 accept_callback = {self, fn_7100afb870};
        UnkCopySlotCallback_ovb0131 back_callback = {self, fn_7100afb874};
        CPopUpComposition_ShowAcceptBackPrompt(reinterpret_cast<UnkGuiComposition_ovb0090*>(popup), &text, &accept, &back,
                      reinterpret_cast<const UnkMapCallback_ovb0090*>(&accept_callback),
                      reinterpret_cast<const UnkMapCallback_ovb0090*>(&back_callback), 0, -1.0f);
    }
    CRntString_Destroy(prompt);
}
