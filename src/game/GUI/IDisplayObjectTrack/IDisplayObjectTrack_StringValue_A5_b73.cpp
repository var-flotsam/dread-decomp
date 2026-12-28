// GUI::IDisplayObjectTrack unit (tools/tu_map.py, unit 1671): gets a track's text value as a string
// (fn_7100b1a1d0) and hands it, with the track's key (+0x28), to `out` (fn_7100b1a340).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/UnkStringTrack.h"
#include "types.h"

using base::global::CRntString;

struct UnkTrackOut_A5_b73;

void fn_7100b1a340(UnkTrackOut_A5_b73* out, const u64* key, const char* text);

void fn_7100b1a0c0(UnkStringTrack_lb1a1d0* self, s32 time, bool flag, UnkTrackOut_A5_b73* out) {
    u64 key = self->key;
    CRntString text = fn_7100b1a1d0(self, time, flag);
    fn_7100b1a340(out, &key, text.data ? text.data : "");
}
