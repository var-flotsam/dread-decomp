// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x68 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "game/UnkChozoWarriorGlaiveSpinAttack.h"
#include "game_s2/WeakHandle.h"

struct UnkRecord_4820d8 : UnkChozoWarriorGlaiveSpinAttack {
    ~UnkRecord_4820d8() override;
    UnkRecord_4820d8& operator=(const UnkRecord_4820d8& other) asm("_Z13fn_71004820d8P16UnkRecord_4820d8PKS_");
    u64 field_0x48;
    UnkAnimationListener field_0x50;
};

UnkRecord_4820d8& UnkRecord_4820d8::operator=(const UnkRecord_4820d8& other) = default;
