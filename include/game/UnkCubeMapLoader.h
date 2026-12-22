#pragma once
// CCubeMapComponent's unit (1207): the object that loads a cube map's two textures. Names and layouts are
// placeholders.
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "types.h"

struct UnkCubeMapResource_l7a0428 {
    u8 pad_0x0[0x10];
    base::global::CRntString name;  // 0x10
    u8 pad_0x40[0x4];
    u32 use_count;  // 0x44
};
static_assert(__builtin_offsetof(UnkCubeMapResource_l7a0428, use_count) == 0x44, "layout");

struct UnkCubeMapLoader_l7a0428 {
    u8 pad_0x0[0x50];
    UnkResHolder2* specularRender;  // 0x50
    UnkResRef specular;             // 0x58
    UnkResHolder2* diffuseRender;   // 0x60
    UnkResRef diffuse;              // 0x68
    u8 pad_0x70[0x18];
    UnkCubeMapResource_l7a0428* resource;  // 0x88

    // Read through a member function, as the original reads each after its render object.
    base::core::CAsset* Specular() const { return specular.ptr; }
    base::core::CAsset* Diffuse() const { return diffuse.ptr; }
};
static_assert(__builtin_offsetof(UnkCubeMapLoader_l7a0428, resource) == 0x88, "layout");

// Replace the diffuse and the specular texture by the one the path names.
void fn_71007a0068(UnkCubeMapLoader_l7a0428* self, const base::global::CFilePathStrId& path);
void fn_710079fca8(UnkCubeMapLoader_l7a0428* self, const base::global::CFilePathStrId& path);
