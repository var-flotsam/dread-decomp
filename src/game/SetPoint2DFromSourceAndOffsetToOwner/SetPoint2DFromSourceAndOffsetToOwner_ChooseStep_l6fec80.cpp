// Unit 1118: picks which way (1 forward, -1 back) to step the selection, by comparing the directions to the
// two neighbouring items with a wanted direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/UnkListObject_b0169.h"
#include "game/UnkReadyObject_b0169.h"
#include "game/UnkTU55.h"
#include "game/UnkXformNode.h"
#include "types.h"

void* fn_71006fe430(void* state, void* items, s32 index, s32 step, void* out_index);

// A 2D direction, copied word by word (as base::math::Vector3 is).
struct UnkPlaneDir_l6fec80 {
    f32 x;
    f32 y;

    UnkPlaneDir_l6fec80(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPlaneDir_l6fec80(const UnkPlaneDir_l6fec80& other) : x(other.x), y(other.y) {}
    UnkPlaneDir_l6fec80& operator=(const UnkPlaneDir_l6fec80& other) {
        reinterpret_cast<a_u32*>(this)[0] = reinterpret_cast<const a_u32*>(&other)[0];
        reinterpret_cast<a_u32*>(this)[1] = reinterpret_cast<const a_u32*>(&other)[1];
        return *this;
    }
};

// A list item, seen as something with a position.
struct UnkPlacedItem_l6fec80 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const base::math::CVector3D* vf_0x18();
};

// A component of the owner that knows the direction it faces.
struct UnkFacing_l6fec80 {
    void** vtable;

    base::math::Vector3 vf_0x370() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkFacing_l6fec80*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkOwner_l6fec80 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkFacing_l6fec80* facing;  // 0x218
};
static_assert(__builtin_offsetof(UnkOwner_l6fec80, facing) == 0x218, "");

struct UnkSelector_l6fec80 {
    u8 pad_0x0[0x30];
    UnkOwner_l6fec80* owner;  // 0x30
    u8 pad_0x38[0x144 - 0x38];
    s32 mode;  // 0x144
    bool has_mode;
    u8 pad_0x149[0x17c - 0x149];
    base::math::Vector3 dir;  // 0x17c
    bool has_dir;             // 0x188
    u8 pad_0x189[0x210 - 0x189];
    bool has_alt;  // 0x210
    u8 pad_0x211[7];
    u8 alt_list[8];  // 0x218, a list object held in place

    // The item at `index` (counted from the end of the second list when negative), or null.
    UnkReadyObject_b0169* Item(UnkListObject_b0169* list, s32 index) {
        if (index >= 0) {
            if (!list || !list->vf_0x20() || !list->vf_0x28())
                return nullptr;
            list->vf_0x28();
            UnkListObject_b0169* sub = reinterpret_cast<UnkListObject_b0169*>(list->vf_0x30(0));
            if (sub->vf_0x28() <= index)
                return nullptr;
            return sub->vf_0x30(index);
        }
        if (!has_alt)
            return nullptr;
        UnkListObject_b0169* alt = reinterpret_cast<UnkListObject_b0169*>(alt_list);
        s32 at = alt->vf_0x28() + index;
        if (at < 1 || at >= alt->vf_0x28())
            return nullptr;
        return alt->vf_0x30(at);
    }
};
static_assert(__builtin_offsetof(UnkSelector_l6fec80, alt_list) == 0x218, "");

// The x and y of a vector (fn_710007b430), as a temporary.
struct UnkInPlane_l6fec80 : base::math::CVector2D {
    explicit UnkInPlane_l6fec80(const base::math::CVector3D& v) { fn_710007b430(this, &v); }
};

// The direction with length 1 (zero stays zero).
inline UnkPlaneDir_l6fec80 Normalized(const base::math::CVector2D& v) {
    f32 length = base::math::Length(v);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        return UnkPlaneDir_l6fec80(inverse * v.x, inverse * v.y);
    }
    return UnkPlaneDir_l6fec80(v.x, v.y);
}

s32 fn_71006fec80(UnkSelector_l6fec80* self, UnkListObject_b0169* list, s32 index, const s32* mode,
                  const UnkPlaneDir_l6fec80* wanted) {
    if (!mode && self->has_mode)
        mode = &self->mode;
    if (mode && *mode == 1)
        return 1;
    UnkPlacedItem_l6fec80* next =
        static_cast<UnkPlacedItem_l6fec80*>(fn_71006fe430(self, list, index, 1, nullptr));
    UnkPlacedItem_l6fec80* previous =
        static_cast<UnkPlacedItem_l6fec80*>(fn_71006fe430(self, list, index, -1, nullptr));
    if (!next || !previous) {
        if (next)
            return 1;
        return previous ? -1 : 1;
    }
    UnkPlaneDir_l6fec80 dir(0.0f, 0.0f);
    if (wanted) {
        dir = *wanted;
    } else if (self->has_dir) {
        dir = UnkPlaneDir_l6fec80(self->dir.x, self->dir.y);
    } else {
        dir = self->owner->transform.GetAngle().y > 0.0f ? UnkPlaneDir_l6fec80(1.0f, 0.0f)
                                                         : UnkPlaneDir_l6fec80(-1.0f, 0.0f);
        if (UnkFacing_l6fec80* facing = self->owner->facing) {
            base::math::Vector3 facing_dir = facing->vf_0x370();
            fn_710007b444(&dir, reinterpret_cast<const UnkVec3*>(&facing_dir));
        }
    }
    UnkPlacedItem_l6fec80* current = reinterpret_cast<UnkPlacedItem_l6fec80*>(self->Item(list, index));
    UnkPlaneDir_l6fec80 forward = Normalized(UnkInPlane_l6fec80(base::math::operator-(*next->vf_0x18(), *current->vf_0x18())));
    UnkPlaneDir_l6fec80 back = Normalized(UnkInPlane_l6fec80(base::math::operator-(*previous->vf_0x18(), *current->vf_0x18())));
    f32 forward_dot = forward.x * dir.x + forward.y * dir.y;
    f32 back_dot = back.x * dir.x + back.y * dir.y;
    if (back_dot > forward_dot)
        return -1;
    return back_dot < forward_dot ? 1 : -1;
}
