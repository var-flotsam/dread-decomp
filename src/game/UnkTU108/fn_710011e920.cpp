// Unit 108: move assignment of a reflected iterator value (index and a 0x48-byte element) whose
// element, a polygon, takes over the other one's vertices.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "types.h"

// A polygon: its vertex array, then the cached length, flags, bounds and winding state.
struct UnkPolygon_l11e920 {
    base::global::CRntVector<base::math::Vector3> vertices;
    f32 field_0x28;
    bool closed;  // 0x2c
    bool dirty;   // 0x2d
    u8 pad_0x2e[2];
    f32 min_x;  // 0x30
    f32 min_y;  // 0x34
    f32 max_x;  // 0x38
    f32 max_y;  // 0x3c
    u32 state;  // 0x40

    UnkPolygon_l11e920& operator=(UnkPolygon_l11e920&& other) {
        field_0x28 = other.field_0x28;
        closed = other.closed;
        dirty = true;
        vertices = static_cast<base::global::CRntVector<base::math::Vector3>&&>(other.vertices);
        state = other.state;
        return *this;
    }
};
static_assert(sizeof(UnkPolygon_l11e920) == 0x48, "UnkPolygon_l11e920 layout");

using UnkValue_l11e920 = base::UnkIterValue<UnkPolygon_l11e920, u32>;

UnkValue_l11e920* fn_710011e920(UnkValue_l11e920* self, UnkValue_l11e920* other) {
    if (other->state == 1) {
        self->Index() = other->value.index;
        self->Element() = static_cast<UnkPolygon_l11e920&&>(other->value.element);
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        self->Element() = static_cast<UnkPolygon_l11e920&&>(*other->ref.element);
    }
    return self;
}
