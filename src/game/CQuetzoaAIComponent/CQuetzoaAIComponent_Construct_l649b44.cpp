// CQuetzoaAIComponent's unit: the component's constructor without the final virtual call. Runs the
// base constructor and two member constructors, builds two callback sets and clears its fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/CAbilityGhostAura.h"
#include "game/CBossAIComponent.h"
#include "game/CQuetzoaAIComponent.h"
#include "game/CQuetzoaChargeAttack.h"
#include "game/CQuetzoaEnergyWaveAttack.h"
#include "game/UnkQuetzoaAI.h"
#include "types.h"

void fn_7100649b44(UnkQuetzoaAI_l649b44* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a5a240 + 2;
    fn_7100643e98(self->field_0x149a0);
    fn_7100645370(self->field_0x149e0);
    self->field_0x14a20 = 0;
    self->field_0x14a28 = 0;
    new (&self->field_0x14a30) UnkCallbackElem_l649b44();
    new (&self->field_0x14a78) UnkCallbackElem_l649b44();
    self->field_0x14ac0[0] = 0;
    self->field_0x14ac0[1] = 0;
    self->field_0x14ac0[2] = 0;
    self->field_0x14ac0[3] = 0;
    self->field_0x14ae0 = 0;
    self->field_0x14ae8 = 0;
    self->field_0x14af4 = 0;
    self->field_0x14af8 = 0;
    self->field_0x14afc = 0;
    self->field_0x14b00.vtable = g_unk_7101a22d48 + 2;
    self->field_0x14b00.field_0x8 = 0;
    self->field_0x14b00.field_0x10 = 0;
    self->field_0x14b00.field_0x18 = 0;
}
