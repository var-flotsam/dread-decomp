// Unit 2626: builds the lower-case file-path id of a sound stream: "streams/localization/", then the
// current language's code (language 7 when fn_710119c9fc says so) or "common", then "/", the stream's
// name, and ".wav" unless the name has it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkPathId_lfa6ad0.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

static inline UnkLanguage* Language() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return language;
}

// Copies `src` into `dst` with A-Z turned into a-z.
static inline void CopyLower(char* dst, const char* src) {
    dst[0] = 0;
    u32 length = static_cast<u32>(__builtin_strlen(src));
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = src[i];
            if (static_cast<u32>(c - 'A') < 26)
                c += 0x20;
            dst[i] = c;
        }
        dst[length] = 0;
    }
}

// The text of a string id, counting the read.
static inline const CRntString* Text(const CStrId& id) {
    ++id.data->reads;
    return &id.data->String();
}

struct UnkStream_lfcd380 {
    CStrId name;
};

UnkPathId_lfa6ad0 fn_7100fcd380(UnkStream_lfcd380* self, bool localized) {
    char lower[0x100];  // declared first: it sits above both strings in the frame
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> path("streams/localization/");
    if (localized) {
        s32 language = fn_710119c9fc(Language()) ? 7 : fn_710119c9f4(Language());
        Language();
        CopyLower(lower, fn_710119bdac(language));
        UnkBufferString<0x100, g_inline_string_256_allocator_vtable> code(lower);
        CRntString_Append(path.Str(), code.Str());
    } else {
        CRntString_AppendCString(path.Str(), "common");
    }
    CRntString_AppendCString(path.Str(), "/");
    CopyLower(lower, Text(self->name)->data);
    {
        UnkBufferString<0x100, g_inline_string_256_allocator_vtable> name(lower);
        CRntString_Append(path.Str(), name.Str());
    }
    if (!CRntString_Contains(Text(self->name), ".wav"))
        CRntString_AppendCString(path.Str(), ".wav");
    return UnkPathId_lfa6ad0(*path.Str());
}
