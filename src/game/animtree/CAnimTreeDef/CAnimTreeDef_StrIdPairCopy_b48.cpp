// animtree::CAnimTreeDef unit (tools/tu_map.py): the copy constructor of a pair of string ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkStrIdPair.h"
#include "base/global/CStrId.h"

using base::global::CStrId;

struct UnkAnimTreeStrIdPair;

void fn_71002db084(UnkAnimTreeStrIdPair* to, const UnkAnimTreeStrIdPair* from) {
    auto* self = reinterpret_cast<UnkStrIdPair*>(to);
    auto* other = reinterpret_cast<const UnkStrIdPair*>(from);
    new (&self->first) CStrId(other->first);
    new (&self->second) CStrId(other->second);
}
