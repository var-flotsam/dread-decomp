// CSluggerSpitAttack's unit: the copy-assignment of a record of the attack (its vtable stays): the plain
// members are copied, the two weak references take the weak handle of what the other's refer to, and the two
// slots are assigned by fn_71002a5d1c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkAssignedSlot.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// Three floats assigned one by one.
struct UnkSpitVec3_3f3e04 {
    f32 x, y, z;

    UnkSpitVec3_3f3e04& operator=(const UnkSpitVec3_3f3e04& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct UnkSpitPair_3f3e04 {
    u64 field_0x0;
    u64 field_0x8;
};

struct UnkSpitBlock_3f3e04 {
    u64 field_0x0[4];
};

// The aim: two slots, four vectors and a float; assigning to itself does nothing.
struct UnkSpitAim_3f3e04 {
    UnkAssignedSlot field_0x0;
    UnkAssignedSlot field_0x8;
    UnkSpitVec3_3f3e04 field_0x10;
    UnkSpitVec3_3f3e04 field_0x1c;
    UnkSpitVec3_3f3e04 field_0x28;
    UnkSpitVec3_3f3e04 field_0x34;
    f32 field_0x40;

    UnkSpitAim_3f3e04& operator=(const UnkSpitAim_3f3e04& other) {
        if (this != &other) {
            field_0x0 = other.field_0x0;
            field_0x8 = other.field_0x8;
            field_0x10 = other.field_0x10;
            field_0x1c = other.field_0x1c;
            field_0x28 = other.field_0x28;
            field_0x34 = other.field_0x34;
            field_0x40 = other.field_0x40;
        }
        return *this;
    }
};

struct UnkSpitRecord_l6c3e40 {
    virtual ~UnkSpitRecord_l6c3e40();

    UnkSpitBlock_3f3e04 field_0x8;
    base::math::CVector3D field_0x28;
    u64 field_0x38;  // not copied by the assignment
    UnkSpitPair_3f3e04 field_0x40;
    WeakHandle* field_0x50;  // a weak reference
    UnkSpitVec3_3f3e04 field_0x58;
    UnkSpitVec3_3f3e04 field_0x64;
    UnkSpitVec3_3f3e04 field_0x70;
    f32 field_0x7c;
    bool field_0x80;
    UnkSpitAim_3f3e04 field_0x88;
    UnkSpitPair_3f3e04 field_0xd0;
    WeakHandle* field_0xe0;  // a weak reference
};
static_assert(__builtin_offsetof(UnkSpitRecord_l6c3e40, field_0x40) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkSpitRecord_l6c3e40, field_0x88) == 0x88, "layout");
static_assert(__builtin_offsetof(UnkSpitRecord_l6c3e40, field_0xe0) == 0xe0, "layout");

UnkSpitRecord_l6c3e40* fn_71006c3e40(UnkSpitRecord_l6c3e40* self, const UnkSpitRecord_l6c3e40* other) {
    self->field_0x8 = other->field_0x8;
    self->field_0x28 = other->field_0x28;
    self->field_0x40 = other->field_0x40;
    if (&self->field_0x50 != &other->field_0x50)
        CopyWeakRef(&self->field_0x50, other->field_0x50);
    self->field_0x58 = other->field_0x58;
    self->field_0x64 = other->field_0x64;
    self->field_0x70 = other->field_0x70;
    self->field_0x7c = other->field_0x7c;
    self->field_0x80 = other->field_0x80;
    self->field_0x88 = other->field_0x88;
    self->field_0xd0 = other->field_0xd0;
    if (&self->field_0xe0 != &other->field_0xe0)
        CopyWeakRef(&self->field_0xe0, other->field_0xe0);
    return self;
}
