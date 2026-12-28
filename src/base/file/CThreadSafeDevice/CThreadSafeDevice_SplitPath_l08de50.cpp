// CThreadSafeDevice (unit 68): splits a file-path id "device:dir/name.ext" into the directory (a file-path id,
// without its last slash), the name and the extension (string ids); each output may be null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_aca57c/UnkBufferString.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

namespace {

// A path's text, counting the read.
inline const CRntString& PathString(const CFilePathStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// A counted part of a string, on 0x200 bytes of inline storage.
struct UnkPart200_l08de50 : UnkBufferString<0x200, g_unk_7101a1a5a8> {
    UnkPart200_l08de50(const char* str, u32 length) { CRntString_AssignPrefix(Str(), str, length); }
    UnkPart200_l08de50(const CRntString& text, u32 start, u32 length)
        : UnkPart200_l08de50(text.data + start, length) {}
};

// A file-path id built from a string's text, out of line (fn_710001a270), or shared with another.
struct UnkTextPath_l08de50 : base::global::FilePathStrIdBase {
    explicit UnkTextPath_l08de50(const CRntString& text) { fn_710001a270(this, text, true); }
    explicit UnkTextPath_l08de50(const CFilePathStrId& other) : FilePathStrIdBase(other) {
        if (&g_file_path_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkTextPath_l08de50() {
        if (StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }

    const CFilePathStrId& Id() const { return static_cast<const CFilePathStrId&>(static_cast<const FilePathStrIdBase&>(*this)); }
};

}  // namespace

bool fn_710008de50(const CFilePathStrId* path, CFilePathStrId* dir, CStrId* name, CStrId* ext) {
    const CRntString& text = PathString(*path);
    s32 colon = CRntString_FindChar(&text, ':', 0);
    s32 slash = CRntString_FindLastChar(&text, '/', -1);
    s32 dot = CRntString_FindLastChar(&text, '.', -1);
    if (dir) {
        u32 start = colon + 1;
        *dir = (slash >= 0 ? UnkTextPath_l08de50(*UnkPart200_l08de50(text.data + start, slash - colon).Str())
                           : UnkTextPath_l08de50(CFilePathStrId::Empty()))
                   .Id();
    }
    if (ext) {
        *ext = static_cast<const CStrId&>(
            dot >= 0 ? CStrId(*UnkPart200_l08de50(text, dot + 1, text.length - (dot + 1)).Str(), true)
                     : CStrId(CStrId::Empty()));
    }
    if (name) {
        u32 start = slash + 1;
        s32 end = dot == -1 ? s32(text.length) : dot;
        u32 length = end - start;
        name->ReleaseAndTake(CStrId(*UnkPart200_l08de50(text.data + start, length).Str(), true));
    }
    return true;
}
