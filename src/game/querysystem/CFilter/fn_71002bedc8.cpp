// querysystem::CFilter's constructor (unit 383 of tools/tu_map.py, the name from reflection): the
// filters' base. Sets the vtable, names the filter "XXXX" (a placeholder the derived constructors
// replace) and clears the flag at +0x10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkQueryParam.h"
#include "game/querysystem/CFilter.h"
#include "types.h"

using base::global::CStrId;

extern char g_unk_7101a21348[];  // CFilter's vtable

void CFilter_Construct(UnkQueryParam* self) {
    self->vtable = reinterpret_cast<void**>(g_unk_7101a21348 + 0x10);
    new (&self->field_0x8) CStrId("XXXX", true);
    self->field_0x10 = false;
}
