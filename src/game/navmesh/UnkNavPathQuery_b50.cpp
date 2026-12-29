// A path query (tools/tu_map.py unit 1130, no class name). fn_7100707c80: whether the current
// path node (index at +0x37fc8 into 0x120-byte entries at +0x12ad4) has both links set, when the
// path at +0x12ac0 is active.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/navmesh/UnkSelf_nq41.h"
#include "types.h"

bool fn_7100707c80(char* self_) {
    UnkSelf_nq41* self = reinterpret_cast<UnkSelf_nq41*>(self_);
    if (self->path_0x12ab8.field_0x8) {
        u32* index = &self->field_0x37fc8;
        UnkPathList_b67a4* list = &self->path_0x12ab8.field_0x10;
        if (*index < list->vf_5()) {
            u32 i = *index;
            UnkPathNode_b67a4* nodes = list->nodes;
            if (nodes[i].field_0x1a != -1)
                return nodes[i].field_0x36 != -1;
        }
    }
    return false;
}
