#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace nn {
namespace audio {

struct AudioOut {
    u8 storage[0x168];
};

}  // namespace audio
}  // namespace nn
