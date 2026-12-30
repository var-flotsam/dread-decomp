// Unit 811 (CEmmyAIComponent hint): the 2D extent (max minus min) of the owner's collider, taken from the
// object registered in the owner's collision container under a name when asked for, else from the
// movement's shape (zero when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkBox3.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkMinMaxBox2D.h"
#include "game/UnkTU811.h"
#include "game/logic/collision/UnkCollisionShape_71009e4988.h"
#include "types.h"

struct UnkShape_558838 {
    u8 pad_0x0[0x158];
    UnkCollisionShape_71009e4988* collider;  // 0x158
};

struct UnkMovement_558838 {
    void** vtable;

    UnkShape_558838* GetShape() {
        typedef UnkShape_558838* (*Fn)(UnkMovement_558838*);
        return reinterpret_cast<Fn>(vtable[0x2a8 / 8])(this);
    }
};

struct UnkOwner_558838 {
    u8 pad_0x0[0x218];
    UnkMovement_558838* movement;  // 0x218
    u8 pad_0x220[0x80];
    UnkCollisionContainer* container;  // 0x2a0
};

struct UnkEmmyAI_558838 {
    u8 pad_0x0[0x30];
    UnkOwner_558838* owner;  // 0x30
};

struct UnkExtent_558838 {
    f32 x, y;
    UnkExtent_558838() {}
    UnkExtent_558838(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkExtent_558838(const UnkExtent_558838& o) : x(o.x), y(o.y) {}
};

static inline UnkExtent_558838 ShapeExtent(UnkShape_558838* shape) {
    UnkCollisionShape_71009e4988* collider = shape->collider;
    UnkMinMaxBox2D box2;
    UnkBox3 box = collider->GetBounds(collider->transform);
    fn_710007b430(&box2.min, &box.min);
    fn_710007b430(&box2.max, &box.max);
    return UnkExtent_558838(box2.max.x - box2.min.x, box2.max.y - box2.min.y);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
UnkExtent_558838 fn_7100558838(UnkEmmyAI_558838* self, bool useNamed) {
    if (useNamed && self->owner->container) {
        UnkShape_558838* named =
            reinterpret_cast<UnkShape_558838*>(fn_71008640a4(self->owner->container, &g_unk_71726e1f68));
        if (named) {
            UnkCollisionShape_71009e4988* collider = named->collider;
            UnkMinMaxBox2D box2;
            UnkBox3 box = collider->GetBounds(collider->transform);
            fn_710007b430(&box2.min, &box.min);
            fn_710007b430(&box2.max, &box.max);
            UnkExtent_558838 extent;
            extent.y = box2.max.y - box2.min.y;
            extent.x = box2.max.x - box2.min.x;
            return extent;
        }
    }
    UnkShape_558838* shape = self->owner->movement->GetShape();
    if (!shape)
        return UnkExtent_558838(0.0f, 0.0f);
    return ShapeExtent(shape);
}
