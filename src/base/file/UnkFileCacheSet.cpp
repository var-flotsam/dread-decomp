// The CFileCacheDevice unit's chained hash set (base/file/UnkFileCacheSet.h): setting up its storage,
// with nodes of 0x18 bytes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/UnkFileCacheSet.h"

void fn_7100086510(UnkFileCacheSet* self, u32 buckets, u32 nodes) {
    UnkFileCacheSetSetUp<0x18>(self, buckets, nodes);
}

// Identical copies: fn_7100085930, fn_71000a5460, fn_7101194c84, fn_7101194e50, fn_710119501c.
void fn_7100085930(UnkFileCacheSet* self, u32 buckets, u32 nodes) {
    UnkFileCacheSetSetUp<0x18>(self, buckets, nodes);
}
void fn_71000a5460(UnkFileCacheSet* self, u32 buckets, u32 nodes) {
    UnkFileCacheSetSetUp<0x18>(self, buckets, nodes);
}
void fn_7101194c84(UnkFileCacheSet* self, u32 buckets, u32 nodes) {
    UnkFileCacheSetSetUp<0x18>(self, buckets, nodes);
}
void fn_7101194e50(UnkFileCacheSet* self, u32 buckets, u32 nodes) {
    UnkFileCacheSetSetUp<0x18>(self, buckets, nodes);
}
void fn_710119501c(UnkFileCacheSet* self, u32 buckets, u32 nodes) {
    UnkFileCacheSetSetUp<0x18>(self, buckets, nodes);
}
