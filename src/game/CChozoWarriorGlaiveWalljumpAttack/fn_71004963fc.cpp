// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x60 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "game/UnkChozoWarriorAttackFields.h"
#include "game_s2/WeakHandle.h"

struct UnkRecord_4963fc : UnkChozoWarriorAttackFields {
    ~UnkRecord_4963fc() override;
    UnkRecord_4963fc& operator=(const UnkRecord_4963fc& other) asm("_Z13fn_71004963fcP16UnkRecord_4963fcPKS_");
    u64 field_0x40;
    UnkAnimationListener field_0x48;
};

UnkRecord_4963fc& UnkRecord_4963fc::operator=(const UnkRecord_4963fc& other) = default;
