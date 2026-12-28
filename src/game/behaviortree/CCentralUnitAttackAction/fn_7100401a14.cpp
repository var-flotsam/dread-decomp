// Starts the central unit's reaction: -1 request id gives 6, otherwise the central unit AI
// component of the owner at 0x18 (when it is one) is handed to fn_7100405854, which gives 5.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::reflection::CClass;

struct UnkAIComponent_401a14 {
    virtual const CClass* vf_0x0();
};
struct UnkOwner_401a14 {
    u8 unk_0x0[0x240];
    UnkAIComponent_401a14* component;
};
struct UnkSelf_7100401a14 {
    u8 unk_0x0[0x18];
    UnkOwner_401a14* owner;
    u8 unk_0x20[0xc];
    s32 field_0x2c;
};

// As its definition (src/game/CCentralUnitAIComponent/fn_7100405854.cpp) has it.
struct UnkCentralUnitAI_l405854;
bool fn_7100405854(UnkCentralUnitAI_l405854* self, u32 index);

u32 fn_7100401a14(UnkSelf_7100401a14* self) {
    if (self->field_0x2c < 0)
        return 6;
    UnkAIComponent_401a14* component = self->owner->component;
    UnkAIComponent_401a14* found = nullptr;
    if (component && fn_710009d50c(component->vf_0x0(), fn_71004030f4()))
        found = component;
    fn_7100405854(reinterpret_cast<UnkCentralUnitAI_l405854*>(found), self->field_0x2c);
    return 5;
}
