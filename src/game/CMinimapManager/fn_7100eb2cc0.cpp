// The CMinimapManager unit's copy of the file cache set's set-up (base/file/UnkFileCacheSet.h), with
// nodes of 0x1600 bytes: the pooled set src/game/CMinimapManager.cpp keeps at +0xd64210.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/UnkFileCacheSet.h"

void fn_7100eb2cc0(void* self, u32 buckets, u32 nodes) {
    UnkFileCacheSetSetUp<0x1600>(static_cast<UnkFileCacheSet*>(self), buckets, nodes);
}
