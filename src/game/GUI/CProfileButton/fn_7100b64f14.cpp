// GUI::CProfileButton's unit (tools/tu_map.py unit 1712): the button's press on the main menu. A used
// profile slot is loaded (fn_7100df78cc) when the button has a target (+0x2a4 not negative), then the
// button's state step runs (fn_7100af65b4); an empty slot is created and the main menu goes to its page 8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CChangeMenuStateButton.h"
#include "game/GUI/CMainMenu.h"
#include "game/UnkGameManager.h"
#include "game/UnkMainMenuSlots.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CRntString;
using base::reflection::ReflectedObject;

// As src/game/UnkTU2666/UnkTU2666_lua_ovb0157.cpp declares it.
void fn_7100df96c0(UnkGameManager* self, const CRntString& name);
// As src/game/GUI/CAmiiboButton/CAmiiboButton_Press_laf05d0.cpp declares them.
struct UnkObj_7100af65b4;

struct UnkProfileButton_lb64f14 {
    u8 pad_0x0[0x2a4];
    s32 target;  // 0x2a4
    s32 slot;    // 0x2a8
};

void fn_7100b64f14(UnkProfileButton_lb64f14* self) {
    auto* menu = static_cast<UnkMainMenuMode*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")));
    if (!menu)
        return;
    const UnkMenuSaveSlot& slot = menu->GetSlot(self->slot);
    CRntString name = fn_7100df703c(self->slot);
    if (slot.entry.bytes[0]) {
        if (self->target >= 0) {
            fn_7100df78cc(g_unk_7101d47310, name, false, false);
            CChangeMenuStateButton_SendNewStateIdxMessage(reinterpret_cast<UnkObj_7100af65b4*>(self));
        }
    } else {
        fn_7100df97b4(g_unk_7101d47310, name, true, false);
        fn_7100df96c0(g_unk_7101d47310, name);
        ReflectedObject* main = fn_7100e033a8(g_unk_7101d47310);
        if (main && !fn_710009d50c(main->refl_GetDynamicClass(), fn_7100b34230()))
            main = nullptr;
        fn_7100b35704(main, 8, true);
    }
}
