// Unit 25: the conversion of a string id to an asset id (base::core::AssetID): the asset id takes a copy of
// the string id and a copy of the global empty path (unless it is the pair itself).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/AssetID.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPool;

// The path of the pair, whose move is CStrId's (StrIdBase::MoveFrom) on the file-path pool.
struct UnkAssetPath_l01f1c8 : CFilePathStrId {
    explicit UnkAssetPath_l01f1c8(const CFilePathStrId& other) : CFilePathStrId(other) {}

    void MoveFrom(UnkAssetPath_l01f1c8& other) {
        StringPool* pool = g_file_path_pool;
        if (pool && data && data != &pool->empty) {
            --data->ref_count;
            if (data->ref_count == 0) {
                StringPool_Release(pool, data);
                pool = g_file_path_pool;
            }
        }
        data = other.data;
        other.data = &pool->empty;
    }
};

struct UnkAssetPair_l01f1c8 {
    CStrId id;
    UnkAssetPath_l01f1c8 path;

    explicit UnkAssetPair_l01f1c8(const CStrId& name) : id(name), path(CFilePathStrId::Empty()) {}
};
static_assert(sizeof(UnkAssetPair_l01f1c8) == sizeof(base::core::AssetID), "asset id layout");

void* fn_710001f1c8(void* dst, const void* src) {
    if (dst != src) {
        UnkAssetPair_l01f1c8* self = static_cast<UnkAssetPair_l01f1c8*>(dst);
        UnkAssetPair_l01f1c8 taken(*static_cast<const CStrId*>(src));
        self->id.ReleaseAndTake(taken.id);
        self->path.MoveFrom(taken.path);
    }
    return dst;
}
