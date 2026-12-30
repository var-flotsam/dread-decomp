#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkPolygonElem_b42a3;

// CPolygonCollectionShape as its copy and move constructors build it (vtable g_unk_7101aa8b80 + 0x10): the
// members after the base shape fn_7100d6c0e4 copies (UnkPolygonShape_ee29a0 in
// game/logic/collision/UnkPolygonShape_ee29a0.h is another view).
struct UnkPolygonCollectionShape_b42a3 {
    void* vtable;
    u8 unk_0x8[0xa0];
    u8 field_0xa8[0x40];
    bool field_0xe8;
    base::global::CRntVector<UnkPolygonElem_b42a3*> field_0xf0;
};
