// Unit 36 (the NFP worker): creates the tag's application area, retrying up to five times while the
// call reports that the tag is not ready, with a pause after each failure. Names and layouts are placeholders.
#include <nn/nfp.h>
#include <nn/os.h>

#include "types.h"

namespace nn::nfp {
struct ApplicationAreaCreateInfo {
    u32 appId;
    u32 size;
    const void* initialData;
};
// The game's build takes the handle by value.
u64 CreateApplicationArea(DeviceHandle handle, const ApplicationAreaCreateInfo& info);
}  // namespace nn::nfp

struct UnkAreaRequest {
    nn::nfp::DeviceHandle handle;
    u32 appId;
    const void* initialData;
    u32 size;
};

static inline u64 CreateArea(const UnkAreaRequest* request) {
    nn::nfp::ApplicationAreaCreateInfo info;
    info.appId = request->appId;
    info.initialData = request->initialData;
    info.size = request->size;
    return nn::nfp::CreateApplicationArea(request->handle, info);
}

static inline void Pause() { nn::os::SleepThread(nn::TimeSpan::FromNanoSeconds(200000000)); }

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
u64 fn_710002c660(UnkAreaRequest* request) {
    u64 result = CreateArea(request);
    if ((result & 0x3ff1ff) == 0xb073) {
        Pause();
        result = CreateArea(request);
        if ((result & 0x3ff1ff) == 0xb073) {
            Pause();
            result = CreateArea(request);
            if ((result & 0x3ff1ff) == 0xb073) {
                Pause();
                result = CreateArea(request);
                if ((result & 0x3ff1ff) == 0xb073) {
                    Pause();
                    result = CreateArea(request);
                    if ((result & 0x3ff1ff) == 0xb073)
                        Pause();
                }
            }
        }
    }
    return result & 0xffffffff;
}
