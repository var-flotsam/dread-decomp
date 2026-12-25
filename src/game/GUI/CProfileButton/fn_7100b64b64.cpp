// GUI::CProfileButton's unit (tools/tu_map.py unit 1712): after the base step (fn_71011bf3cc), when the
// main menu is up, copies the button's profile slot entry and plays the sound event for a used or an
// empty profile.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkMainMenuSlots.h"
#include "game/UnkTU2553.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CRntString;

// The base button's step (GUI::CButton, src/game/GUI/CButton/fn_71011bf3cc.cpp).
struct UnkButtonAccept_l1bf3cc;
void fn_71011bf3cc(UnkButtonAccept_l1bf3cc* self);

struct UnkProfileButton_lb64b64 {
    u8 pad_0x0[0x2a8];
    s32 slot;  // 0x2a8
};

void fn_7100b64b64(UnkProfileButton_lb64b64* self) {
    fn_71011bf3cc(reinterpret_cast<UnkButtonAccept_l1bf3cc*>(self));
    auto* menu = static_cast<UnkMainMenuMode*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")));
    if (!menu)
        return;
    fn_7100df9728(g_unk_7101d47310);
    UnkSaveSlotEntryCopy entry(menu->GetSlot(self->slot).entry);
    if (entry.IsUsed())
        fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f01f8), self);
    else
        fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f01f0), self);
}
