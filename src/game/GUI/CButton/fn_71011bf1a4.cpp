// Destructor of a GUI class: releases a refcounted pointer, unregisters from a deferred set,
// releases four string ids, then runs the base destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDeferredSetEntry.h"
#include "base/UnkDestructors.h"
#include "game/GUI/CButton.h"
#include "game/UnkGuiDisplayObject.h"

struct UnkTag_71011bf1a4;

template <>
struct base::UnkDtorTraits<UnkTag_71011bf1a4> {
    static char* vtable() { return g_unk_7101cb5908; }
    static void base(char* p) { fn_71011d8e90(reinterpret_cast<UnkGuiContainer_l1d8e90*>(p)); }
};

__attribute__((flatten)) void fn_71011bf1a4(char* self) {
    base::refl_Dtor<UnkTag_71011bf1a4, base::UnkRefPtrAt<0x270>, base::UnkMemberAt<UnkDeferredSetEntry, 0x258>,
                    base::UnkStrIdAt<0x248>, base::UnkStrIdAt<0x240>, base::UnkStrIdAt<0x238>,
                    base::UnkStrIdAt<0x230>>(self);
}
