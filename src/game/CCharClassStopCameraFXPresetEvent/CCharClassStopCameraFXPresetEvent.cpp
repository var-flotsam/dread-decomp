// CCharClassStopCameraFXPresetEvent (unit 2302 of tools/tu_map.py): when the event names a preset (the string id
// at +0x10 is not the empty string), hands it to the game manager's fn_7100e03a78.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkStopCameraFXPresetEvent {
    u8 pad_0x0[0x10];
    base::global::StringPoolEntry* preset;
};

void CCharClassStopCameraFXPresetEvent_ForwardPresetToManagerIfSet(UnkStopCameraFXPresetEvent* self) {
    if (self->preset != &g_string_pool->empty)
        fn_7100e03a78(g_unk_7101d47310, &self->preset);
}
