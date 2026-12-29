// game::logic::collision::CCapsuleShape2D's unit: moves the capsule's centre (+0xa8) by `offset`, then
// lets it update (vf_0x80).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkShapeDelta2D;

struct UnkCapsuleShape2D {
    void** vtable;
    u8 pad_0x8[0xa0];
    f32 x;  // 0xa8
    f32 y;  // 0xac

    void vf_0x80() { reinterpret_cast<void (*)(UnkCapsuleShape2D*)>(vtable[0x80 / 8])(this); }
};

void fn_7100d6025c(UnkCapsuleShape2D* self, const UnkShapeDelta2D* offset) {
    auto* delta = reinterpret_cast<const base::math::CVector2D*>(offset);
    self->x = delta->x + self->x;
    self->y = delta->y + self->y;
    self->vf_0x80();
}

// An identical copy (fn_7100d68824).
void fn_7100d68824(UnkCapsuleShape2D* self, const UnkShapeDelta2D* offset) {
    auto* delta = reinterpret_cast<const base::math::CVector2D*>(offset);
    self->x = delta->x + self->x;
    self->y = delta->y + self->y;
    self->vf_0x80();
}
