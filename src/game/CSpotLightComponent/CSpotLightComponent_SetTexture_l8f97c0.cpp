// build-flags: debug-info
// CSpotLightComponent unit: sets the light's texture from a path (none for the empty path) and hands
// it, when it is a render resource, to the light at +0x58.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::core::CAsset;
using base::global::CFilePathStrId;

struct UnkSpotLight_l8f97c0 {
    u8 pad_0x0[0x138];
    void* field_0x138;
};

struct UnkSpotLightComponent_l8f97c0 {
    u8 pad_0x0[0x58];
    UnkSpotLight_l8f97c0* light;  // 0x58
    UnkResRef texture;            // 0x60

    CAsset* Texture() const { return texture.ptr; }
};

void fn_71001bdde8(void* target, CAsset* texture);

static inline void Assign(UnkResRef* self, const UnkResRef& other) {
    base::core::CAsset* p = other.ptr;
    if (self->ptr != p) {
        if (p)
            ++p->ref_count;
        base::core::CAsset* old = self->ptr;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        self->ptr = p;
    }
}

// Whether the asset is a render resource.
static inline bool IsRenderRes(CAsset* asset) {
    return fn_710009d50c(asset->refl_GetDynamicClass(), fn_71001b122c());
}

void fn_71008f97c0(UnkSpotLightComponent_l8f97c0* self, const CFilePathStrId& path) {
    if (CAsset* old = self->texture.ptr) {
        if (--old->ref_count == 0)
            fn_710001737c(old);
        self->texture.ptr = nullptr;
    }
    if (path.data != &g_file_path_pool->empty) {
        UnkResRegistry* registry = g_unk_7101d472f8;
        UnkResKey key(g_unk_716e4540f8.name, path);
        UnkResKey found = fn_71000ea448(registry, &key, nullptr);
        if (found.type.data != &g_string_pool->empty && found.path.data != &g_file_path_pool->empty)
            Assign(&self->texture, fn_71000ead80(registry, &found, 0x14, nullptr));
    }
    UnkSpotLight_l8f97c0* light = self->light;
    CAsset* texture = self->Texture();
    CAsset* render = texture && IsRenderRes(texture) ? texture : nullptr;
    fn_71001bdde8(light->field_0x138, render);
}
