// CProjectileMovement (unit 1623 of tools/tu_map.py, the name from reflection): the velocity is the
// direction (+0x40) times the speed (virtual slot 0x2f8) scaled by +0x7c, stored at +0x4b8. When
// the object at +0x5c8 has its flag (+0x130) set, the speed and the direction's absolute y and x
// are also kept (+0x5c0, +0x5b8, +0x5bc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/CCharClassProjectileMovement.h"
#include "reflected/CProjectileMovement.h"
#include "types.h"

struct UnkProjectileMovement;

void fn_7100ac64cc(UnkProjectileMovement* self_) {
    auto* self = reinterpret_cast<CProjectileMovement*>(self_);
    f32 speed = (*reinterpret_cast<f32 (***)(CProjectileMovement*)>(self))[0x2f8 / 8](self) * self->speed;
    f32 x = self->direction.x;
    f32 y = self->direction.y;
    f32 z = self->direction.z;
    f32 vx = x * speed;
    f32 vy = speed * y;
    f32 vz = speed * z;
    self->projectile_velocity.x = vx;
    self->projectile_velocity.y = vy;
    self->projectile_velocity.z = vz;
    if (self->projectile_movement_def && self->projectile_movement_def->bAutoCalculateSpeedForParabola) {
        self->launch_speed = speed;
        self->launch_dir_y = __builtin_fabsf(y);
        self->launch_dir_x = __builtin_fabsf(x);
    }
}
