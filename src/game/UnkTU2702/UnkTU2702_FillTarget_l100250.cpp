// Unit 2702 (hint CAIComponent): unless the owner's target is held (its +0x200 object answers
// fn_7100979ef0, or it has a climbing track), writes the target's position to `out`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU55.h"
#include "types.h"

struct UnkTarget_l100250 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x198];
    void* field_0x200;
    u8 pad_0x208[0x18];
    UnkAnimationComponent* field_0x220;
};

struct UnkOut_l100250 {
    u16 field_0x0;
    u8 field_0x2;
    u8 pad_0x3;
    u8 field_0x4[1];
};

struct UnkSelf_l100250 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

void fn_7101100250(UnkSelf_l100250* self, UnkOut_l100250* out) {
    UnkActor* owner = self->owner;
    UnkTarget_l100250* target = owner ? reinterpret_cast<UnkTarget_l100250*>(fn_7100d7c990(owner)) : nullptr;
    if (target) {
        void* tracked = target->field_0x200;
        UnkAnimationComponent* animation = target->field_0x220;
        bool held = false;
        if (tracked)
            held = fn_7100979ef0(tracked);
        if ((animation != nullptr) & !held)
            held |= fn_710117b348(animation, fn_7100cf25d8());
        if (held)
            return;
    }
    const base::math::Vector3 position(target->x, target->y, target->z);
    fn_710007b444(out->field_0x4, reinterpret_cast<const UnkVec3*>(&position));
    out->field_0x2 = 0xff;
    out->field_0x0 = 0xffff;
}
