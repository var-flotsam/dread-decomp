// Unit 99 (base::snd::CSoundSystemATK): refills a pooled list of strings with the pieces of `text` split at
// `separator`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/UnkTU99.h"
#include "game/UnkTextPieceList.h"

using UnkToken_l0fc570 = UnkTextPiece<0x100, g_inline_string_256_allocator_vtable>;
static_assert(sizeof(UnkToken_l0fc570) == 0x150, "node size");

void fn_71000fc570(const char* text, const char* separator, UnkTunableTokens* out) {
    UnkSplitText(text, separator, reinterpret_cast<UnkTextPieceList<UnkToken_l0fc570>*>(out));
}
