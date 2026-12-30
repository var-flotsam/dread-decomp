// CMovementComponent unit: the constructor (component base, vtable, members, the reset values and the
// virtual at +0x220). fn_71010d482c inlines it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/CMovementComponent.h"
#include "game/UnkMovementComponent_71010d0754.h"

void fn_71010d0754(UnkCharacterMovementFull_ovb0021* self) { new (self) UnkMovementComponent_71010d0754; }
