// base::tunable::CTunable's unit: removes the record named `name` from the array, when there is one.
// Returns whether there was.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/tunable/UnkTunableRecords.h"
#include "types.h"

using base::global::CStrId;

UnkTunableRecordIter fn_7100133568(UnkTunableRecords* self, UnkTunableRecordIter it);

bool fn_7100133464(UnkTunableRecords* self, const CStrId* name) {
    UnkTunableRecordIter it = self->Find(*name);
    if (it == self->end())
        return false;
    fn_7100133568(self, it);
    return true;
}
