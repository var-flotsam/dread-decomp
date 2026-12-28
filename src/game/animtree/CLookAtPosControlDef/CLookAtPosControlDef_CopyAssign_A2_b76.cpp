// animtree::CLookAtPosControlDef's copy assignment (fn_0x48 of its reflected class,
// src/reflection/animtree_CLookAtPosControlDef.cpp): the two string ids of the CBoneControlDef base (+0x8, +0x10)
// with CStrId's copy assignment, then the plain values from +0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/animtree/CLookAtPosControlDef.h"
#include "types.h"

void* fn_71002e7788(void* dst, const void* src) {
    auto* self = static_cast<animtree::CLookAtPosControlDef*>(dst);
    const auto* other = static_cast<const animtree::CLookAtPosControlDef*>(src);
    if (self != other)
        *self = *other;
    return self;
}
