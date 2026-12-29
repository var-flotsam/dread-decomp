// UnkTU2604: move-assignment of a string id followed by five values: destroys the old id, then moves the
// other's over (the other is left with the empty id).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkReleasedStrId.h"
#include "types.h"

struct UnkIdFiveValues {
    UnkReleasedStrId id;
    struct Values {
        u32 v[5];
    };

    Values values;

    UnkIdFiveValues(UnkIdFiveValues&& other) : id(static_cast<UnkReleasedStrId&&>(other.id)), values(other.values) {}
};

UnkIdFiveValues* fn_7100f90c50(UnkIdFiveValues* self, UnkIdFiveValues* other) {
    if (self != other) {
        self->~UnkIdFiveValues();
        new (self) UnkIdFiveValues(static_cast<UnkIdFiveValues&&>(*other));
    }
    return self;
}
