// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/UnkTU0.h"
#include "types.h"

void fn_7100df81fc(u32 code, u32 value) {
    switch (code) {
    case 2:
        fn_7100000790("msemenu_start.OnSaveDataInitialized", g_empty_text);
        break;
    default:
        fn_7100000790("SaveGame.InvalidDeviceSelected", "i", value);
        break;
    case 3:
        fn_7100000790("SaveGame.OnOverridePermissionNeeded", g_empty_text);
        break;
    case 4:
        fn_7100000790("SaveGame.OnNoDeviceSelected", g_empty_text);
        break;
    case 5:
        fn_7100000790("SaveGame.NotEnoughSpaceDeviceSelected", "i", value);
        break;
    }
}
