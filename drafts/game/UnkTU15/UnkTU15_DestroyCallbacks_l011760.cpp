// UnkTU15: static destructor, destroys a global array of two std::function curve callbacks, last first.
// Names and layouts are placeholders.
#include <functional>

#include "types.h"

using UnkCurveCallback = std::function<f32(const f32&, const f32&, const f32&)>;

__attribute__((visibility("hidden"))) extern UnkCurveCallback g_unk_7101d4d0f0[2];

void fn_7100011760() {
    UnkCurveCallback* it = &g_unk_7101d4d0f0[2];
    do {
        --it;
        it->~function();
    } while (it != &g_unk_7101d4d0f0[0]);
}
