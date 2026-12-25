// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "game/UnkFilePathList_b0248.h"
#include "game/UnkListedPath_b0248.h"
#include "game/UnkRegistryHandler_b0248.h"
#include "game/UnkRegistryNode_b0248.h"
#include "game/UnkRegistryString_b0248.h"
#include "game/UnkRegistry_b0248.h"
#include "game/UnkTU63.h"
#include "types.h"
#include "base/UnkVtableList.h"

using base::UnkStrIdMemberOf;

bool ListRegistryHandlerPathsAtDepth(UnkRegistry_b0248* self, UnkRegistryHandler_b0248* handler, UnkListedPath_b0248* path, u32 depth,
                   UnkFilePathList_b0248* out) {
    if (depth == 0) {
        u32 result = handler->vf_0x80(path, 0, true, 0, out);
        if (result == 0)
            return true;
        if (result != 1 && self->on_error)
            self->on_error(self->context, handler, result);
        return false;
    }
    UnkFilePathList_b0248 children;
    u32 result = handler->vf_0x80(path, 0, true, 0, &children);
    bool ok = false;
    if (result == 0) {
        ok = true;
        for (UnkListedPath_b0248* n = children.head; n; n = n->next) {
            if (!ok)
                break;
            ok = ListRegistryHandlerPathsAtDepth(self, handler, n, depth - 1, out);
        }
    } else if (result != 1 && self->on_error) {
        self->on_error(self->context, handler, result);
    }
    return ok;
}
