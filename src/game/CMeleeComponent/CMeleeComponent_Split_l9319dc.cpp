// CMeleeComponent's unit: refills a pooled list of strings with the pieces of `text` split at
// `delimiter`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CMeleeComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTextPieceList.h"
#include "types.h"

using UnkStringNode_l9319dc = UnkTextPiece<0x40, g_inline_string_64_allocator_vtable>;
static_assert(sizeof(UnkStringNode_l9319dc) == 0x90, "node size");

void fn_71009319dc(const char* text, const char* delimiter, UnkTokenList_0x70* list) {
    UnkSplitText(text, delimiter, reinterpret_cast<UnkTextPieceList<UnkStringNode_l9319dc>*>(list));
}
