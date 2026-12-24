// Destructor of a pair of a file-path id and an object over the 0x58-byte base (fn_7100016f88):
// the object restores its vtable, clears (fn_7100da0870) and frees its array, releases its own
// file-path id and runs the base destructor; then the outer id is released. Three identical
// copies. Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CLightsDef.h"
#include "game/UnkBase_0x58.h"
#include "game/UnkClearedArray_untyped.h"
#include "types.h"

struct UnkClearedArray;

struct UnkPathArrayObj : UnkBase_0x58 {
    base::UnkStrIdMemberOf<g_file_path_pool> path;
    UnkClearedArray array;

    ~UnkPathArrayObj() { vtable = &g_unk_7101aa9140[2]; }
};

struct UnkPathObjPair {
    base::UnkStrIdMemberOf<g_file_path_pool> path;
    UnkPathArrayObj obj;

    __attribute__((always_inline)) ~UnkPathObjPair() {}
};

void fn_7100e0ccf8(UnkPathObjPair* self) { self->~UnkPathObjPair(); }
void fn_7100e0d204(UnkPathObjPair* self) { self->~UnkPathObjPair(); }
void fn_7100e0da38(UnkPathObjPair* self) { self->~UnkPathObjPair(); }
