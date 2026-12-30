// CGUIManager's unit (gui/scripts/guimanager.lua, tools/tu_map.py): a pool-backed list's destructor and
// its deleting destructor, copies of fn_71010f9660 and fn_7101115cb4 (CAIComponent_PoolList_b44.cpp) with
// nodes linked at +0x8 and their own vtables.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPoolList_7101cb5888.h"
#include "types.h"

struct UnkWidePoolList_b44a3g;

void fn_71011b2bf8(UnkWidePoolList_b44a3g* list) {
    reinterpret_cast<UnkPoolList_7101cb5888*>(list)->~UnkPoolList_7101cb5888();
}

void fn_71011bb98c(UnkWidePoolList_b44a3g* list) {
    reinterpret_cast<UnkPoolList_7101cb5888*>(list)->~UnkPoolList_7101cb5888();
    __builtin_operator_delete(list);
}
