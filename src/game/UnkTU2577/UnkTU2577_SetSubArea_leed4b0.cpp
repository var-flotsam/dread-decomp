// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100eed4b0 looks a sub-area up by its name's key and
// hands it with the mask and both flags to fn_7100eed550.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CStrId.h"
#include "game/UnkMask.h"
#include "game/UnkStrIdKeyEqual.h"
#include "game/UnkSubArea.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CStrId;

void fn_7100eed4b0(void* manager, const CStrId* id, UnkMask mask, bool enable, bool instant) {
    UnkSubAreaMgr_b190* self = static_cast<UnkSubAreaMgr_b190*>(manager);
    UnkIter<UnkSubArea> first = {self->field_0x860.data};
    UnkIter<UnkSubArea> last = {self->field_0x860.data + self->field_0x860.count};
    // The sub-area with the name's key.
    UnkIter<UnkSubArea> found = std::find_if(first, last, UnkStrIdKeyEqual{id});
    if (found != last)
        fn_7100eed550(manager, found.p, UnkMask(mask.bits), enable, instant);
}
