// GUI::IDisplayObjectTrack unit (tools/tu_map.py unit 1671): frees a vector of 0x38-byte entries
// whose string (base::global::CRntString, at +8) is destroyed out of line (shaped like
// fn_7100c9233c in src/clones/).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkClone.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "game/GUI/UnkStringTrack.h"
#include "types.h"

struct UnkTrackStringEntry_b46a3;
template <>
struct UnkCloneDtorTraits<UnkTrackStringEntry_b46a3> {
    static void destroy(char* p) { CRntString_Destroy(&reinterpret_cast<UnkStringKey_lb1a1d0*>(p)->value); }
};

using UnkTrackStringEntries_b46a3 = base::global::CRntVector<UnkCloneDtorElem<UnkTrackStringEntry_b46a3, 0x38>>;

void fn_7100b1b23c(UnkTrackStringEntries_b46a3* self) {
    self->Free();
}
