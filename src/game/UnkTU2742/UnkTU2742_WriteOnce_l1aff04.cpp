// Unit 2742: writes a 4D vector into a property bag under a key that has no record yet: the value
// goes to the end of the stream and a record of kind 'w' is appended.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "base/math/CVector4D.h"
#include "game/PropertyBag.h"
#include "game/UnkRecordLookup.h"
#include "types.h"

void fn_71011aff04(PropertyBag* bag, const u64& key, const base::math::CVector4D& value) {
    RecordIter end{bag->records.end()};
    if (FindKeyRecord(RecordIter{bag->records.begin()}, end, key) == end) {
        u64 position = fn_710007c1a4(&bag->stream);
        CRntFile_WriteElements(&bag->stream, &value, sizeof(value), 1);
        bag->records.PushBackCopy(PropertyRecord(position, key, 'w'));
    }
}
