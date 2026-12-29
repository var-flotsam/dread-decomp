// Unit 2648: erases the entry of a string-id map whose key is the given id's text in lower case; returns
// whether there was one (fn_710103ffdc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/UnkTU2648.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;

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

// A string id built from a string (fn_7100000850), released as CStrId is.
struct UnkKeyId_l03ffdc {
    StringPoolEntry* data;

    explicit UnkKeyId_l03ffdc(const CRntString& str) {
        CStrId_ConstructFromRntString(reinterpret_cast<base::global::StrIdBase*>(this), str, true);
    }
    ~UnkKeyId_l03ffdc() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

bool fn_710103ffdc(UnkIdMap_l03ffdc* self, const CStrId& key) {
    UnkKeyId_l03ffdc id(*LowerCase_l03ffdc(key.Text()).Str());
    bool erased = false;
    if (reinterpret_cast<const UnkMap_l03ffdc*>(self)->FindNode(reinterpret_cast<const CStrId&>(id))) {
        fn_710103f804(reinterpret_cast<UnkIdMap_l03f804*>(self), reinterpret_cast<const CStrId*>(&id));
        erased = true;
    }
    return erased;
}
