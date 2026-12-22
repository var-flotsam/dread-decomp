// Unit 1207 (CCubeMapComponent): from the resource's path without its extension, builds the paths of the
// "diffusehdr.bctex" and "specularhdr.bctex" textures and hands each to a loader. Names and layouts are
// placeholders.
#include "base/UnkTunableLine.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkCubeMapLoader.h"
#include "game/UnkTU57.h"
#include "types.h"

#include <string.h>

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::FilePathStrIdBase;
using base::global::StringPool;

// A file-path id that can be emptied and built again.
struct UnkPathSlot_l7a0428 {
    FilePathStrIdBase id;

    void Build(const CRntString& str) { fn_710001a270(&id, str, true); }
    void Reset() {
        if (StringPool* pool = g_file_path_pool) {
            if (id.data && id.data != &pool->empty) {
                --id.data->ref_count;
                if (id.data->ref_count == 0) {
                    StringPool_Release(pool, id.data);
                    pool = g_file_path_pool;
                }
            }
            id.data = &pool->empty;
        }
    }
};

// The resource's path up to its last '.', counting the reads.
static inline UnkTunableLine PathStem(UnkCubeMapLoader_l7a0428* self) {
    ++self->resource->use_count;
    UnkCubeMapResource_l7a0428* res = self->resource;
    ++res->use_count;
    s32 dot = CRntString_FindLastChar(&self->resource->name, '.', -1);
    if (dot == -1)
        dot = res->name.length;
    return UnkTunableLine(res->name.data, dot);
}

void fn_71007a0428(UnkCubeMapLoader_l7a0428* self) {
    UnkTunableLine diffuse = PathStem(self);
    char diffuse_suffix[] = "diffusehdr.bctex";
    CRntString_AppendChars(diffuse.Str(), diffuse_suffix, strlen(diffuse_suffix));

    UnkTunableLine specular = PathStem(self);
    char specular_suffix[] = "specularhdr.bctex";
    CRntString_AppendChars(specular.Str(), specular_suffix, strlen(specular_suffix));

    UnkPathSlot_l7a0428 path;
    path.Build(*diffuse.Str());
    fn_71007a0068(self, static_cast<const CFilePathStrId&>(path.id));
    path.Reset();
    path.Build(*specular.Str());
    fn_710079fca8(self, static_cast<const CFilePathStrId&>(path.id));
    path.Reset();
}
