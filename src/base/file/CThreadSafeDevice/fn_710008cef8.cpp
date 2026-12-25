// The CThreadSafeDevice unit's copy of the file cache set's set-up (base/file/UnkFileCacheSet.h),
// with nodes of 0x20 bytes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/UnkFileCacheSet.h"

void fn_710008cef8(UnkFileCacheSet* self, u32 buckets, u32 nodes) {
    UnkFileCacheSetSetUp<0x20>(self, buckets, nodes);
}
