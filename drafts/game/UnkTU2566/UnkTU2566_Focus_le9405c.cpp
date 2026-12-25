// UnkTU2566 (the minimap's unit): moves the minimap's focus towards a target point: straight to it while the
// bounds are empty, else eased between two clamps of where the camera shows it, then snapped to a grid of 10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkTU2566.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

void fn_7100e94a6c(UnkMinimapOwner* self);

struct UnkMinimapCamera_le9405c {
    u8 pad_0x0[0x20];
    UnkXformNode node;  // 0x20
};

struct UnkFocusVec2_le9405c {
    f32 x;
    f32 y;

    UnkFocusVec2_le9405c() {}
    UnkFocusVec2_le9405c(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkFocusVec2_le9405c(const UnkFocusVec2_le9405c& other) : x(other.x), y(other.y) {}
    UnkFocusVec2_le9405c& operator=(const UnkFocusVec2_le9405c& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
    UnkFocusVec2_le9405c& operator+=(const UnkFocusVec2_le9405c& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    UnkFocusVec2_le9405c& operator-=(const UnkFocusVec2_le9405c& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }
    UnkFocusVec2_le9405c& operator*=(f32 scale) {
        x *= scale;
        y *= scale;
        return *this;
    }
    UnkFocusVec2_le9405c operator+(const UnkFocusVec2_le9405c& other) const {
        return UnkFocusVec2_le9405c(*this) += other;
    }
    UnkFocusVec2_le9405c operator-(const UnkFocusVec2_le9405c& other) const {
        return UnkFocusVec2_le9405c(*this) -= other;
    }
    UnkFocusVec2_le9405c operator*(f32 scale) const { return UnkFocusVec2_le9405c(*this) *= scale; }
};

static inline f32 Clamp(f32 value, f32 low, f32 high) {
    return value <= low ? low : (value >= high ? high : value);
}

struct UnkFocusBounds_le9405c {
    UnkFocusVec2_le9405c min;
    UnkFocusVec2_le9405c max;

    bool IsValid() const { return max.x >= min.x && max.y >= min.y; }
    UnkFocusBounds_le9405c Grown(f32 margin) const {
        const UnkFocusVec2_le9405c border(margin, margin);
        return {min - border, max + border};
    }
    UnkFocusVec2_le9405c Clamped(const UnkFocusVec2_le9405c& point) const {
        return {Clamp(point.x, min.x, max.x), Clamp(point.y, min.y, max.y)};
    }
};

struct UnkMinimapState_le9405c {
    UnkFocusBounds_le9405c bounds;  // where the focus may move
    UnkFocusVec2_le9405c pos;       // 0x10: the focus
    u8 pad_0x18[0x1f0];
    UnkMinimapCamera_le9405c* camera;  // 0x208
};

// This function's own view of the owner.
struct UnkMinimapOwner {
    u8 pad_0x0[0xbc];
    f32 field_0xbc;
    u8 pad_0xc0[0x4];
    f32 field_0xc4;
    u8 pad_0xc8[0xd63d40 - 0xc8];
    UnkMinimapState_le9405c state;  // 0xd63d40
};
static_assert(__builtin_offsetof(UnkMinimapOwner, state) == 0xd63d40, "layout");

// The nearest point of a grid of 10.
static inline UnkFocusVec2_le9405c Snapped(UnkFocusVec2_le9405c point) {
    return {__builtin_roundf(point.x * 0.1f) * 10.0f, __builtin_roundf(point.y * 0.1f) * 10.0f};
}

void fn_7100e9405c(UnkMinimapOwner* self, const void* v) {
    const UnkFocusVec2_le9405c& target = *static_cast<const UnkFocusVec2_le9405c*>(v);
    UnkMinimapState_le9405c& state = self->state;
    fn_7100e94a6c(self);
    if (!state.bounds.IsValid()) {
        state.pos = target;
    } else {
        base::math::Vector3 world = fn_7100206154(&state.camera->node);
        UnkFocusVec2_le9405c shown;
        fn_710007b430(reinterpret_cast<CVector2D*>(&shown), reinterpret_cast<const CVector3D*>(&world));
        const UnkFocusVec2_le9405c offset = shown - state.pos;
        const UnkFocusVec2_le9405c wanted = offset + target;
        const UnkFocusBounds_le9405c outer = state.bounds.Grown(900.0f);
        const UnkFocusVec2_le9405c from = outer.Clamped(wanted) - offset;
        const UnkFocusBounds_le9405c inner = outer.Grown(-450.0f);
        const UnkFocusVec2_le9405c to = inner.Clamped(wanted) - offset;
        const f32 t = self->field_0xbc / self->field_0xc4 * 0.3f;
        state.pos = to * t + from * (1.0f - t);
    }
    state.pos = Snapped(state.pos);
}
