// Unit 2553 (CGameManager::CTunableGameManager by reflection hint): builds a string-list holder as
// fn_7100dfb050 (src/game/CGameManager_CTunableGameManager.cpp) does, without storing a value at the
// end. Names and layouts are placeholders inferred from the code.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/UnkDefaultAllocator.h"
#include "game/UnkStringListHolder_7100dfb050.h"
#include "game/UnkTU2622.h"

struct UnkStringListHolder_b49;
// Builds the holder: an empty list with room for five strings, then clears it under the lock.
void CGameManager_ConstructLockedStringList(UnkStringListHolder_b49* self) {
    UnkStringListHolder_7100dfb050* holder = reinterpret_cast<UnkStringListHolder_7100dfb050*>(self);
    new (&holder->list) UnkStringList_7100dfb050();
    holder->list.Strings().Reserve(5);
    fn_7100fc71ac(holder->field_0x48);
    fn_71000668f8(&holder->mutex);
    fn_710006691c(&holder->mutex);
    holder->field_0x0 = 0;
    holder->field_0x40 = 0x7fffffff;
    holder->list.field_0x0 = 0;
    holder->list.field_0x8 = 0;
    holder->list.Strings().Clear();
    fn_7100066920(&holder->mutex);
}
