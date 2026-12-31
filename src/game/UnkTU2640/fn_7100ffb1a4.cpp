// Unit 2640: moves the (index, entry) pair one iterator value holds or refers to into another, for an
// array of 0x18-byte entries that begin with a file-path id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

using base::global::CFilePathStrId;

// A file-path id with three words.
struct UnkTU2640PathEntry_lffb1a4 {
    CFilePathStrId path;
    u32 field_0x8[3];

    UnkTU2640PathEntry_lffb1a4& operator=(UnkTU2640PathEntry_lffb1a4&& other) = default;
};

using UnkTU2640PathIterValue_lffb1a4 = base::UnkIterValue<UnkTU2640PathEntry_lffb1a4, u32>;

UnkTU2640PathIterValue_lffb1a4* fn_7100ffb1a4(UnkTU2640PathIterValue_lffb1a4* self,
                                              UnkTU2640PathIterValue_lffb1a4* other) {
    if (other->state == 1) {
        self->Index() = other->value.index;
        self->Element() = static_cast<UnkTU2640PathEntry_lffb1a4&&>(other->value.element);
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        UnkTU2640PathEntry_lffb1a4& src = *other->ref.element;
        self->Element() = static_cast<UnkTU2640PathEntry_lffb1a4&&>(src);
    }
    return self;
}
