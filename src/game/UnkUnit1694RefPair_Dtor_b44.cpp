// Unit 1694 of tools/tu_map.py (no class name known): the complete destructor of the object whose
// deleting destructor is fn_7100b4ee5c (src/clones/): its vtable, the references at 0x18 and 0x10
// released, then the base's vtable and its word at 0x8 cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/GUI/CMainMenu.h"
#include "types.h"

extern char g_unk_7101a9cf08[];

struct UnkUnit1694Base_b44a3 {
    char* vtable;
    u64 field_0x8;
};

struct UnkUnit1694RefPair_b44a3;
template <>
struct base::UnkDtorTraits<UnkUnit1694RefPair_b44a3> {
    static char* vtable() { return g_unk_7101a9cf08; }
    static void base(char* self) {
        auto* object = reinterpret_cast<UnkUnit1694Base_b44a3*>(self);
        object->vtable = g_unk_7101a9c360 + 0x10;
        object->field_0x8 = 0;
    }
};

void fn_7100b4edcc(char* self) {
    base::refl_Dtor<UnkUnit1694RefPair_b44a3, base::UnkRefPtrAt<0x18>, base::UnkRefPtrAt<0x10>>(self);
}
