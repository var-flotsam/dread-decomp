// Reflection construct functions (class slot 0x28) of two array types with CRntVector's layout
// and allocation flags 0xf: fn_710025d844 and fn_71000e20d0 value-initialise one in place, so the
// object is zero-filled before the member initialisers run (the second zero store at 0x10 and the
// one at 0x20 in the original).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/UnkVector_710025d844.h"

void fn_710025d844(void* p) { new (p) UnkVector_710025d844(); }

// Identical copies: fn_7100ca96d8, fn_710104eca8.
void fn_7100ca96d8(void* p) { new (p) UnkVector_710025d844(); }
void fn_710104eca8(void* p) { new (p) UnkVector_710025d844(); }

void fn_71000e20d0(void* p) { new (p) UnkVector_710025d844(); }
