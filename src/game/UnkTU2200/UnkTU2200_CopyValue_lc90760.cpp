// Unit 2200: copies a value into the entry stored under a key in a keyed array (keys in one array, 0x18-byte values in
// another): its two ids and word are copy-assigned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "game/UnkStrIdPair_b239.h"
#include "types.h"

struct UnkKeyedValues_lc90760;
struct UnkValue_lc90760;

void fn_7100c90760(UnkKeyedValues_lc90760* self_, const u64* key, const UnkValue_lc90760* value_) {
    auto* self = reinterpret_cast<base::global::CRntSmallDictionary<u64, UnkStrIdPair_b239>*>(self_);
    auto* value = reinterpret_cast<const UnkStrIdPair_b239*>(value_);
    UnkStrIdPair_b239* it = self->Find(*key);
    if (it != self->End()) {
        it->first = value->first;
        it->second = value->second;
        it->value = value->value;
    }
}
