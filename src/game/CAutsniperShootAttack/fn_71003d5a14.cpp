// Applies the pending mode at 0x54 (unless the state at 0x50 is 4 to 6 and `force` is clear):
// mode 2 sends a message through the object at 0x220 of the owner, any other mode hands the
// vector at 0x7c to fn_71003d5450.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/CAutsniperShootAttack.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkVec3_71003d5a14 {
    u32 x, y, z;
};
struct UnkSelf_71003d5a14 {
    u8 unk_0x0[8];
    UnkActor* owner;
    u8 unk_0x10[0x40];
    u32 state;
    u32 mode;
    u8 unk_0x58[0x24];
    UnkVec3_71003d5a14 field_0x7c;
};

// Takes the pending mode and acts on it.
static inline void ApplyMode(UnkSelf_71003d5a14* self) {
    UnkVec3_71003d5a14 v;
    u32 mode = self->mode;
    if (!mode)
        return;
    self->mode = 0;
    if (mode == 2) {
        fn_710117abfc(self->owner->field_0x220, 0, g_unk_71726bf850, 0xf4061ff25a2163d6);
        return;
    }
    v.x = self->field_0x7c.x;
    v.y = self->field_0x7c.y;
    v.z = self->field_0x7c.z;
    fn_71003d5450(self, &v, 0);
}

void fn_71003d5a14(UnkSelf_71003d5a14* self, bool force) {
    if (self->state < 4 || self->state > 6)
        ApplyMode(self);
    else if (force)
        ApplyMode(self);
}
