// animtree::CBoneControlDef unit (tools/tu_map.py, the name from reflection): the in-place constructor its
// reflection descriptor points to (fn_0x28), value-initialised (the whole object is cleared first): the base
// (vtable g_unk_7101a21718, the empty string id copied to +0x8, as
// src/game/animtree/CSamusLegsBoneControlDef/CSamusLegsBoneControlDef_Ctor_b67a2.cpp), then this class's vtable
// and a second, default string id at +0x10 (the pool is created first if there is none). Defined under the
// `void()` symbol src/reflection/animtree_CBoneControlDef.cpp declares.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/animtree/CAnimatedNodeDef.h"
#include "game/animtree/CBoneControlDef.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkBoneControlDef_A2_b76 {
    char* vtable;
    CStrId name;          // 0x8
    StringPoolEntry* bone;  // 0x10
    u64 field_0x18;
    u64 field_0x20;
};

void fn_71002e1ad4_A2_b76(UnkBoneControlDef_A2_b76* self) asm("_Z13fn_71002e1ad4v");
void fn_71002e1ad4_A2_b76(UnkBoneControlDef_A2_b76* self) {
    self->vtable = nullptr;
    self->name.data = nullptr;
    self->bone = nullptr;
    self->field_0x18 = 0;
    self->field_0x20 = 0;
    self->vtable = reinterpret_cast<char*>(g_unk_7101a21718) + 0x10;
    new (&self->name) CStrId(base::global::CStrId::Empty());
    self->vtable = reinterpret_cast<char*>(g_unk_7101a21af8) + 0x10;
    self->bone = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->bone = &g_string_pool->empty;
}
