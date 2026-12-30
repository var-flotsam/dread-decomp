// Unit 356, fn_7100282c4c: the copy assignment of a settings struct. It copies the leading words, shares
// the other's weak handle unless assigned to itself, then copies the settings groups after it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkWordMemberwise.h"
#include "game_s2/WeakHandle.h"

struct UnkInner_l282c4c {
    u32 field_0x0;
    u8 pad_0x4[0xc0];
};

UnkInner_l282c4c* fn_7100286420(UnkInner_l282c4c* self, const UnkInner_l282c4c* other);

struct UnkHead_l282c4c {
    u64 field_0x0[11];
};

struct UnkLimits_l282c4c {
    u64 field_0x0;
    u64 field_0x8;
    UnkWordMemberwise field_0x10;
    UnkWordMemberwise field_0x14;
    u64 field_0x18;
    u8 field_0x20;
    UnkWordMemberwise field_0x24;
    UnkWordMemberwise field_0x28;
    u16 field_0x2c;
};

struct UnkTriple_l282c4c {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

struct UnkRange_l282c4c {
    u64 field_0x0;
    UnkWordMemberwise field_0x8;
    UnkWordMemberwise field_0xc;
};

struct UnkTail_l282c4c {
    UnkWordMemberwise field_0x0;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    UnkWordMemberwise field_0x34;
    UnkWordMemberwise field_0x38;
    u32 field_0x3c;
    u8 field_0x40;
};

struct UnkSettings_l282c4c {
    UnkHead_l282c4c field_0x0;
    WeakHandle* field_0x58;
    UnkLimits_l282c4c field_0x60;
    UnkInner_l282c4c field_0x90;
    UnkTriple_l282c4c field_0x154;
    UnkRange_l282c4c field_0x160;
    UnkTail_l282c4c field_0x170;
};
static_assert(__builtin_offsetof(UnkSettings_l282c4c, field_0x154) == 0x154, "");
static_assert(__builtin_offsetof(UnkSettings_l282c4c, field_0x160) == 0x160, "");
static_assert(__builtin_offsetof(UnkSettings_l282c4c, field_0x170) == 0x170, "");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkSettings_l282c4c* fn_7100282c4c(UnkSettings_l282c4c* self, const UnkSettings_l282c4c* other) {
    self->field_0x0 = other->field_0x0;
    if (self != other)
        CopyWeakRef(&self->field_0x58, other->field_0x58);
    self->field_0x60 = other->field_0x60;
    fn_7100286420(&self->field_0x90, &other->field_0x90);
    self->field_0x154 = other->field_0x154;
    self->field_0x160 = other->field_0x160;
    self->field_0x170 = other->field_0x170;
    return self;
}
