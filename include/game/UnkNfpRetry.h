#pragma once

// The NFP worker's retrying calls (unit 36 of tools/tu_map.py): a call to the NFP library is tried again while the
// library answers that it is busy, 200 ms after each such answer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/nfp.h>
#include <nn/os.h>

#include "types.h"

// Whether an NFP call failed with one of the "busy" results.
static inline bool UnkNfpIsBusy(nn::Result result) {
    return (result.GetInnerValueForDebug() & 0x3ff1ff) == 0xb073;
}

static inline void UnkNfpPause() { nn::os::SleepThread(nn::TimeSpan::FromNanoSeconds(200000000)); }

// Call(tag), tried again up to `Retries` times while the library is busy. Returns the last result.
template <s32 Retries, class Tag, nn::Result (*Call)(const Tag*)>
static inline nn::Result UnkNfpRetrying(const Tag* tag) {
    nn::Result result = Call(tag);
    if (!UnkNfpIsBusy(result))
        return result;
    UnkNfpPause();
    if constexpr (Retries == 0)
        return result;
    else
        return UnkNfpRetrying<Retries - 1, Tag, Call>(tag);
}
