// CHydrogigaTongueSwirlAttack: its init with the AI component's class data (fn_71005b7910): the
// CHydrogigaAttack init with CCharClassHydrogigaTongueSwirlAttack, then the id "C01_Tentacle".
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../CHydrogigaTentacleBashAttack/UnkHydrogigaAttackInit.h"
#include "base/reflection/UnkClassGetters.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

void CHydrogigaTongueSwirlAttack_InitFromCharClass(UnkHydrogigaAttack* self, ReflectedObject* arg) {
    InitHydrogigaAttack<fn_71005b2544>(self, arg);
    PushMove(&self->field_0x28, CStrId("C01_Tentacle", true));
}
