// Unit 25 of tools/tu_map.py: the registry lookup of src/base/UnkUnit25/UnkRegistryMake_b48.cpp,
// but when the key is not registered the pair is built from a path made of the key's path up to
// its first '.', then '.', the key's id, '.' and a global id (fn_710008d88c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkIdPathPair.h"
#include "base/UnkStrIdPathPair.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "game/UnkTU25.h"
#include "game/UnkTU27.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;

struct UnkRegistry_7100d92158;

struct UnkExtKey_ovb0274;  // a UnkIdPathPair

struct UnkPathPairTemp_b45a1;

struct UnkExtPair_ovb0274 {
    void* id;
    void* path;
    UnkExtPair_ovb0274() { fn_710008d2a0(reinterpret_cast<UnkPathPairTemp_b45a1*>(this)); }
    UnkExtPair_ovb0274(const void* tag, const CFilePathStrId& p) {
        fn_710008d88c(reinterpret_cast<UnkStrIdPathPair*>(this), tag, &p);
    }
    UnkExtPair_ovb0274(const UnkExtPair_ovb0274& o);
};

struct UnkExtFactoryEntry_ovb0274 {
    u8 pad_0x0[0x38];
    void* context;  // 0x38
    UnkExtPair_ovb0274 (*make)(void* context, const UnkExtKey_ovb0274* key);  // 0x40
};

struct UnkFactoryEntry;
struct UnkRegistryKey;

// The text of an id's pooled data (a CRntString at +0x10) with its use count (+0x44) raised.
template <class Id>
static inline const CRntString* IdText(const Id& id) {
    ++id.data->reads;
    return &id.data->String();
}

UnkExtPair_ovb0274 fn_710001a0ac(const UnkExtKey_ovb0274* key) {
    UnkExtFactoryEntry_ovb0274* e = reinterpret_cast<UnkExtFactoryEntry_ovb0274*>(
        fn_7100020320(g_unk_7101d4bbc0, reinterpret_cast<const UnkRegistryKey*>(key)));
    if (!e)
        return UnkExtPair_ovb0274();
    const auto* pair = reinterpret_cast<const UnkIdPathPair*>(key);
    IdText(pair->path);
    const auto* stemData = pair->path.data;
    IdText(pair->path);
    s32 dot = CRntString_FindChar(&pair->path.data->String(), '.', 0);
    if (dot == -1)
        dot = stemData->string.length;
    const char* stemChars = stemData->string.data;
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> text;
    CRntString_AssignPrefix(text.Str(), stemChars, dot);
    CRntString_AppendChar(text.Str(), '.');
    CRntString_Append(text.Str(), IdText(pair->id));
    CRntString_AppendChar(text.Str(), '.');
    CRntString_Append(text.Str(), IdText(g_unk_7101d4e590));
    UnkPathId_ovb0109 path(*text.Str());
    return UnkExtPair_ovb0274(g_unk_7101d4e570, path.id);
}
