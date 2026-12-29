// CMinimapManager's unit: removes `key` from (fn_710002ffb4) or adds it to (fn_710002fd10) the key list
// at +0xd63d90 (game/UnkGuiRoot.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiRoot.h"
#include "game/UnkMinimapManagerView.h"

void fn_7100e8f9a0(char* self, bool remove, base::global::CStrId* key) {
    auto* manager = reinterpret_cast<UnkMinimapManager_e9336c*>(self);
    UnkGuiKeyList* list = reinterpret_cast<UnkGuiKeyList*>(manager->closing_timer);
    if (remove)
        fn_710002ffb4(list, key);
    else
        fn_710002fd10(list, key);
}
