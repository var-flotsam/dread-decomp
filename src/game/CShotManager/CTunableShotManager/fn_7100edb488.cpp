// Constructor of a block of eight file-path ids (a copy of fn_7100eda600 for another type), each set
// to the pool's empty id, creating the pool first if needed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "game/UnkEmptyPathId.h"
#include "game/UnkPathIds_0x40.h"
#include "types.h"

using base::global::StringPoolEntry;

void fn_7100edb488(UnkPathIds_0x40* self) {
    new (self) UnkPathIds_0x40;
}
