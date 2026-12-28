// CPlaythroughDef unit: refills a pooled list of strings with the pieces of `text` split at
// `separator`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNodeOwner.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTextPieceList.h"
#include "types.h"

using UnkPlaythroughTokens_ovb0123 = UnkNodeOwner<UnkListNode<0x68>, UnkDestroyStrNode<0x68>>;

using UnkToken_l2f271c = UnkTextPiece<0x20, g_unk_7101a1b5a0>;
static_assert(sizeof(UnkToken_l2f271c) == 0x70, "node size");

void fn_71002f271c(const char* text, const char* separator, UnkPlaythroughTokens_ovb0123* out) {
    UnkSplitText(text, separator, reinterpret_cast<UnkTextPieceList<UnkToken_l2f271c>*>(out));
}
