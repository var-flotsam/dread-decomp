// Unit 2177: one step of a search over nodes: takes the first open node not looked at yet, expands it
// (fn_7100c72708), then adds the newest open node to the path unless the path passes there already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2177.h"
#include "types.h"

// The first node not looked at yet, now marked; an empty node when there is none.
static inline UnkNode_lc75684 TakeNext_lc71edc(UnkNodeList_lc75684& nodes) {
    for (UnkNode_lc75684& node : nodes) {
        if (!node.visited) {
            node.visited = true;
            return node;
        }
    }
    return UnkNode_lc75684();
}

bool fn_7100c71edc(UnkNodeSearch_lc75684* self) {
    UnkNode_lc75684 next = TakeNext_lc71edc(self->open);
    bool found = reinterpret_cast<bool (*)(UnkNodeSearch_lc75684*, UnkNode_lc75684)>(&fn_7100c72708)(self, next);
    UnkNode_lc75684& last = self->open.Last();
    if (!self->path.Contains(last))
        self->path.AddOnce(last);
    return found;
}
