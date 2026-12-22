// build-flags: debug-info
// CCubeMapComponent's unit: replace the specular or the diffuse texture by the one a path names and hand it to
// that texture's render object. Names and layouts are placeholders.
#include "base/UnkResKey.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCubeMapLoader.h"
#include "reflected/base/res/CRes.h"
#include "types.h"

using base::core::CAsset;
using base::global::CFilePathStrId;

// Points `ref` at `res`, counting the new reference and releasing the old one.
static inline void SetRes_l79fca8(UnkResRef& ref, CAsset* res) {
    if (ref.ptr != res) {
        if (res)
            ++res->ref_count;
        CAsset* old = ref.ptr;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        ref.ptr = res;
    }
}

// Makes `ref` hold what `other` holds.
static inline void Assign_l79fca8(UnkResRef& ref, const UnkResRef& other) {
    SetRes_l79fca8(ref, other.ptr);
}

// The resource if it is a base::res::CRes, else null.
static inline CAsset* AsRes_l79fca8(CAsset* asset) {
    return asset && fn_710009d50c(&base::reflection::ClassOf(asset), base::res::CRes::refl_GetClass()) ? asset
                                                                                                     : nullptr;
}

// Hands the texture to the render object, which is told of the change when there is one.
static inline void SetTexture_l79fca8(UnkResHolder2* render, CAsset* texture) {
    SetRes_l79fca8(render->first, texture);
    if (texture) {
        UnkResHolderNotified* notified = render->Notified();
        SetRes_l79fca8(render->second, texture);
        notified->vf_0x90();
    }
}

// Each lets go of the texture, then loads the one the path names (none for the empty path).
void fn_710079fca8(UnkCubeMapLoader_l7a0428* self, const CFilePathStrId& path) {
    if (CAsset* old = self->specular.ptr) {
        if (--old->ref_count == 0)
            fn_710001737c(old);
        self->specular.ptr = nullptr;
    }
    if (path.data != &g_file_path_pool->empty) {
        UnkResRegistry* registry = g_unk_7101d472f8;
        UnkResKey key(g_unk_716e4540f8.name, path);
        Assign_l79fca8(self->specular, fn_71000ead80(registry, &key, 0x14, nullptr));
    }
    SetTexture_l79fca8(self->specularRender, AsRes_l79fca8(self->Specular()));
}

void fn_71007a0068(UnkCubeMapLoader_l7a0428* self, const CFilePathStrId& path) {
    if (CAsset* old = self->diffuse.ptr) {
        if (--old->ref_count == 0)
            fn_710001737c(old);
        self->diffuse.ptr = nullptr;
    }
    if (path.data != &g_file_path_pool->empty) {
        UnkResRegistry* registry = g_unk_7101d472f8;
        UnkResKey key(g_unk_716e4540f8.name, path);
        Assign_l79fca8(self->diffuse, fn_71000ead80(registry, &key, 0x14, nullptr));
    }
    SetTexture_l79fca8(self->diffuseRender, AsRes_l79fca8(self->Diffuse()));
}
