// base::tunable::CTunable's unit: the record named `name` in the array, or null when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/tunable/UnkTunableRecords.h"
#include "types.h"

using base::global::CStrId;

UnkTunableRecord* fn_7100133380(UnkTunableRecords* self, const CStrId* name) {
    UnkTunableRecordIter it = self->Find(*name);
    return it == self->end() ? nullptr : it.record;
}
