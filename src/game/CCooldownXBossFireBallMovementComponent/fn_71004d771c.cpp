// With the flag at 0x5d8 set, notifies the cooldown X boss AI component of the owner at 0x230
// (when it is one), then fn_7100232c68 on the object at 0x30, and forwards all arguments to
// fn_7100ac4c04; otherwise false.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCooldownXBossAIComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::reflection::CClass;

struct UnkAIComponent_71004d771c {
    virtual const CClass* vf_0x0();
};
struct UnkOwnerObject_4d771c {
    u8 unk_0x0[0x240];
    UnkAIComponent_71004d771c* component;
};
struct UnkOwner_71004d771c {
    u8 unk_0x0[0x10];
    UnkOwnerObject_4d771c* object;
};
struct UnkSelf_71004d771c {
    u8 unk_0x0[0x30];
    void* field_0x30;
    u8 unk_0x38[0x1f8];
    UnkOwner_71004d771c* owner;
    u8 unk_0x238[0x3a0];
    u32 field_0x5d8;
};

bool fn_7100ac4c04(UnkSelf_71004d771c* self, void* a1, void* a2, void* a3, void* a4, void* a5);

bool fn_71004d771c(UnkSelf_71004d771c* self, void* a1, void* a2, void* a3, void* a4, void* a5) {
    if (!self->field_0x5d8)
        return false;
    if (self->owner && self->owner->object) {
        UnkAIComponent_71004d771c* component = self->owner->object->component;
        if (component && fn_710009d50c(component->vf_0x0(), fn_71004cf318()))
            // The component is the boss AI and the object at 0x30 the actor, as fn_71004d43dc reads them.
            fn_71004d43dc(reinterpret_cast<UnkCooldownXBossAI_l4d43dc*>(component),
                          static_cast<UnkCooldownActor_l4d43dc*>(self->field_0x30));
    }
    fn_7100232c68(self->field_0x30);
    return fn_7100ac4c04(self, a1, a2, a3, a4, a5);
}
