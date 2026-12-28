// Constructor of a query-system parameter named "LINE_OF_FIRE": runs the base constructor, sets the vtable
// and names the parameter with the string id built from its tag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkQueryParam.h"
#include "game/querysystem/CFilter.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a39598[];

void fn_7100477f58(UnkQueryParam* self) {
    CFilter_Construct(self);
    self->vtable = &g_unk_7101a39598[2];
    self->field_0x8.ReleaseAndTake(CStrId("LINE_OF_FIRE", true));
}
