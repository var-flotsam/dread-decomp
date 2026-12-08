// Unit 2726 (gui/scripts/msemenu_ingame.lua): flips the menu's flag at +0x50, hands the new value
// to the game manager (fn_7100e03570), refreshes the menu and returns the flag.
// Names and layouts are placeholders.
#include "game/UnkGameManager.h"
#include "types.h"

struct UnkIngameMenu2726 {
    u8 pad_0x0[0x50];
    u8 field_0x50;
};

void fn_7100e03570(UnkGameManager* manager, bool enabled);
void fn_7101188a08(UnkIngameMenu2726* self);

u8 fn_710118977c(UnkIngameMenu2726* self) {
    u8 enabled = self->field_0x50 ^ 1;
    self->field_0x50 = enabled;
    fn_7100e03570(g_unk_7101d47310, static_cast<u8>(enabled & 0xff));
    fn_7101188a08(self);
    return self->field_0x50;
}
