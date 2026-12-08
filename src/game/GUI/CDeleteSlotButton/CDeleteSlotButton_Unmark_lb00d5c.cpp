// GUI::CDeleteSlotButton's unit (tools/tu_map.py unit 1664): plays the button's sound and, unless the game
// manager reports the slot's profile, clears the main menu's mark for the button's slot.
// Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkDeleteSlotButton.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CRntString;

using unk_static_init::UnkEnumType;

extern UnkEnumType g_unk_71729f01e8;

s32 fn_7100df71d4(UnkGameManager* manager, const CRntString& name);

// One of the main menu's entries.
struct UnkMenuEntry_lb00d5c {
    bool marked;
    u8 pad_0x1[0x4f];
};

struct UnkMainMenu_lb00d5c {
    u8 pad_0x0[0xb0];
    UnkMenuEntry_lb00d5c entries[12];  // 0xb0: four per save slot

    // The second entry of a save slot's four; out-of-range slots fall back to the first slot.
    UnkMenuEntry_lb00d5c& Mark(u32 slot) { return entries[slot < 3 ? static_cast<u64>(slot) * 4 + 1 : 1]; }
};

void fn_7100b00d5c(UnkDeleteSlotButton* self) {
    fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f01e8), self);
    CRntString name = fn_7100df703c(self->slot);
    if (fn_7100df71d4(g_unk_7101d47310, name) == 0) {
        if (auto* menu = static_cast<UnkMainMenu_lb00d5c*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU"))))
            menu->Mark(static_cast<s8>(self->slot)).marked = false;
    }
}
