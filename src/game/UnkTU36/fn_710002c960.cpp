// Unit 36 of tools/tu_map.py (the NFP worker): restores the tag's data, trying up to five times while the NFP
// library answers that it is busy and waiting 200 ms after each such answer. Returns the last result.
// Inferred names, layouts and comments are unchecked unless marked.
#include <nn/nfp.h>

#include "game/UnkNfpRetry.h"
#include "types.h"

struct UnkUnit36Tag {
    const nn::nfp::DeviceHandle* handle;
};

static inline nn::Result Restore(const UnkUnit36Tag* tag) {
    return nn::nfp::Restore(*tag->handle);
}

nn::Result fn_710002c960(UnkUnit36Tag* self) {
    return UnkNfpRetrying<4, UnkUnit36Tag, Restore>(self);
}
