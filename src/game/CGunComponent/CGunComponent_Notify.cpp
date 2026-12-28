// CGunComponent: fn_71008409d0 tells the deferred callback set at +0x198 `true`
// (fn_71000303c0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::DeferredCallback;
using base::DeferredSet;

struct UnkGunComponent_8409d0 {
    u8 pad_0x0[0x198];
    DeferredSet<DeferredCallback<bool>> field_0x198;
};

void fn_71008409d0(UnkGunComponent_8409d0* self) {
    bool arg = true;
    fn_71000303c0(&self->field_0x198, &arg);
}
