// CActionSet unit: the "Version" attribute of a class, 0x30000 plus the 16-bit number in
// g_unk_710164b950.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"

using base::reflection::CClass;

extern u16 g_unk_710164b950;

void fn_7100b8bb94(CClass* cls) {
    TypeAttributes(cls)->Add<u32>(base::reflection::attr::Version(), g_unk_710164b950 | 0x30000u);
}
