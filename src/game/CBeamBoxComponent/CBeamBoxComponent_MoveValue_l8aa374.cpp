// CBeamBoxComponent's unit (tools/tu_map.py unit 1355): moves the (index, entry) pair an iterator value holds
// or refers to into another, for an array of callback sets each with a string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/UnkTakenStrId_71008aa374.h"
#include "game/UnkMovedCallbackEntry.h"
#include "types.h"

struct UnkEntry_l8aa374 {
    UnkMovedCallbackSet set;
    UnkTakenStrId_71008aa374 id;
};

using UnkEntryValue_l8aa374 = base::UnkIterValue<UnkEntry_l8aa374, u32>;

UnkEntryValue_l8aa374* fn_71008aa374(UnkEntryValue_l8aa374* self, UnkEntryValue_l8aa374* other) {
    if (other->state == 1) {
        self->Index() = other->value.index;
        UnkEntry_l8aa374& src = other->value.element;
        UnkEntry_l8aa374& dst = self->Element();
        dst.set = static_cast<UnkMovedCallbackSet&&>(src.set);
        dst.id.Take(src.id);
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        UnkEntry_l8aa374& src = *other->ref.element;
        UnkEntry_l8aa374& dst = self->Element();
        dst.set = static_cast<UnkMovedCallbackSet&&>(src.set);
        dst.id.Take(src.id);
    }
    return self;
}
