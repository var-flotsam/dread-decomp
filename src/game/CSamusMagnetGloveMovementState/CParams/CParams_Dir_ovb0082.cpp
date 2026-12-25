// In the CSamusMagnetGloveMovementState::CParams unit: fn_71009a9628 derives from a direction the 2D push
// (fn_71009ecf34's sample), the reversed direction, its rotation (fn_710007a7f0) and the id of the animation to
// use (from the game manager's id table while the flag at +0x7e4 is set).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSamusInputMovement.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkMagnetDirOut_ovb0082 {
    f32 x;
    UnkWordFloat y;
};

struct UnkMagnetDirState_ovb0082 {
    u8 pad_0x0[0x38];
    UnkSamusInputMovement* samus;  // 0x38
};

struct UnkGameManagerIdTableEntry_ovb0082 {
    u8 pad_0x0[0x30];
    u64 hash;
};

void fn_71009a9628(UnkMagnetDirState_ovb0082* self, const base::math::Vector3* dir, UnkMagnetDirOut_ovb0082* out_2d,
                   base::math::CVector3D* out_back, base::math::Vector3* out_rot, ActionInsertRequest* request) {
    UnkSamusInputSample sample;
    sample = {};
    fn_71009ecf34(self->samus, &sample, false);
    out_2d->x = -(sample.x * dir->x);
    out_2d->y = sample.y;
    *out_back = {-dir->x, -dir->y, -dir->z};
    *out_rot = fn_710007a7f0(base::math::Vector3(-dir->x, -dir->y, -dir->z));
    if (self->samus->field_0x7e4)
        request->action = reinterpret_cast<UnkGameManagerIdTableEntry_ovb0082*>(GameManagerIdTable().field_0x1570.data)->hash;
    else
        request->action = 0xe89744df5df60463;
}
