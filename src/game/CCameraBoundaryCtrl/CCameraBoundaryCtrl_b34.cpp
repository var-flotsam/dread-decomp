// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraComponent.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkCameraBoundaryOwner_b34 {
    u8 unk_0x0[0x10];
    CCameraComponent* data;
};

static inline CCameraComponent* GetData(UnkCameraBoundaryOwner_b34* owner) {
    return owner ? owner->data : nullptr;
}

struct CCameraBoundaryCtrl {
    u8 unk_0x0[0xb0];
    UnkCameraBoundaryOwner_b34* owner;
    u8 unk_0xb8[0x8];
    f32 field_0xc0;
};

void fn_710076438c(CCameraBoundaryCtrl* self, f32 dt, bool) {  // the bool its callers pass is not read
    UnkCameraBoundaryOwner_b34* owner = self->owner;
    f32 value = owner->data->timed_interp_time;
    if (value > 0.0f)
        fn_71010e63ec(GetData(owner), reinterpret_cast<UnkCamTarget_ovb5*>(self), self->field_0xc0, 4.0f, dt);
}
