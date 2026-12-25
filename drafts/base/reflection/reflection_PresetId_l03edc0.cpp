// Unit 2648: the string id of a preset: the file path after "/presets/", in lower case and with each '/'
// turned into '#'; the empty id when the type or path is empty or has no "/presets/".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "../../../src/game_aca57c/UnkBufferString.h"
#include "base/UnkResKey.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2648.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

using UnkPresetText_l03edc0 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// A preset text built from the first `length` characters of `text`.
struct UnkPresetPart_l03edc0 : UnkPresetText_l03edc0 {
    UnkPresetPart_l03edc0(const char* text, u32 length) {
        CRntString_AssignPrefix(Str(), text, length);
    }
};

// The text of a file-path id, counting the read.
static inline const CRntString* Text(const UnkResPathId& id) {
    ++id.data->reads;
    return &id.data->String();
}

static inline size_t TextLength(const char* text) {
    return strlen(text);
}

// A text in lower case.
static inline UnkPresetText_l03edc0 Lowered(const char* str) {
    char text[0x200];
    text[0] = 0;
    u32 length = static_cast<u32>(strlen(str));
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = str[i];
            if (static_cast<u32>(c - 'A') < 26)
                c += 0x20;
            text[i] = c;
        }
        text[length] = 0;
    }
    return UnkPresetText_l03edc0(text);
}

// A text with each '/' turned into '#'.
static inline UnkPresetText_l03edc0 WithHashes(const CRntString* str) {
    char text[0x200];
    u32 length = str->length;
    text[length] = 0;
    for (u32 i = 0; i < length; ++i) {
        if (str->data[i] == '/')
            text[i] = '#';
        else
            text[i] = str->data[i];
    }
    return UnkPresetText_l03edc0(text);
}

CStrId fn_710103edc0(const UnkResKey& key) {
    if (key.type.data == &g_string_pool->empty || key.path.data == &g_file_path_pool->empty)
        return g_empty_str_id;
    const CRntString* text = Text(key.path);
    UnkPresetText_l03edc0 path;
    CRntString_Assign(path.Str(), text);
    static const size_t s_prefix_length asm("g_unk_71729fc148") = TextLength("/presets/");
    s32 found = CRntString_Find(path.Str(), "/presets/", 0);
    if (found == 0)
        return g_empty_str_id;
    u32 start = found + static_cast<u32>(s_prefix_length);
    u32 length = path.Str()->length - start;
    return CStrId(
        *WithHashes(Lowered(UnkPresetPart_l03edc0(path.Str()->data + start, length).Str()->data).Str()).Str(), true);
}
