// base::reflection's unit (tools/tu_map.py, unit 2610): builds the lower-case file-path id
// "subarea_<a>_<b>[_<c>]" from three named ids (fn_7100fa6ad0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/UnkPathId_lfa6ad0.h"
#include "base/UnkTunableLine.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;

struct UnkNamedId_lfa6ad0 {
    base::global::StringPoolEntry* data;

    // Counts a use and gives the text.
    const CRntString* Text() const {
        ++data->reads;
        return &data->string;
    }
};
inline bool operator!=(const UnkNamedId_lfa6ad0& a, const UnkNamedId_lfa6ad0& b) { return a.data != b.data; }

// Copies `src` into `dst` with A-Z turned into a-z.
static inline void CopyLower_lfa6ad0(char* dst, const char* src) {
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

// The first argument register carries nothing: the caller fn_7100fa6954 leaves x0 unloaded.
UnkPathId_lfa6ad0 fn_7100fa6ad0(UnkNoArg, const UnkNamedId_lfa6ad0* area, const UnkNamedId_lfa6ad0* first,
                                const UnkNamedId_lfa6ad0* second) {
    char lower[0x100];  // declared first: it sits above both strings in the frame
    UnkTunableLine text("SubArea_");
    CRntString_Append(text.Str(), area->Text());
    CRntString_AppendCString(text.Str(), "_");
    CRntString_Append(text.Str(), first->Text());
    if (*first != reinterpret_cast<UnkNamedId_lfa6ad0&>(GameManagerIdTable().field_0x11a8)) {
        CRntString_AppendCString(text.Str(), "_");
        CRntString_Append(text.Str(), second->Text());
    }

    CopyLower_lfa6ad0(lower, text.Str()->data);
    UnkTunableLine lowered(lower);
    return UnkPathId_lfa6ad0(*lowered.Str());
}
