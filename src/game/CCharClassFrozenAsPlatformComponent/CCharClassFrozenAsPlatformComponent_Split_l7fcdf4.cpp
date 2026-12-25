// CCharClassFrozenAsPlatformComponent unit: refills a pooled list of strings with the pieces of `text` split at
// `delimiter`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBufferStringPool.h"
#include "game/UnkStrIdSplit.h"
#include "game/UnkTextPieceList.h"

using UnkStringNode_l7fcdf4 = UnkTextPiece<0x80, g_unk_7101a1b750>;
static_assert(sizeof(UnkStringNode_l7fcdf4) == 0xd0, "node size");

void fn_71007fcdf4(const char* text, const char* delimiter, UnkStrPieceList* list) {
    UnkSplitText(text, delimiter, reinterpret_cast<UnkTextPieceList<UnkStringNode_l7fcdf4>*>(list));
}
