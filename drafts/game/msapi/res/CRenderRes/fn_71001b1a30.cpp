#include "types.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/core/AssetName.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU112.h"
#include "base/UnkPooledStrId.h"
#include "base/UnkTunableLine.h"

using base::global::CRntString;
using base::global::UnkStringData;

struct UnkKey_l01a39c;

extern base::global::CStrId g_unk_716e554388 __attribute__((visibility("hidden")));

// A file-path id built from a string out of line (fn_710001a270), released as CFilePathStrId is.
struct UnkRenderResPathId_71001b1a30 : base::global::UnkFilePathStrIdBase {
    explicit UnkRenderResPathId_71001b1a30(const CRntString& str) { fn_710001a270(this, str, true); }
    ~UnkRenderResPathId_71001b1a30() {
        if (base::global::UnkStringPool* pool = g_unk_7101d47200) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_unk_7101d47200;
                }
            }
            data = &pool->empty;
        }
    }
};

// The id and path pair, returned in memory; built, copied and destroyed out of line.
struct Unk0_71001b1a30 {
    UnkStringData* field_0x0;  // 0x0
    UnkStringData* field_0x8;  // 0x8

    Unk0_71001b1a30(const void* id, const UnkRenderResPathId_71001b1a30& path) {
        fn_710008d88c(reinterpret_cast<UnkStrIdPathPair*>(this), id, &path);
    }
    Unk0_71001b1a30(const Unk0_71001b1a30& other) {
        fn_710008d830(reinterpret_cast<UnkStrIdPathPair*>(this), reinterpret_cast<const UnkStrIdPathPair*>(&other));
    }
    ~Unk0_71001b1a30() { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(this)); }
};

Unk0_71001b1a30 fn_710001a39c(const UnkKey_l01a39c* key);

Unk0_71001b1a30 fn_71001b1a30(const base::core::AssetName* key) {
    Unk0_71001b1a30 found = fn_710001a39c(reinterpret_cast<const UnkKey_l01a39c*>(key));
    ++key->path.data->reads;
    if (key->path.data != &g_unk_7101d47200->empty && CRntString_Contains(&key->path.data->String(), "/nx/")) {
        // A path under /nx/ is looked for one directory up.
        UnkTunableLine text("../nx/");
        UnkStringData* path = found.field_0x8;
        ++path->reads;
        CRntString_Append(text.Str(), &path->String());
        UnkRenderResPathId_71001b1a30 file(*text.Str());
        return Unk0_71001b1a30(&g_unk_716e554388, file);
    }
    return found;
}
