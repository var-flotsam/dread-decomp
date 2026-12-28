// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct CThermalDeviceComponent {
    u8 unk_0x0[0x590];
    base::global::StringPoolEntry* name;  // a CStrId's data
};

void* fn_7100a9f65c(CThermalDeviceComponent* self);

// While the id at +0x590 is still the empty string, defers to fn_7100a9f65c; else returns the id.
void* CThermalDeviceComponent_GetUseEndAction(CThermalDeviceComponent* self) {
    if (self->name != &g_string_pool->empty)
        return &self->name;
    return fn_7100a9f65c(self);
}
