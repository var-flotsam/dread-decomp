// CMultiModelUpdaterComponent unit (unit 1426 of tools/tu_map.py): a destructor of a resource
// reference (base/UnkStrIdPathPair.h's base::core::CAssetLink), fn_7100938dec: the counted resource is
// dropped, then the file-path id and the string id are released. The same as the end of
// fn_7100026f70 (src/base/UnkUnit32/UnkUnit32_Release.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "types.h"

void fn_7100938dec(base::core::CAssetLink* self) {
    if (base::core::CAsset* r = self->resource) {
        if (--r->ref_count == 0)
            fn_710001737c(r);
    }
    self->ids.path.~CFilePathStrId();
    self->ids.id.~CStrId();
}
