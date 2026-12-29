// Unit 2648: the value kept in a string-id map under the given id's text in lower case, added when there is
// none: a new one is built, moved into the map and given the id (fn_710103fc88).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkTunableLine.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2647.h"
#include "types.h"

using base::global::CStrId;

void fn_710103693c(void* value, UnkNoArg);

// The 0x5d0-byte value: built, moved and destroyed out of line; a string id at 0x58.
struct UnkValue_l03fc88 {
    u8 pad_0x0[0x58];
    base::global::StringPoolEntry* name;  // 0x58, a string id
    u8 pad_0x60[0x570];

    UnkValue_l03fc88() { fn_710103693c(this, UnkNoArg()); }
    UnkValue_l03fc88(UnkValue_l03fc88&& other) { fn_7101036fb8(this, &other); }
    ~UnkValue_l03fc88() { fn_7101036e34(this); }

    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(sizeof(UnkValue_l03fc88) == 0x5d0);

using UnkMap_l03fc88 = base::global::CRntDictionary<CStrId, UnkValue_l03fc88>;

// `text` with A-Z turned into a-z.
inline UnkTunableLine LowerCase_l03fc88(const char* text) {
    char lower[0x100];
    lower[0] = 0;
    u32 length = __builtin_strlen(text);
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = text[i];
            lower[i] = (u8)(c - 'A') < 26 ? c + 0x20 : c;
        }
        lower[length] = 0;
    }
    return UnkTunableLine(lower);
}

UnkValue_l03fc88& fn_710103fc88(UnkMap_l03fc88* map, const CStrId& key) {
    CStrId id(*LowerCase_l03fc88(key.Text()).Str(), true);
    if (map->Find(id))
        return map->FindNode(id)->value;
    UnkValue_l03fc88& value = map->Insert(id, UnkValue_l03fc88())->value;
    value.Name() = key;
    return value;
}
