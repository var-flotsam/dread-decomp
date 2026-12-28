// Unit 2640: the move helper of the iterator value over a reflected array of 0x18-byte elements that begin with a
// file-path id (taken from the source, which is left with the empty id).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CFilePathStrId.h"
#include "game/UnkTU2640PathData.h"
#include "types.h"

struct UnkTU2640PathMoveElem {
    base::global::StringPoolEntry* path;
    UnkTU2640PathData data;  // 0x8

    UnkTU2640PathMoveElem(UnkTU2640PathMoveElem&& other) : path(other.path) {
        other.path = &g_file_path_pool->empty;
        data = other.data;
    }
};

void fn_7100ffaf2c(void* dst, const void* src) {
    base::refl_IterValueMove<UnkTU2640PathMoveElem>(dst, src);
}
