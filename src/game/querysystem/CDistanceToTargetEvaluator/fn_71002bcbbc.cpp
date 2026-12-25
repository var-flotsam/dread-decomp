// Constructor of a query-system parameter named "DTGT": runs the base constructor, sets the vtable, initialises its fields
// and names the parameter with the string id built from its tag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkQueryParam.h"
#include "game/querysystem/CEvaluator.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a212d8[];

void fn_71002bcbbc(UnkQueryParam* self) {
    fn_71002b7fb0(self);
    self->vtable = &g_unk_7101a212d8[2];
    self->field_0x20 = -1.0f;
    self->field_0x24 = -1.0f;
    self->field_0x8.ReleaseAndTake(CStrId("DTGT", true));
}
