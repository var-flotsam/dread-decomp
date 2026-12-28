// Unit 1519: whether the near edge of an object's bounds, seen from a target point, is on screen: steps
// from the object's position towards the target by the radius of its 2D bounds and asks the render
// manager (IsPositionOnScreen).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "types.h"

// A 2D position returned by value through a hidden pointer (its copy constructor makes it non-trivial).
struct UnkPos2_la0f074 {
    f32 x;
    f32 y;
    UnkPos2_la0f074() {}
    UnkPos2_la0f074(const UnkPos2_la0f074& other) : x(other.x), y(other.y) {}
};

struct UnkBounds_la0f074 {
    virtual void vf_0x0();
    u8 pad_0x8[0x38];
    f32 min_x;  // 0x40
    f32 min_y;  // 0x44
    f32 max_x;  // 0x48
    f32 max_y;  // 0x4c
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60

    void UpdateIfDirty();
};
static_assert(__builtin_offsetof(UnkBounds_la0f074, dirty) == 0x60, "UnkBounds_la0f074 layout");

struct UnkBoundsLink_la0f074 {
    u8 pad_0x0[0x10];
    UnkBounds_la0f074* bounds;  // 0x10
};

struct UnkPosSource_la0f074 {
    virtual UnkPos2_la0f074 GetPosition();
};

struct UnkOwner_la0f074 {
    UnkPosSource_la0f074 source;  // 0x0
    u8 pad_0x8[0x8];
    UnkBoundsLink_la0f074* link;  // 0x10
};

struct UnkBoundsVtbl_la0f074 {
    void* slots[0x13];
    void (*update)(UnkBounds_la0f074* self);  // 0x98
};

inline void UnkBounds_la0f074::UpdateIfDirty() {
    if (dirty)
        (*reinterpret_cast<UnkBoundsVtbl_la0f074**>(this))->update(this);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100a0f074(UnkOwner_la0f074* self, const base::math::CVector2D* target, f32 z) {
    UnkPosSource_la0f074* source = &self->source;
    UnkPos2_la0f074 pos = source->GetPosition();
    UnkBoundsLink_la0f074* link = self->link;
    UnkBounds_la0f074* bounds = link ? link->bounds : nullptr;
    bounds->UpdateIfDirty();

    f32 half_w = (bounds->max_x - bounds->min_x) * 0.5f;
    f32 half_h = (bounds->max_y - bounds->min_y) * 0.5f;

    f32 dx = pos.x - target->x;
    f32 dy = pos.y - target->y;
    f32 len = sqrtf(dx * dx + dy * dy);
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        dx *= inv;
        dy *= inv;
    }
    f32 radius = sqrtf(half_w * half_w + half_h * half_h);

    f32 step_x = dx * radius;
    f32 step_y = dy * radius;
    UnkRenderManager* manager = g_unk_7101d47300;
    base::math::CVector3D edge = {pos.x - step_x, pos.y - step_y, z};
    return IsPositionOnScreen(manager, &edge, 0, 0);
}
