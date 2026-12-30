// Unit 2666 (lua_bind): walks the actor definition factory's chained hash map from its first used
// bucket to the end; the logging the walk fed is compiled out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObject_7101194438.h"
#include "game/UnkTU344.h"
#include "types.h"

namespace lua_bind {
u32 PrintCharClasses() {
    UnkObject_7101194438* factory = reinterpret_cast<UnkObject_7101194438*>(g_unk_71726a0220);
    UnkHashCursor_7101194438 cur = {factory, factory->bucket, factory->node};
    for (; cur.node; cur.Next()) {
    }
    return 0;
}
}  // namespace lua_bind
