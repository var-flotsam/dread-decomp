// Constructor of a query-system parameter named "MIN_TARGET_DIST": runs the base constructor, sets the vtable, initialises its fields
// and names the parameter with the string id built from its tag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkQueryParam.h"
#include "game/querysystem/CFilter.h"
#include "game/querysystem/CMinTargetDistanceFilter.h"
#include "types.h"

using base::global::CStrId;

void CMinTargetDistanceFilter_Construct(UnkQueryParam* self) {
    CFilter_Construct(self);
    self->vtable = &g_unk_7101a21498[2];
    self->field_0x14 = 0;
    self->field_0x8.ReleaseAndTake(CStrId("MIN_TARGET_DIST", true));
}
