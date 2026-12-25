// CSpawnPointComponent's unit: looks a string property up by key in a property bag and reads it into a string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

// The record of the value whose name hashes to `key`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l12bce8(PropertyBag& bag, u64 key) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

bool fn_710112bce8(PropertyBag* bag, const CStrId& name, CStrId* out, bool) {
    PropertyRecord* record = FindRecord_l12bce8(*bag, name.data->Key());
    if (record == &bag->records.data[bag->records.count] || record->kind != 's')
        return false;
    CRntFile_Seek(&bag->stream, record->position, 0);
    char text[0x100];
    fn_710007ca94(&bag->stream, text);
    CStrId id(text, true);
    out->ReleaseAndTake(id);
    return true;
}
