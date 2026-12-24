// CInputComponent: has the input ignored for an id, or no longer for it (fn_7100872460). Optionally resets
// first (fn_7100872268), then adds the id to the ignore list at +0xad0 (fn_710086f870) when `ignore`, else
// takes it off (fn_7100870150). Names and layouts are placeholders.
#include "game/CInputComponent.h"
#include "game/UnkInputComponent.h"
#include "game/UnkTU1325.h"
#include "types.h"

void fn_7100872460(UnkInputComponent* self, bool ignore, bool reset, void* arg) {
    if (reset)
        fn_7100872268(self);
    if (ignore)
        fn_710086f870(self->field_0xad0, arg);
    else
        fn_7100870150(self->field_0xad0, arg);
}
