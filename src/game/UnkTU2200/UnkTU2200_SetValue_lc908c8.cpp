// Unit 2200: sets the value stored under a key in a keyed array (keys in one array, 0x18-byte values in
// another): the value's two ids are moved in, its word copied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "game/UnkStrIdPair_b239.h"
#include "types.h"

struct UnkKeyedValues_lc908c8;
struct UnkValue_lc908c8;

void fn_7100c908c8(UnkKeyedValues_lc908c8* self_, const u64* key, UnkValue_lc908c8* value_) {
    auto* self = reinterpret_cast<base::global::CRntSmallDictionary<u64, UnkStrIdPair_b239>*>(self_);
    auto* value = reinterpret_cast<UnkStrIdPair_b239*>(value_);
    UnkStrIdPair_b239* it = self->Find(*key);
    if (it != self->End()) {
        it->first.ReleaseAndTake(value->first);
        it->second.ReleaseAndTake(value->second);
        it->value = value->value;
    }
}
