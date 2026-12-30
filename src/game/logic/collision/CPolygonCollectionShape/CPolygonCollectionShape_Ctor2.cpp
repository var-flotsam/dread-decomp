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
#include "game/logic/collision/UnkPolygonCollectionShape_b42a3.h"

void fn_7100d66568(void* block) {
    UnkPolygonCollectionShape_b42a3* self = static_cast<UnkPolygonCollectionShape_b42a3*>(block);
    fn_7100d6bfd8(self);
    self->vtable = g_unk_7101aa8b80 + 0x10;
    fn_7100123eb4(reinterpret_cast<UnkTileOutlineList*>(self->field_0xa8));
    self->field_0xe8 = false;
    new (&self->field_0xf0) base::global::CRntVector<UnkPolygonElem_b42a3*>(7);
}
