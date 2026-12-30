#pragma once

// Types shared by the port's nn:: declarations: the result code and the time span. Everything
// under port/runtime/include/nn/ is written for the port from the game's own uses (src/) and
// the imported symbol names recorded in data/functions/; nothing comes from lib/nnsdk.

#include "types.h"

namespace nn {

// A status code as the SDK's functions return it: zero is success. The port raises its own
// failures with a value no SDK module uses, so a caller that prints one can tell them apart.
struct Result {
    u32 value;

    constexpr bool IsSuccess() const { return value == 0; }
    constexpr bool IsFailure() const { return value != 0; }
    constexpr u32 GetInnerValueForDebug() const { return value; }
};

constexpr Result ResultSuccess() { return Result{0}; }
// A status code from its number, as the SDK headers spell it.
namespace result::detail {
constexpr Result ConstructResult(u32 value) { return Result{value}; }
}  // namespace result::detail
// The service exists on the console and is not implemented by the port yet.
constexpr Result ResultNotPorted() { return Result{0xffffffffu}; }

// A signed duration in nanoseconds. The game reads the member directly
// (src/game_s1/fn_7100080c40.cpp), so it is a plain field, not an accessor. The one conversion
// helpers src/ names are FromNanoSeconds (src/base/snd/CSoundSystemATK.cpp) and FromMilliSeconds
// (src/game/media/UnkPlayer329/); the struct stays an aggregate.
struct TimeSpan {
    s64 nanoseconds;

    static constexpr TimeSpan FromNanoSeconds(s64 ns) { return TimeSpan{ns}; }
    static constexpr TimeSpan FromMilliSeconds(s64 ms) { return TimeSpan{ms * 1000 * 1000}; }
};
static_assert(sizeof(TimeSpan) == 8, "a time span is one 64-bit word in the game's objects");

}  // namespace nn
