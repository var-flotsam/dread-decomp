// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x60 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "game/UnkChozoWarriorAttackFields.h"
#include "game_s2/WeakHandle.h"

struct UnkRecord_48362c : UnkChozoWarriorAttackFields {
    ~UnkRecord_48362c() override;
    UnkRecord_48362c& operator=(const UnkRecord_48362c& other) asm("_Z13fn_710048362cP16UnkRecord_48362cPKS_");
    u64 field_0x40;
    UnkAnimationListener field_0x48;
};

UnkRecord_48362c& UnkRecord_48362c::operator=(const UnkRecord_48362c& other) = default;
