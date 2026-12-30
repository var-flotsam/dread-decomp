// Constructor of a component in the CMagmaKraidScenarioControllerComponent unit: the component base
// constructor fn_71010c4148, the vtable, two containers at +0x40 and +0x80 (base vtable, empty
// array with step 10 and flags 0xf, final vtable, allocator), then the post-construction virtual
// call (slot 3). The container is laid out as in CAutsharpSpawnPointComponent.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CComponent.h"
#include "game/CMagmaKraidScenarioControllerComponent.h"
#include "game/UnkLinkBuild_7101a33fa0.h"
#include "types.h"

struct UnkStateObject;

struct UnkMagmaKraidScenarioController {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkLink_7101a33fa0 field_0x40;
    UnkLink_7101a33fa0 field_0x80;
};

void fn_7100917dcc(UnkMagmaKraidScenarioController* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a81aa0 + 2;
    BuildLink_7101a33fa0(&self->field_0x40);
    BuildLink_7101a33fa0(&self->field_0x80);
    reinterpret_cast<void (*)(UnkMagmaKraidScenarioController*)>(self->vtable[3])(self);
}
