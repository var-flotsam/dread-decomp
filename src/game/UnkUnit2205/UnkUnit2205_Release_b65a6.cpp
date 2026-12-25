// Unit 2205: drops the reference to the counted resource at +0x18 (base/core/CAsset.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"

struct UnkUnit2205_b65a6 {
    u8 pad_0x0[0x18];
    base::core::CAsset* resource;
};

void fn_7100c95a68(UnkUnit2205_b65a6* self) {
    if (base::core::CAsset* r = self->resource)
        if (--r->ref_count == 0)
            fn_710001737c(r);
}
