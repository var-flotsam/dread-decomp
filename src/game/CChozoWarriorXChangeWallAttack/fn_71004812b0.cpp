// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x60 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "game/UnkChozoWarriorAttackFields.h"
#include "game_s2/WeakHandle.h"

struct UnkRecord_4812b0 : UnkChozoWarriorAttackFields {
    ~UnkRecord_4812b0() override;
    UnkRecord_4812b0& operator=(const UnkRecord_4812b0& other) asm("_Z13fn_71004812b0P16UnkRecord_4812b0PKS_");
    u64 field_0x40;
    UnkAnimationListener field_0x48;
};

UnkRecord_4812b0& UnkRecord_4812b0::operator=(const UnkRecord_4812b0& other) = default;
