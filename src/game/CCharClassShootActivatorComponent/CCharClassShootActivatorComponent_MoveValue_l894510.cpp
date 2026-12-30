// CCharClassShootActivatorComponent unit: moves the (index, entry) pair an iterator value holds or
// refers to into another, for an array of callback sets each with a string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/UnkTakenStrId_71008aa374.h"
#include "game/UnkMovedCallbackEntry.h"
#include "types.h"

struct UnkEntry_l894510 {
    UnkMovedCallbackSet set;
    UnkTakenStrId_71008aa374 id;
};

using UnkEntryValue_l894510 = base::UnkIterValue<UnkEntry_l894510, u32>;

UnkEntryValue_l894510* fn_7100894510(UnkEntryValue_l894510* self, UnkEntryValue_l894510* other) {
    if (other->state == 1) {
        self->Index() = other->value.index;
        UnkEntry_l894510& src = other->value.element;
        UnkEntry_l894510& dst = self->Element();
        dst.set = static_cast<UnkMovedCallbackSet&&>(src.set);
        dst.id.Take(src.id);
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        UnkEntry_l894510& src = *other->ref.element;
        UnkEntry_l894510& dst = self->Element();
        dst.set = static_cast<UnkMovedCallbackSet&&>(src.set);
        dst.id.Take(src.id);
    }
    return self;
}
