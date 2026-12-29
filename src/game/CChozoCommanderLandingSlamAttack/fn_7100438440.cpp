// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x78 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "reflected/CChozoCommanderAirAttack.h"

class CCharClassChozoCommanderLandingSlamAttack;

struct UnkRecord_438440 : CChozoCommanderAirAttack {
    ~UnkRecord_438440() override;
    UnkRecord_438440& operator=(const UnkRecord_438440& other) asm("_Z13fn_7100438440P16UnkRecord_438440PKS_");
    CCharClassChozoCommanderLandingSlamAttack* field_0x50;
    s32 field_0x58;
    f32 field_0x5c;
    UnkAnimationListener field_0x60;
};

UnkRecord_438440& UnkRecord_438440::operator=(const UnkRecord_438440& other) = default;
