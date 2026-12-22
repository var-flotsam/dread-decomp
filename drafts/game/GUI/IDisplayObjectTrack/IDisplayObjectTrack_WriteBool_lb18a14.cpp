// GUI::IDisplayObjectTrack's unit: writes a bool for a key into a record file, at the key's recorded
// position or at a new one with a new record of type 'b'. Names and layouts are placeholders.
#include "game/PropertyBag.h"
#include "types.h"

// The record of the value written under `key`, or the end.
static inline PropertyRecord* FindTrackRecord(PropertyBag* bag, const u64& key) {
    PropertyRecord* it = bag->records.begin();
    PropertyRecord* end = bag->records.end();
    for (; it != end; ++it)
        if (it->key == key)
            break;
    return it;
}

void fn_7100b18a14(PropertyBag* bag, const u64& key, bool value) {
    PropertyRecord* it = FindTrackRecord(bag, key);
    u64 position = fn_710007c1a4(&bag->stream);
    if (it == bag->records.data + bag->records.count)
        bag->records.PushBackCopy(PropertyRecord(position, key, 'b'));
    else
        position = it->position;
    CRntFile_Seek(&bag->stream, position, 0);
    CRntFile_WriteElements(&bag->stream, &value, sizeof(value), 1);
}
