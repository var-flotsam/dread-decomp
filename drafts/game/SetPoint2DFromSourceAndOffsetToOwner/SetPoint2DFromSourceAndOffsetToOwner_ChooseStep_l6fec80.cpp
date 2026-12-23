// Unit 1118: picks which way (1 forward, -1 back) to step the selection, by comparing the directions to the
// two neighbouring items with a wanted direction. Names and layouts are placeholders.
#include "base/math/CVectorOps.h"
#include "game/UnkListObject_b0169.h"
#include "game/UnkTU55.h"
#include "game/UnkXformNode.h"
#include "types.h"

void* fn_71006fe430(void* state, void* items, s32 index, s32 step, void* out_index);



// A list item, seen as something with a position.
struct UnkPlacedItem_l6fec80 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const base::math::CVector3D* vf_0x18();
};


struct UnkFacing_l6fec80 {
    void** vtable;

    base::math::Vector3 vf_0x370() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkFacing_l6fec80*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkOwner_l6fec80 {
    u8 pad_0x0[0x38];
    Transform transform;           // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkFacing_l6fec80* facing;     // 0x218
};
static_assert(__builtin_offsetof(UnkOwner_l6fec80, facing) == 0x218, "");

struct UnkSelector_l6fec80 {
    u8 pad_0x0[0x30];
    UnkOwner_l6fec80* owner;          // 0x30
    u8 pad_0x38[0x144 - 0x38];
    s32 mode;                         // 0x144
    u8 has_mode;                      // 0x148
    u8 pad_0x149[0x17c - 0x149];
    base::math::CVector2D dir;        // 0x17c
    u8 pad_0x184[4];
    u8 has_dir;                       // 0x188
    u8 pad_0x189[0x210 - 0x189];
    u8 has_alt;                       // 0x210
    u8 pad_0x211[7];
    u8 alt_list[8];                   // 0x218, a list object held in place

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

// The unit 2D direction from one item to another (zero when they coincide).
inline base::math::CVector2D DirectionTo(UnkPlacedItem_l6fec80* to, UnkPlacedItem_l6fec80* from) {
    const base::math::CVector3D* target = to->vf_0x18();
    const base::math::CVector3D* origin = from->vf_0x18();
    base::math::CVector3D offset = base::math::operator-(*target, *origin);
    base::math::CVector2D result;
    fn_710007b430(&result, &offset);
    f32 length = base::math::Length(result);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        result.x = inverse * result.x;
        result.y = inverse * result.y;
    }
    return result;
}


s32 fn_71006fec80(UnkSelector_l6fec80* self, UnkListObject_b0169* list, s32 index, const s32* mode,
                  const base::math::CVector2D* wanted) {
    const s32* current_mode = mode ? mode : (self->has_mode ? &self->mode : nullptr);
    if (current_mode && *current_mode == 1)
        return 1;
    void* next = fn_71006fe430(self, list, index, 1, nullptr);
    void* previous = fn_71006fe430(self, list, index, -1, nullptr);
    if (!next || !previous) {
        if (next)
            return 1;
        return previous ? -1 : 1;
    }
    base::math::CVector2D dir = {0.0f, 0.0f};
    if (wanted) {
        dir.x = wanted->x;
        dir.y = wanted->y;
    } else if (self->has_dir) {
        dir.x = self->dir.x;
        dir.y = self->dir.y;
    } else {
        dir.x = self->owner->transform.GetAngle().y > 0.0f ? 1.0f : -1.0f;
        dir.y = 0.0f;
        if (self->owner->facing) {
            base::math::Vector3 facing = self->owner->facing->vf_0x370();
            fn_710007b444(&dir, reinterpret_cast<const UnkVec3*>(&facing));
        }
    }
    UnkPlacedItem_l6fec80* current =
        reinterpret_cast<UnkPlacedItem_l6fec80*>(self->Item(list, index));
    base::math::CVector2D forward =
        DirectionTo(static_cast<UnkPlacedItem_l6fec80*>(next), current);
    base::math::CVector2D back =
        DirectionTo(static_cast<UnkPlacedItem_l6fec80*>(previous), current);
    f32 forward_dot = base::math::Dot(forward, dir);
    f32 back_dot = base::math::Dot(back, dir);
    if (back_dot > forward_dot)
        return -1;
    return back_dot < forward_dot ? 1 : -1;
}
