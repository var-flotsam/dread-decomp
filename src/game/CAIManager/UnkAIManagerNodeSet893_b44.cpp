// A fourth set of 8-byte values like UnkAIManagerNodeSet_b43.cpp's (tools/tu_map.py unit 893; its
// constructor fn_71005cce80 builds the list with room for 10 nodes per block): a vtable, then a
// pooled list of {value, next} nodes (base/UnkNodeOwner.h's layout, with the node list vtables
// g_unk_7101a32660/g_unk_7101a32680). The destructors and the add that skips values already
// present.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNodeSet_b43a1.h"
#include "types.h"

extern void* g_unk_7101a522b8[];  // unit 893's set

struct UnkNodeSet_b44a2;

template <void** SetVtable>
struct UnkNodeSetDeleted_b44a2 : UnkNodeSet_b43a1 {
    ~UnkNodeSetDeleted_b44a2() { Destroy(SetVtable); }
};

void fn_71005ccea4(UnkNodeSet_b44a2* self) {
    reinterpret_cast<UnkNodeSet_b43a1*>(self)->Destroy(g_unk_7101a522b8);
}
void fn_71005ccfa8(UnkNodeSetDeleted_b44a2<g_unk_7101a522b8>* self) {
    self->~UnkNodeSetDeleted_b44a2();
    __builtin_operator_delete(self);
}
void fn_71005cd094(UnkNodeSet_b44a2* self, u64 v) { reinterpret_cast<UnkNodeSet_b43a1*>(self)->Add(v); }
