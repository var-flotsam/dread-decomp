// Unit 2742: writes a sized byte buffer (its size, then its bytes) into a property bag under a key that has no
// record yet: it goes to the end of the stream and a record of kind 'c' is appended.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "game/PropertyBag.h"
#include "game/UnkRecordLookup.h"
#include "types.h"

struct UnkSizedBytes_l1ae740 {
    u32 size;
    const void* data;  // 0x8
};

void fn_71011ae740(PropertyBag* bag, const u64& key, const UnkSizedBytes_l1ae740& bytes) {
    RecordIter end{bag->records.end()};
    if (FindKeyRecord(RecordIter{bag->records.begin()}, end, key) == end) {
        u64 position = fn_710007c1a4(&bag->stream);
        CRntFile_WriteElements(&bag->stream, &bytes.size, 1, sizeof(bytes.size));
        CRntFile_WriteElements(&bag->stream, bytes.data, bytes.size, 1);
        bag->records.PushBackCopy(PropertyRecord(position, key, 'c'));
    }
}
