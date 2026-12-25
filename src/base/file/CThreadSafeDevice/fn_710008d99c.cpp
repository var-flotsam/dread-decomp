// CThreadSafeDevice (unit 68): splits a file-path id "device:path" into the device's string id and
// the path after the colon; a path without a colon has no device, and the empty path gives two
// empty ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "../../../game_aca57c/UnkBufferString.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/file/IDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

namespace {

// The path's text, counting the read (StrIdBase::Text, on a file-path id).
inline const char* Chars(const CFilePathStrId& id) {
    ++id.data->reads;
    return id.data->string.data ? id.data->string.data : g_empty_text;
}

using UnkString200_l08d99c = UnkBufferString<0x200, g_unk_7101a1a5a8>;

// A counted part of a string, on 0x200 bytes of inline storage.
struct UnkPart200_l08d99c : UnkString200_l08d99c {
    UnkPart200_l08d99c(const char* str, u32 length) {
        CRntString_AssignPrefix(Str(), str, length);
    }
};

// A string id built from a string's text, out of line (fn_7100000850), moved out of.
struct UnkTextStrId_l08d99c {
    StringPoolEntry* data;

    explicit UnkTextStrId_l08d99c(const CRntString& text) {
        CStrId_ConstructFromRntString(reinterpret_cast<base::global::StrIdBase*>(this), text, true);
    }
    ~UnkTextStrId_l08d99c() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = &pool->empty;
        }
    }
};

// Releases `id` (leaving the pool's empty string), then takes `other`'s string, leaving `other` empty.
template <StringPool*& Pool, class Id, class Other>
inline void ReleaseAndTake(Id* id, Other&& other) {
    if (StringPool* pool = Pool) {
        if (id->data && id->data != &pool->empty) {
            --id->data->ref_count;
            if (id->data->ref_count == 0) {
                StringPool_Release(pool, id->data);
                pool = Pool;
            }
        }
        id->data = &pool->empty;
    }
    id->data = other.data;
    other.data = &Pool->empty;
}

}  // namespace

// Splits `path` at its device colon into the device id and the file path. It returns true on every
// path; the callers ignore the result.
bool fn_710008d99c(const CFilePathStrId* path, CStrId* id, CFilePathStrId* file) {
    if (path->data == &g_file_path_pool->empty) {
        *id = g_unk_7101d592c8;
        *file = g_empty_file_path_id;
        return true;
    }
    const char* colon = strchr(Chars(*path), ':');
    if (!colon) {
        *id = g_unk_7101d592c8;
        *file = *path;
        return true;
    }
    UnkString200_l08d99c full(Chars(*path));
    u32 length = colon - Chars(*path);
    if (length == u32(-1))  // no length: the whole string
        length = full.Str()->length;
    const char* text = full.Str()->data;
    UnkPart200_l08d99c device(text, length);
    ReleaseAndTake<g_string_pool>(id, UnkTextStrId_l08d99c(*device.Str()));
    ReleaseAndTake<g_file_path_pool>(file, CFilePathStrId(colon + 1, true));
    return true;
}
