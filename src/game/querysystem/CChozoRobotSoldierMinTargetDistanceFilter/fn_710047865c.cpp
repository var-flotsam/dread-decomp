// Constructor of a query-system parameter named "CRS_MIN_TARGET_DIST": runs the base constructor, sets the vtable
// and names the parameter with the string id built from its tag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkQueryParam.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a395c8[];
void CMinTargetDistanceFilter_Construct(UnkQueryParam* self);

void fn_710047865c(UnkQueryParam* self) {
    CMinTargetDistanceFilter_Construct(self);
    self->vtable = &g_unk_7101a395c8[2];
    self->field_0x8.ReleaseAndTake(CStrId("CRS_MIN_TARGET_DIST", true));
}
