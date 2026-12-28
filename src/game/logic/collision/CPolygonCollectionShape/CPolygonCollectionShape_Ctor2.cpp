// game::logic::collision::CPolygonCollectionShape unit: a second constructor of the shape (as
// fn_7100d62b04 in src/game/logic/collision/CPolygonCollectionShape.cpp): the shape base
// (fn_7100d6bfd8), the vtable, the polygon list at +0xa8 (fn_7100123eb4), a cleared flag and an empty
// array with allocation flags 7.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU109.h"
#include "game/UnkTileOutlineList.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/logic/collision/CShape.h"
#include "types.h"

struct UnkPolygonCollectionShapeView2 {
    char* vtable;
    u8 base_0x8[0xa0];
    UnkTileOutlineList outlines;
    bool field_0xe8;
    base::global::CRntVector<u64> field_0xf0;
};
static_assert(__builtin_offsetof(UnkPolygonCollectionShapeView2, field_0xf0) == 0xf0, "layout");

void fn_7100d66568(void* block) {
    UnkPolygonCollectionShapeView2* self = static_cast<UnkPolygonCollectionShapeView2*>(block);
    fn_7100d6bfd8(self);
    self->vtable = g_unk_7101aa8b80 + 0x10;
    fn_7100123eb4(&self->outlines);
    self->field_0xe8 = false;
    new (&self->field_0xf0) base::global::CRntVector<u64>(7);
}
