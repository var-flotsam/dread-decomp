// Unit CCharClassLavaPoolComponent: constructor of the lava pool component; runs the base constructor, sets the vtable,
// clears its state and names it "Lava Pool".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassLavaPoolComponent.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/UnkLavaPoolComponent_71008fbb64.h"
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/UnkTU0.h"
#include "base/UnkPooledStrId.h"

struct UnkWaterPoolComponent_b53;

void fn_71008fd1e0(Unk2_71008fbb64* self);

void fn_71008fbb64(UnkLavaPoolComponent_71008fbb64* self) {
    fn_71009000bc(reinterpret_cast<UnkWaterPoolComponent_b53*>(self));
    self->field_0xc90[0] = 0.0f;
    self->field_0xc90[1] = 0.0f;
    self->field_0x0 = &g_unk_7101a80778[2];
    self->field_0xc90[2] = 0.0f;
    self->field_0xc90[3] = 0.0f;
    self->field_0xc90[4] = 0.0f;
    self->field_0xca8 = nullptr;
    fn_71008fd1e0(&self->field_0xcc8);
    self->field_0xb78.ReleaseAndTake(base::global::CStrId("Lava Pool", true));
    self->field_0xb74 = 0x100000;
    self->field_0xae1 = true;
    self->field_0xadc = 2;
    self->field_0xbe0 = true;
    self->field_0xae9 = true;
    self->field_0xcbc = 2.0f;
    self->field_0xcb0 = false;
    self->field_0xcb1 = Unk0_71008fbb64();
    self->field_0xcb4 = 0;
}
