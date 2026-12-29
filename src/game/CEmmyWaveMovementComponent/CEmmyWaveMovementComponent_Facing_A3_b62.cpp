// CEmmyWaveMovementComponent unit: fn_7100502998 answers whether the player lies ahead of the movement's
// direction (+0x40): the 2D dot product of that direction and the owner-to-player offset is not negative.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkPlayer;

struct UnkWaveMovement_b62a3 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x8];
    base::math::CVector3D dir;
};

bool fn_7100502998(UnkWaveMovement_b62a3* self) {
    base::math::CVector2D dir;
    fn_710007b430(&dir, &self->dir);
    auto* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    UnkActor* owner = self->owner;
    base::math::CVector2D off;
    f32 px = player->field_0x44, py = player->field_0x54, pz = player->field_0x64;
    f32 ox = owner->field_0x44, oy = owner->field_0x54, oz = owner->field_0x64;
    base::math::CVector3D d = {px - ox, py - oy, pz - oz};
    fn_710007b430(&off, &d);
    return !(Dot(dir, off) < 0.0f);
}
