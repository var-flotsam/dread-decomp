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

extern unk_static_init::UnkEnumType g_unk_71729f01e8;

s32 fn_7100df71d4(UnkGameManager* manager, const CRntString& name);

// A main menu slot.
struct UnkMenuSlot_lb00d5c {
    bool marked;
    u8 pad_0x1[0x4f];
};

struct UnkMainMenu_lb00d5c {
    u8 pad_0x0[0xb0];
    UnkMenuSlot_lb00d5c slots[1];  // 0xb0
};

// The main menu's entry for save slot `slot` (0 to 2): four entries per slot, the second of them.
static inline u64 MenuSlotIndex(s8 slot) {
    u64 index = static_cast<u32>(slot);
    return index < 3 ? index * 4 + 1 : 1;
}

void fn_7100b00d5c(UnkDeleteSlotButton* self) {
    fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f01e8), self);
    CRntString name = fn_7100df703c(self->slot);
    if (fn_7100df71d4(g_unk_7101d47310, name) == 0) {
        if (auto* menu = static_cast<UnkMainMenu_lb00d5c*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU"))))
            menu->slots[MenuSlotIndex(self->slot)].marked = false;
    }
}
