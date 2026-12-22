// Unit 2742: writes a sized byte buffer (its size, then its bytes) into a property bag under a key that has no
// record yet: it goes to the end of the stream and a record of kind 'c' is appended. Names and layouts are
// placeholders.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/UnkHashStream.h"
#include "game/PropertyBag.h"
#include "types.h"

using RecordIter = UnkIter<PropertyRecord>;

struct UnkSizedBytes_l1ae740 {
    u32 size;
    const void* data;  // 0x8
};

// The record of the value written under `key`, or `end`.
static inline RecordIter FindKeyRecord(RecordIter begin, RecordIter end, const u64& key) {
    return std::find_if(begin, end, [&key](const PropertyRecord& r) { return r.key == key; });
}

void fn_71011ae740(PropertyBag* bag, const u64& key, const UnkSizedBytes_l1ae740& bytes) {
    RecordIter end{bag->records.end()};
    if (FindKeyRecord(RecordIter{bag->records.begin()}, end, key) == end) {
        u64 position = fn_710007c1a4(&bag->stream);
        CRntFile_WriteElements(&bag->stream, &bytes.size, 1, sizeof(bytes.size));
        CRntFile_WriteElements(&bag->stream, bytes.data, bytes.size, 1);
        bag->records.PushBackCopy(PropertyRecord(position, key, 'c'));
    }
}
