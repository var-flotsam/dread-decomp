// From unit 1428 of tools/tu_map.py (0x710093b200-0x71009506b0, CMorphBallMovement): the offset
// from the actor fn_7100defcd4 gives (through the game manager) to this movement's actor, from the
// centres of their bounds and half their size difference. Holds fn_7100943118.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkMorphVec3.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkMorphBounds {
    Vector3 min;
    Vector3 max;
};

struct UnkMorphShape {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkMorphBounds GetBounds(const void* transform);  // vf_0x28
    u8 transform[0x40];  // 0x8
};

struct UnkMorphCollision {
    u8 pad_0x0[0x158];
    UnkMorphShape* field_0x158;
};

// The actor's component at +0x200; its vf_0x2a8 gives the collision.
struct UnkMorphComponent {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void vf_0x1e8();
    virtual void vf_0x1f0();
    virtual void vf_0x1f8();
    virtual void vf_0x200();
    virtual void vf_0x208();
    virtual void vf_0x210();
    virtual void vf_0x218();
    virtual void vf_0x220();
    virtual void vf_0x228();
    virtual void vf_0x230();
    virtual void vf_0x238();
    virtual void vf_0x240();
    virtual void vf_0x248();
    virtual void vf_0x250();
    virtual void vf_0x258();
    virtual void vf_0x260();
    virtual void vf_0x268();
    virtual void vf_0x270();
    virtual void vf_0x278();
    virtual void vf_0x280();
    virtual void vf_0x288();
    virtual void vf_0x290();
    virtual void vf_0x298();
    virtual void vf_0x2a0();
    virtual UnkMorphCollision* vf_0x2a8();
};

struct UnkOwner {
    u8 pad_0x0[0x200];
    UnkMorphComponent* field_0x200;
    u8 pad_0x208[0x174];
    f32 field_0x37c;
    u8 pad_0x380[0xc];
    f32 field_0x38c;
    u8 pad_0x390[0x4];
    f32 field_0x394;
};
static_assert(__builtin_offsetof(UnkOwner, field_0x394) == 0x394, "UnkOwner placeholder layout");

struct UnkMorphMovement {
    u8 pad_0x0[0x30];
    UnkOwner* field_0x30;
};

static inline UnkMorphShape* Shape(UnkMorphComponent* component) {
    UnkMorphCollision* collision = component->vf_0x2a8();
    return collision ? collision->field_0x158 : nullptr;
}

static inline Vector3 Center(const UnkMorphBounds& box) {
    return (box.max + box.min) * 0.5f;
}

static inline Vector3 Size(const UnkMorphBounds& box) {
    return box.max - box.min;
}

// NON_MATCHING(minor): s0 and s1 are swapped for the height difference and the offset's y; proved equivalent by
// tools/equiv_test.py.
UnkMorphVec3 fn_7100943118(UnkMorphMovement* self, bool flag) {
    UnkMorphVec3 offset;
    UnkOwner* other = fn_7100defcd4(g_unk_7101d47310);
    UnkOwner* owner = self->field_0x30;
    UnkMorphComponent* component = owner->field_0x200;
    if (other && component && other->field_0x200) {
        UnkMorphShape* shape = Shape(component);
        UnkMorphBounds mine = shape->GetBounds(shape->transform);
        Vector3 mine_size = Size(mine);
        Vector3 mine_center = Center(mine);
        UnkMorphShape* other_shape = Shape(other->field_0x200);
        UnkMorphBounds theirs = other_shape->GetBounds(other_shape->transform);
        Vector3 theirs_size = Size(theirs);
        Vector3 between = mine_center - Center(theirs);
        offset.x = between.x;
        offset.y = between.y;
        offset.z = between.z;
        f32 dx = (theirs_size.x - mine_size.x) * 0.5f;
        f32 dy;
        if (!flag) {
            dy = (theirs_size.y - mine_size.y) * 0.5f;
            offset.x = between.x + dx;
        } else {
            offset.x = between.x - dx;
            dy = (theirs_size.y - mine_size.y) * -0.5f;
        }
        offset.y = between.y + dy;
    } else if (other) {
        f32 x = other->field_0x37c - owner->field_0x37c;
        f32 y = (owner->field_0x394 - other->field_0x394) + (other->field_0x38c - owner->field_0x38c) * 0.5f;
        offset.x = x;
        offset.y = y;
    } else {
        offset.x = 0.0f;
        offset.y = 0.0f;
    }
    offset.z = 0.0f;
    return offset;
}
