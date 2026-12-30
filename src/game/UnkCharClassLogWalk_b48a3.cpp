// Unit 2729 (tools/tu_map.py, no name hint), called by lua_bind::LogLoadedCharClasses: walks a
// chained hash map from its first used bucket to its end. The logging the walk fed is compiled out, so
// nothing is stored.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObject_7101194438.h"

struct UnkHashIter_b48a3;
void fn_7101194438(UnkHashIter_b48a3* it) {
    UnkObject_7101194438* object = reinterpret_cast<UnkObject_7101194438*>(it);
    UnkHashCursor_7101194438 cur = {object, object->bucket, object->node};
    for (; cur.node; cur.Next()) {
    }
}
