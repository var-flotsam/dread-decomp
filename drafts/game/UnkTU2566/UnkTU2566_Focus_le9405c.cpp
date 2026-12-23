// UnkTU2566 (the minimap's unit): moves the minimap's focus towards a target point: straight to it while
// the bounds are empty, else eased between two clamps of where the camera shows it, then snapped to a
// grid of 10. Names and layouts are placeholders.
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

struct UnkMinimapState_le9405c {
    f32 min_x;  // where the focus may move
    f32 min_y;
    f32 max_x;
    f32 max_y;
    CVector2D pos;  // 0x10: the focus
    u8 pad_0x18[0x1f0];
    UnkMinimapCamera_le9405c* camera;  // 0x208
};

struct UnkMinimapFollow_le9405c {
    u8 pad_0x0[0xbc];
    f32 field_0xbc;
    u8 pad_0xc0[0x4];
    f32 field_0xc4;
    u8 pad_0xc8[0xd63d40 - 0xc8];
    f32 state_0xd63d40;  // the first field of UnkMinimapState_le9405c

    UnkMinimapState_le9405c& State() { return *reinterpret_cast<UnkMinimapState_le9405c*>(&state_0xd63d40); }
};
static_assert(__builtin_offsetof(UnkMinimapFollow_le9405c, state_0xd63d40) == 0xd63d40, "layout");

void fn_7100e9405c(UnkMinimapOwner* owner, const void* v) {
    UnkMinimapFollow_le9405c* self = reinterpret_cast<UnkMinimapFollow_le9405c*>(owner);
    const CVector2D* target = static_cast<const CVector2D*>(v);
    UnkMinimapState_le9405c& state = self->State();
    fn_7100e94a6c(owner);
    if (!(state.max_x >= state.min_x && state.max_y >= state.min_y)) {
        state.pos.x = target->x;
        state.pos.y = target->y;
    } else {
        base::math::Vector3 world = fn_7100206154(&state.camera->node);
        CVector2D shown;
        fn_710007b430(&shown, reinterpret_cast<const CVector3D*>(&world));
        const f32 dx = shown.x - state.pos.x;
        const f32 dy = shown.y - state.pos.y;
        const f32 min_x = state.min_x + -900.0f;
        const f32 min_y = state.min_y + -900.0f;
        const f32 max_x = state.max_x + 900.0f;
        const f32 max_y = state.max_y + 900.0f;
        const f32 x = dx + target->x;
        const f32 y = dy + target->y;
        const f32 outer_x = x <= min_x ? min_x : (x >= max_x ? max_x : x);
        const f32 outer_y = y <= min_y ? min_y : (y >= max_y ? max_y : y);
        const f32 low_x = min_x + 450.0f;
        const f32 low_y = min_y + 450.0f;
        const f32 high_x = max_x + -450.0f;
        const f32 high_y = max_y + -450.0f;
        const f32 inner_x = x <= low_x ? low_x : (x >= high_x ? high_x : x);
        const f32 inner_y = y <= low_y ? low_y : (y >= high_y ? high_y : y);
        const f32 t = self->field_0xbc / self->field_0xc4 * 0.3f;
        state.pos.x = t * (inner_x - dx) + (outer_x - dx) * (1.0f - t);
        state.pos.y = (outer_y - dy) * (1.0f - t) + t * (inner_y - dy);
    }
    state.pos.x = __builtin_roundf(state.pos.x * 0.1f) * 10.0f;
    state.pos.y = __builtin_roundf(state.pos.y * 0.1f) * 10.0f;
}
