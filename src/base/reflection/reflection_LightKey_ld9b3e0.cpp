// Unit 2528: the file path id for a path's name: the name lower-cased, with backslashes made slashes and then
// slashes made '#', its extension (from the last '.') and anything up to the last ':' dropped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2528.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;

using UnkPathName_ld9b3e0 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// Copies `src` lower-cased (ASCII) into `dst`.
static inline void ToLower(char* dst, const char* src) {
    dst[0] = '\0';
    u32 length = __builtin_strlen(src);
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = src[i];
            dst[i] = (u8)(c - 'A') < 26 ? c + ('a' - 'A') : c;
        }
        dst[length] = '\0';
    }
}

// Copies `src` into `dst` with every `from` made `to`.
static inline void ReplaceChar(char* dst, const CRntString& src, char from, char to) {
    u32 length = src.length;
    dst[length] = '\0';
    for (u32 i = 0; i < length; ++i) {
        const char c = src.data[i];
        char& out = dst[i];
        out = c == from ? to : c;
    }
}

static inline UnkPathName_ld9b3e0 Lowered(const char* text) {
    char buffer[0x200];
    ToLower(buffer, text);
    return UnkPathName_ld9b3e0(buffer);
}

static inline UnkPathName_ld9b3e0 Replaced(const UnkPathName_ld9b3e0& name, char from, char to) {
    char buffer[0x200];
    ReplaceChar(buffer, *name.Str(), from, to);
    return UnkPathName_ld9b3e0(buffer);
}

// The first `length` characters of `text`.
static inline UnkPathName_ld9b3e0 Prefix(const char* text, u32 length) {
    UnkPathName_ld9b3e0 part;
    CRntString_AssignPrefix(part.Str(), text, length);
    return part;
}

CFilePathStrId fn_7100d9b3e0(const UnkPathId_ovb0109& path) {
    ++path.id.data->reads;
    UnkPathName_ld9b3e0 name = Replaced(Replaced(Lowered(path.id.data->string.data), '\\', '/'), '/', '#');
    // The name's text, as each cut leaves it.
    char* const& text = name.Str()->data;
    const s32 dot = CRntString_FindLastChar(name.Str(), '.', -1);
    if (dot > 0)
        CRntString_Assign(name.Str(), Prefix(text, dot).Str());
    const s32 colon = CRntString_FindLastChar(name.Str(), ':', -1);
    if (colon > 0) {
        const u32 start = colon + 1;
        const u32 length = name.Str()->length - start;
        CRntString_Assign(name.Str(), Prefix(text + start, length).Str());
    }
    return CFilePathStrId(text ? text : g_empty_text, true);
}
