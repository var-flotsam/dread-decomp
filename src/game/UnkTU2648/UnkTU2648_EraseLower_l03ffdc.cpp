// Unit 2648: erases the entry of a string-id map whose key is the given id's text in lower case; returns
// whether there was one (fn_710103ffdc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBuiltId.h"
#include "game/UnkTU2648.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkIdMap_l03f804;
struct UnkIdNode_l03f804;

// The value a node holds (0x5d0 bytes).
struct UnkEntry_l03ffdc {
    u8 unk_0x0[0x5d0];
};
using UnkMap_l03ffdc = base::global::CRntDictionary<CStrId, UnkEntry_l03ffdc>;
static_assert(__builtin_offsetof(UnkMap_l03ffdc::TNode, bucket_next) == 0x5e8, "chain");

struct UnkIdMap_l03ffdc;

// `text` with A-Z turned into a-z.
inline UnkTunableLine LowerCase_l03ffdc(const char* text) {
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

bool fn_710103ffdc(UnkIdMap_l03ffdc* self, const CStrId& key) {
    UnkBuiltId id(*LowerCase_l03ffdc(key.Text()).Str());
    bool erased = false;
    if (reinterpret_cast<const UnkMap_l03ffdc*>(self)->FindNode(id.id)) {
        fn_710103f804(reinterpret_cast<UnkIdMap_l03f804*>(self), &id.id);
        erased = true;
    }
    return erased;
}
