// CHydrogigaMaelstormAttack: its init with the AI component's class data (fn_71005b4998): the
// CHydrogigaAttack init with CCharClassHydrogigaMaelstormAttack, then the ids "L01_Tentacle",
// "L02_Tentacle", "R01_Tentacle" and "R02_Tentacle".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../CHydrogigaTentacleBashAttack/UnkHydrogigaAttackInit.h"
#include "base/reflection/UnkClassGetters.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

void CHydrogigaMaelstormAttack_InitAndAddTentacleIds(UnkHydrogigaAttack* self, ReflectedObject* arg) {
    InitHydrogigaAttack<fn_71005ad6a4>(self, arg);
    PushMove(&self->field_0x28, CStrId("L01_Tentacle", true));
    PushMove(&self->field_0x28, CStrId("L02_Tentacle", true));
    PushMove(&self->field_0x28, CStrId("R01_Tentacle", true));
    PushMove(&self->field_0x28, CStrId("R02_Tentacle", true));
}
