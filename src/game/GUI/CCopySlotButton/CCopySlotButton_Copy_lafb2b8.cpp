// GUI::CCopySlotButton's unit (tools/tu_map.py unit 1658): pressing the button plays its sound and copies the
// source save slot to the target one; on success it marks both slots used in the main menu and clears the main
// menu's string at +0x288.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkMainMenuSlots.h"
#include "game/UnkTU2553.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CRntString;
using base::reflection::ReflectedObject;
using unk_static_init::UnkEnumType;

extern UnkEnumType g_unk_71729f01e0;  // The copy button's sound event.

s32 fn_7100df7528(UnkGameManager* manager, const CRntString& scenario, const CRntString& name);

struct UnkCopySlotButton_ovb0131 {
    u8 pad_0x0[0x2c0];
    s32 source;  // 0x2c0
    s32 target;  // 0x2c4
};

struct UnkMainMenu_lafb2b8 {
    u8 pad_0x0[0x288];
    CRntString selected;  // 0x288

    void SetSelected(CRntString value) { CRntString_Assign(&selected, &value); }
};

void fn_7100afb2b8(UnkCopySlotButton_ovb0131* self) {
    fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f01e0), self);
    CRntString source = fn_7100df703c(self->source);
    CRntString target = fn_7100df703c(self->target);
    if (fn_7100df7528(g_unk_7101d47310, source, target) != 0)
        return;
    if (auto* menu = static_cast<UnkMainMenuMode*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")))) {
        menu->GetSlot(self->source).entry.bytes[0] = true;
        menu->GetSlot(self->target).entry.bytes[0] = true;
    }
    ReflectedObject* menu = fn_7100e033a8(g_unk_7101d47310);
    if (menu && fn_710009d50c(menu->refl_GetDynamicClass(), fn_7100b34230()))
        reinterpret_cast<UnkMainMenu_lafb2b8*>(menu)->SetSelected(g_empty_rnt_string);
}
