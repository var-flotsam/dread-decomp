// CCubeMapComponent's unit (tools/tu_map.py unit 1207): sets the texture of the second render object (+0x60):
// releases the texture held at +0x68, loads the one the path names (none for the empty path), and hands it,
// if it is a base::res::CRes, to the render object, which is told of the change.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::FilePathStrIdBase;
using base::reflection::CType;
using base::reflection::ReflectedObject;

struct UnkCubeMapLoader_l7a0428;

struct UnkCubeMapComponent_l7a0068 {
    u8 pad_0x0[0x60];
    UnkResHolder2* render;  // 0x60
    UnkResRef texture;      // 0x68
};

// Points `ref` at `res`, counting the new reference and releasing the old one.
static inline void SetRes_l7a0068(UnkResRef& ref, base::core::CAsset* res) {
    if (ref.ptr != res) {
        if (res)
            ++res->ref_count;
        base::core::CAsset* old = ref.ptr;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        ref.ptr = res;
    }
}

// The resource if it is a base::res::CRes, else null.
static inline base::core::CAsset* AsRes_l7a0068(base::core::CAsset* res) {
    ReflectedObject* obj = reinterpret_cast<ReflectedObject*>(res);
    return res && fn_710009d50c(obj->refl_GetDynamicClass(), reinterpret_cast<const CType*>(fn_71000e8a5c())) ? res : nullptr;
}

// Hands the texture to the render object, which is told of the change when there is one.
static inline void SetTexture_l7a0068(UnkResHolder2* render, base::core::CAsset* texture) {
    SetRes_l7a0068(render->first, texture);
    if (texture) {
        UnkResHolderNotified* notified = render->Notified();
        SetRes_l7a0068(render->second, texture);
        notified->vf_0x90();
    }
}

void fn_71007a0068(UnkCubeMapLoader_l7a0428* loader, const FilePathStrIdBase* path_id) {
    UnkCubeMapComponent_l7a0068* self = reinterpret_cast<UnkCubeMapComponent_l7a0068*>(loader);
    const CFilePathStrId& path = static_cast<const CFilePathStrId&>(*path_id);
    if (base::core::CAsset* old = self->texture.ptr) {
        if (--old->ref_count == 0)
            fn_710001737c(old);
        self->texture.ptr = nullptr;
    }
    if (path.data != &g_file_path_pool->empty) {
        UnkResRegistry* registry = g_unk_7101d472f8;
        UnkResKey key(g_unk_716e4540f8.name, path);
        UnkResRef loaded = fn_71000ead80(registry, &key, 0x14, nullptr);
        SetRes_l7a0068(self->texture, loaded.ptr);
    }
    SetTexture_l7a0068(self->render, AsRes_l7a0068(self->texture.ptr));
}
