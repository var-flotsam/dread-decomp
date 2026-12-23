// CHecathonPlanktonFXComponent (tools/tu_map.py unit 1271): resets the effect. Every point of the ten
// emitters gets a render instance of the emitter's model at the origin, then the flags at +0x1288, the
// four fade times and the layer toggle are set to their defaults. Names and layouts are placeholders.
#include <new>

#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkPlanktonFX_l808234.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "types.h"

// FixedVector::At as this function has it, with a 64-bit index.
template <class T, u32 N>
static inline T& AtIndex(base::FixedVector<T, N>& vector, u64 i) {
    if (i >= vector.count) {
        for (u64 j = vector.count; j <= i; ++j)
            new (&vector.items()[j]) T();
        vector.count = i + 1;
    }
    return vector.items()[i];
}

// The three flags at +0x1288 (on, strip on, +0x128a), set together.
struct UnkStripFlags_l80d024 {
    bool field_0x0;
    bool stripActive;
    bool field_0x2;
};

void fn_710080d024(UnkPlanktonFX_l808234* self) {
    UnkStripFlags_l80d024& flags = reinterpret_cast<UnkStripFlags_l80d024&>(self->field_0x1288);
    for (u64 i = 0; i < 10; ++i) {
        for (u64 j = 0; j < 17; ++j) {
            const base::math::Vector3& zero = reinterpret_cast<const base::math::Vector3&>(g_unk_710164779c);
            base::math::Matrix44 m = fn_71000791a8(zero, zero, zero);
            fn_7100219dd0(g_unk_7101d47300, reinterpret_cast<u64>(AtIndex(self->emitters, i).model), &m, 0, 1,
                          &AtIndex(AtIndex(self->emitters, i).points, j).handle, 0);
        }
    }
    flags = {true, false, false};
    self->fadeInTime = 0.1f;
    self->fadeOutTime = 0.1f;
    self->fadeInTimer = 0.1f;
    self->fadeOutTimer = 0.1f;
    self->toggle = 0;
}
