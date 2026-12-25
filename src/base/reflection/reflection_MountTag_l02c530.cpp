// Unit 36 of tools/tu_map.py (the NFP worker): mounts the tag's ROM area, trying up to five times while the NFP
// library answers that it is busy and waiting 200 ms after each such answer. Returns the last result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/nfp.h>

#include "game/UnkNfpRetry.h"
#include "types.h"

struct UnkUnit36Tag {
    const nn::nfp::DeviceHandle* handle;
};

static inline nn::Result Mount(const UnkUnit36Tag* tag) {
    return nn::nfp::Mount(*tag->handle, nn::nfp::ModelType_Amiibo, nn::nfp::MountTarget_Rom);
}

nn::Result fn_710002c530(UnkUnit36Tag* self) {
    return UnkNfpRetrying<4, UnkUnit36Tag, Mount>(self);
}
