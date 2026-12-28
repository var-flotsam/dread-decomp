// Unit 1207 (CCubeMapComponent): from the resource's path without its extension, builds the paths of the
// "diffusehdr.bctex" and "specularhdr.bctex" textures and hands each to a loader.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "types.h"

#include <string.h>

using base::global::CRntString;
using base::global::FilePathStrIdBase;
using base::global::StringPool;

struct UnkCubeMapResource_l7a0428 {
    u8 pad_0x0[0x10];
    CRntString name;  // 0x10
    u8 pad_0x40[0x4];
    u32 use_count;  // 0x44
};
static_assert(__builtin_offsetof(UnkCubeMapResource_l7a0428, use_count) == 0x44, "layout");

struct UnkCubeMapLoader_l7a0428 {
    u8 pad_0x0[0x88];
    UnkCubeMapResource_l7a0428* resource;  // 0x88
};

void fn_71007a0068(UnkCubeMapLoader_l7a0428* self, const FilePathStrIdBase* path);
void fn_710079fca8(UnkCubeMapLoader_l7a0428* self, const FilePathStrIdBase* path);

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
    CRntString_AppendText(diffuse.Str(), diffuse_suffix, strlen(diffuse_suffix));

    UnkTunableLine specular = PathStem(self);
    char specular_suffix[] = "specularhdr.bctex";
    CRntString_AppendText(specular.Str(), specular_suffix, strlen(specular_suffix));

    UnkPathSlot_l7a0428 path;
    path.Build(*diffuse.Str());
    fn_71007a0068(self, &path.id);
    path.Reset();
    path.Build(*specular.Str());
    fn_710079fca8(self, &path.id);
    path.Reset();
}
