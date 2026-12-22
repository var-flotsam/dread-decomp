// Unit 848 (CGooplotJumpAttack): writes a float into a property bag under a key that has no record yet: the
// value goes to the end of the stream and a record of kind 'f' is appended. Names and layouts are placeholders.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/UnkHashStream.h"
#include "game/PropertyBag.h"
#include "types.h"

struct UnkGooplotRecords_ovb0123;  // the caller's name for the bag

using RecordIter = UnkIter<PropertyRecord>;

// The record of the value written under `key`, or `end`.
static inline RecordIter FindKeyRecord(RecordIter begin, RecordIter end, const u64& key) {
    return std::find_if(begin, end, [&key](const PropertyRecord& r) { return r.key == key; });
}

void fn_7100595e28(UnkGooplotRecords_ovb0123* self, const u64* key, f32 value) {
    PropertyBag* bag = reinterpret_cast<PropertyBag*>(self);
    RecordIter end{bag->records.end()};
    if (FindKeyRecord(RecordIter{bag->records.begin()}, end, *key) == end) {
        u64 position = fn_710007c1a4(&bag->stream);
        CRntFile_WriteElements(&bag->stream, &value, sizeof(value), 1);
        bag->records.PushBackCopy(PropertyRecord(position, *key, 'f'));
    }
}
