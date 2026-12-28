// Chozo warrior X ultimate grab: after fn_7100489f3c, with the flag at 0x132 set the owner's
// Chozo warrior X AI component (when the object at 0x240 is one) goes to fn_710048fc80;
// otherwise the object at 0x1d0 (when there is one) gets the tunable duration at 0x2c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassChozoWarriorXUltimateGrabAttack.h"
#include "game/CChozoWarriorXAIComponent.h"
#include "game/CChozoWarriorXUltimateGrabAttack.h"
#include "game/CLifeComponent.h"
#include "types.h"

using base::reflection::CClass;

struct UnkAIComponent_7100489ea0 {
    virtual const CClass* vf_0x0();
};
struct UnkOwner_7100489ea0 {
    u8 unk_0x0[0x1d0];
    void* field_0x1d0;
    u8 unk_0x1d8[0x68];
    UnkAIComponent_7100489ea0* component;
};
struct UnkSelf_7100489ea0 {
    u8 unk_0x0[8];
    UnkOwner_7100489ea0* owner;
    u8 unk_0x10[0x122];
    u8 field_0x132;
};
struct UnkTunable_7100489ea0 {
    u8 unk_0x0[0x2c];
    f32 field_0x2c;
};

void fn_7100489ea0(UnkSelf_7100489ea0* self) {
    fn_7100489f3c(self);
    if (self->field_0x132) {
        UnkAIComponent_7100489ea0* component = self->owner->component;
        if (component) {
            UnkAIComponent_7100489ea0* found =
                fn_710009d50c(component->vf_0x0(), fn_710048db44()) ? component : nullptr;
            fn_710048fc80(found);
        } else {
            fn_710048fc80(nullptr);
        }
    } else if (self->owner->field_0x1d0) {
        fn_7101160348(self->owner->field_0x1d0, g_tunable_char_class_chozo_warrior_x_ultimate_grab_attack.field_0x2c);
    }
}
