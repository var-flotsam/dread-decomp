#pragma once

// CCubeMapComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1207,
// 0x710079d3ac-0x71007a11ec). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "types.h"

namespace base::global {
struct FilePathStrIdBase;
struct StringPoolEntry;
}  // namespace base::global

struct UnkCubeMapLoader_l7a0428 {
    u8 pad_0x0[0x50];
    UnkResHolder2* field_0x50;  // the specular texture's render object
    UnkResRef field_0x58;       // the specular texture
    UnkResHolder2* field_0x60;  // the diffuse texture's render object
    UnkResRef field_0x68;       // the diffuse texture
    u8 pad_0x70[0x18];
    base::global::StringPoolEntry* resource;  // 0x88

    base::core::CAsset* Texture0x58() const { return field_0x58.ptr; }
    base::core::CAsset* Texture0x68() const { return field_0x68.ptr; }
};
static_assert(__builtin_offsetof(UnkCubeMapLoader_l7a0428, resource) == 0x88, "layout");

void fn_710079fca8(UnkCubeMapLoader_l7a0428* self, const base::global::FilePathStrIdBase* path);
void fn_71007a0068(UnkCubeMapLoader_l7a0428* self, const base::global::FilePathStrIdBase* path);

struct UnkLight_la7d13c;
void fn_710079fc24(UnkLight_la7d13c* light, bool flag, f32 a, f32 b);
