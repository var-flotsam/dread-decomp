// Unit 36 of tools/tu_map.py (the NFP worker): creates the tag's application area, trying up to five times while the
// NFP library answers that it is busy and waiting 200 ms after each such answer. Returns the last result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/nfp.h>

#include "game/UnkNfpRetry.h"
#include "types.h"

namespace nn::nfp {
struct ApplicationAreaCreateInfo {
    u32 appId;
    u32 size;
    const void* initialData;
};
nn::Result CreateApplicationArea(const DeviceHandle& handle, const ApplicationAreaCreateInfo& info);
}  // namespace nn::nfp

struct UnkAreaRequest {
    const nn::nfp::DeviceHandle* handle;
    u32 appId;
    const void* initialData;
    u32 size;
};

static inline nn::Result CreateArea(const UnkAreaRequest* request) {
    nn::nfp::ApplicationAreaCreateInfo info;
    info.appId = request->appId;
    info.initialData = request->initialData;
    info.size = request->size;
    return nn::nfp::CreateApplicationArea(*request->handle, info);
}

nn::Result fn_710002c660(UnkAreaRequest* request) {
    return UnkNfpRetrying<4, UnkAreaRequest, CreateArea>(request);
}
