// Unit 2726 (gui/scripts/msemenu_ingame.lua): flips the menu's flag at +0x50, ducks the game's sound to
// match (fn_7100e03570), refreshes the menu and returns the flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "types.h"

struct UnkGameManager_le03570;
void fn_7100e03570(UnkGameManager_le03570* self, bool duck);

struct UnkIngameMenu_l18977c {
    u8 pad_0x0[0x50];
    bool field_0x50;

    void Toggle() { field_0x50 = !field_0x50; }
};
void fn_7101188a08(UnkIngameMenu_l18977c* self);

bool fn_710118977c(UnkIngameMenu_l18977c* self) {
    self->Toggle();
    fn_7100e03570(reinterpret_cast<UnkGameManager_le03570*>(g_unk_7101d47310), self->field_0x50);
    fn_7101188a08(self);
    return self->field_0x50;
}
