// Constructor of a query-system parameter named "LOOKAT_TARGET": runs the base constructor, sets the vtable, initialises its fields
// and names the parameter with the string id built from its tag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkQueryParam.h"
#include "game/querysystem/CFilter.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a213d8[];

void fn_71002c2820(UnkQueryParam* self) {
    CFilter_Construct(self);
    self->vtable = &g_unk_7101a213d8[2];
    self->field_0x14 = 0;
    self->field_0x18 = 0;
    self->field_0x1c = 0;
    self->field_0x8.ReleaseAndTake(CStrId("LOOKAT_TARGET", true));
}
