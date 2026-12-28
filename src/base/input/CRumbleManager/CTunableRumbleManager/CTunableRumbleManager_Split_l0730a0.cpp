// Rumble manager unit: refills a pooled list of strings with the pieces of `str` split at `separators`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNodeOwner.h"
#include "game/UnkTU57.h"
#include "game/UnkTextPieceList.h"
#include "types.h"

// A piece without inline storage, and the next piece.
struct UnkStrNode_l0730a0 {
    base::global::CRntString string;
    UnkStrNode_l0730a0* next;  // 0x30

    void Init() {
        fn_710007e6c4(&string);
        next = nullptr;
    }

    void DestroyString() { CRntString_Destroy(&string); }
};
static_assert(sizeof(UnkStrNode_l0730a0) == 0x38, "node size");

void fn_71000730a0(const char* str, const char* separators, UnkStrList30* out) {
    UnkSplitText(str, separators, reinterpret_cast<UnkTextPieceList<UnkStrNode_l0730a0>*>(out));
}
