// A path query (tools/tu_map.py unit 1130, no class name), next to UnkNavPathQuery_b50.cpp's
// fn_7100707c80: whether the path is finished. False without the object at +0x10 or when its
// vf_0x80 says no; true when the current node index (+0x37fc8) is past the path list (+0x12ac8, its
// vf_0x28) or the node (0x120-byte entries at +0x12ad4) lacks either link.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/navmesh/UnkSelf_nq41.h"
#include "types.h"

bool fn_7100707d28(char* self_) {
    UnkSelf_nq41* self = reinterpret_cast<UnkSelf_nq41*>(self_);
    UnkPathOwner_b67a4d* owner = self->owner;
    if (!owner || !owner->IsActive())
        return false;
    u32* index = &self->field_0x37fc8;
    UnkPathList_b67a4* list = &self->path_0x12ab8.field_0x10;
    if (*index >= list->vf_5())
        return true;
    u32 i = *index;
    UnkPathNode_b67a4* nodes = list->nodes;
    if (nodes[i].field_0x1a == -1)
        return true;
    return nodes[i].field_0x36 == -1;
}
