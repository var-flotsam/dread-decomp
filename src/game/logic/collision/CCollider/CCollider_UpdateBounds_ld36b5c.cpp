// game::logic::collision::CCollider unit: rebuilds the collider's 2D bounds from its placed shape (or its
// position), optionally grown over the old ones, then calls the children.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "types.h"

void fn_7100d35aec(void* self);

struct UnkBounds_ld36b5c {
    f32 min_x, min_y;
    f32 max_x, max_y;

    UnkBounds_ld36b5c& operator=(const UnkBounds_ld36b5c& o) {
        min_x = o.min_x;
        min_y = o.min_y;
        max_x = o.max_x;
        max_y = o.max_y;
        return *this;
    }

    void Set(const UnkBox& box) {
        min_x = box.min.x;
        min_y = box.min.y;
        max_x = box.max.x;
        max_y = box.max.y;
    }

    void SetPoint(Vec2 p) {
        min_x = p.x;
        min_y = p.y;
        max_x = p.x;
        max_y = p.y;
    }

    void Merge(const UnkBox& box) {
        f32 cx = box.min.x, cy = box.min.y, bx = min_x, by = min_y;
        min_x = bx < cx ? bx : cx;
        min_y = by < cy ? by : cy;
        cx = box.max.x, cy = box.max.y, bx = max_x, by = max_y;
        max_x = bx > cx ? bx : cx;
        max_y = by > cy ? by : cy;
    }
};

struct UnkCollider_ld36b5c {
    void** vtable;
    u8 pad_0x8[0x34];
    bool keep_bounds;  // 0x3c
    u8 pad_0x3d[0x3];
    UnkBounds_ld36b5c bounds;  // 0x40
    UnkBounds_ld36b5c last_bounds;  // 0x50
    u8 pad_0x60[0x9];
    bool bounds_reset;  // 0x69
    u8 pad_0x6a[0x2];
    UnkMtx44 transform;  // 0x6c
    u8 pad_0xac[0x158 - 0xac];
    UnkShape* shape;  // 0x158
    u8 pad_0x160[0x4];
    u32 count;  // 0x164
    u8 children[8];  // 0x168

    UnkBvhCollider** begin() { return reinterpret_cast<UnkBvhCollider**>(children); }
    UnkBvhCollider** end() { return begin() + count; }
};
static_assert(__builtin_offsetof(UnkCollider_ld36b5c, children) == 0x168, "UnkCollider_ld36b5c layout");

static inline const base::math::Matrix44& AsMatrix(const UnkMtx44& m) {
    return reinterpret_cast<const base::math::Matrix44&>(m);
}

static inline const UnkMtx44& AsMtx(const base::math::Matrix44& m) {
    return reinterpret_cast<const UnkMtx44&>(m);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100d36b5c(UnkCollider_ld36b5c* self) {
    fn_7100d35aec(self);
    self->last_bounds = self->bounds;
    UnkShape* shape = self->shape;
    if (!shape) {
        const f32* m = self->transform.m;
        f32 x = m[3], y = m[7], z = m[11];
        Vec3 pos = {x, y, z};
        Vec2 p(pos);
        self->bounds.SetPoint(p);
    } else if (self->keep_bounds) {
        UnkBox box(shape->vf_0x28(AsMtx(fn_71000127c8(AsMatrix(self->transform), AsMatrix(shape->transform)))));
        self->bounds.Merge(box);
    } else {
        UnkBox box(shape->vf_0x28(AsMtx(fn_71000127c8(AsMatrix(self->transform), AsMatrix(shape->transform)))));
        self->bounds.Set(box);
    }
    if (self->bounds_reset) {
        self->last_bounds = self->bounds;
        self->bounds_reset = false;
    }
    for (UnkBvhCollider** it = self->begin(); it != self->end(); ++it)
        (*it)->vf_0x38();
}
