// msapi::res::CRenderRes's unit (tools/tu_map.py unit 238): resolves a key's pair; a key path under /nx/ is
// replaced by the resolved path prefixed with "../nx/". Names and layouts are placeholders.
#include "base/UnkPooledStrId.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkTunableLine.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CRntString;
using base::global::FilePathStrIdBase;
using base::global::StringPool;
using base::global::StringPoolEntry;

// The tag the built path is paired with.
extern char g_unk_716e554388[] __attribute__((visibility("hidden")));

// The string of an id, counting the read.
template <class Id>
inline const CRntString& IdString(const Id& id) {
    ++id.data->reads;
    return id.data->String();
}

struct UnkKey_l01a39c {
    base::UnkPooledString id;
    FilePathStrIdBase path;  // 0x8
};

// A file-path id built from a string (fn_710001a270).
struct UnkBuiltPath_l01a39c : FilePathStrIdBase {
    explicit UnkBuiltPath_l01a39c(const CRntString& str) { fn_710001a270(this, str, true); }
    ~UnkBuiltPath_l01a39c() {
        if (StringPool* pool = g_file_path_pool) {
            StringPoolEntry* d = data;
            if (d && d != &pool->empty) {
                if (--d->ref_count == 0) {
                    StringPool_Release(pool, d);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

struct UnkPair_l01a39c {
    StringPoolEntry* id;    // 0x0
    FilePathStrIdBase path;  // 0x8

    UnkPair_l01a39c(const void* tag, const FilePathStrIdBase& file) {
        fn_710008d88c(reinterpret_cast<UnkStrIdPathPair*>(this), tag, &file);
    }
    explicit UnkPair_l01a39c(const UnkStrIdPathPair& ids) {
        fn_710008d830(reinterpret_cast<UnkStrIdPathPair*>(this), &ids);
    }
    UnkPair_l01a39c(const UnkPair_l01a39c& other) : UnkPair_l01a39c(other.Ids()) {}
    ~UnkPair_l01a39c() { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(this)); }

    // The two ids as the pair type the out-of-line functions take.
    const UnkStrIdPathPair& Ids() const { return reinterpret_cast<const UnkStrIdPathPair&>(*this); }
};

UnkPair_l01a39c fn_710001a39c(const UnkKey_l01a39c* key);

UnkPair_l01a39c fn_71001b1a30(const UnkKey_l01a39c* key) {
    UnkPair_l01a39c resolved = fn_710001a39c(key);
    const UnkStrIdPathPair& ids = resolved.Ids();
    const CRntString& source = IdString(key->path);
    if (key->path.data != &g_file_path_pool->empty && CRntString_Contains(&source, "/nx/")) {
        UnkTunableLine text("../nx/");
        CRntString_Append(text.Str(), &IdString(ids.path));
        return UnkPair_l01a39c(g_unk_716e554388, UnkBuiltPath_l01a39c(*text.Str()));
    }
    return UnkPair_l01a39c(ids);
}
