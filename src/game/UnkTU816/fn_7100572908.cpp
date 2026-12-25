// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/CVector.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkTU2510.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/logic/collision/UnkBvhTree.h"

struct UnkPulse_7100572908 {
    u8 pad_0x0[0x30];
    f32 field_0x30;  // 0x30
    bool field_0x34;  // 0x34
    u8 pad_0x35[0x17];
    base::math::CVector3D field_0x4c;  // 0x4c
};

// What fn_7100d5c518 reads: a start point, an end point and their difference.
struct UnkSegment_7100572908 {
    base::math::CVector2D field_0x0;   // 0x0
    base::math::CVector2D field_0x8;   // 0x8
    base::math::CVector2D field_0x10;  // 0x10
};

struct UnkWorld_7100572908 {
    u8 pad_0x0[0x820];
    UnkTree* field_0x820;  // 0x820
};

struct UnkRoot_7100572908 {
    u8 pad_0x0[0x608];
    UnkWorld_7100572908* field_0x608;  // 0x608
};

static inline base::math::CVector2D Subtract(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return base::math::CVector2D{a.x - b.x, a.y - b.y};
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100572908(UnkPulse_7100572908* self, UnkBvhCollider* collider, const bool* check) {
    UnkLavaDropsShape_A2_b71 shape(&self->field_0x4c, self->field_0x30);
    bool result = false;
    if (fn_7100d57ca0(&shape, shape.body, collider, nullptr, 0)) {
        const bool* flag = check ? check : &self->field_0x34;
        if (*flag) {
            UnkWorld_7100572908* world = reinterpret_cast<UnkRoot_7100572908*>(g_unk_7101d47310)->field_0x608;
            UnkTree* tree = world ? world->field_0x820 : nullptr;
            if (collider->boundsDirty)
                collider->UpdateBounds();
            UnkSegment_7100572908 seg;
            base::math::CVector2D flat;
            fn_710007b430(&flat, &self->field_0x4c);
            base::math::CVector2D from = flat;
            base::math::CVector2D to = {(collider->bounds.min.x + collider->bounds.max.x) * 0.5f,
                                        (collider->bounds.min.y + collider->bounds.max.y) * 0.5f};
            seg.field_0x0 = from;
            seg.field_0x8 = to;
            seg.field_0x10 = Subtract(to, from);
            result = !fn_7100d5c518(tree, 3, reinterpret_cast<const UnkBox*>(&seg), nullptr, 2);
        } else {
            result = true;
        }
    }
    return result;
}
