// Node routine that calls fn_710041a198, fn_71004917d0, fn_71004923f4, fn_71004930c8, sets its vtable, initialises or clears fields and makes a virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CCharClassChozoWarriorAIComponent.h"
#include "game/CCharClassChozoWarriorDeflectorShieldAttack.h"
#include "game/CCharClassChozoWarriorGlaiveSpinAttack.h"
#include "game/CCharClassChozoWarriorGlaiveWalljumpAttack.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkChozoWarriorCharClass.h"
#include "types.h"

using base::global::CStrId;

struct UnkNode_4979dc;

void fn_71004979dc(UnkNode_4979dc* node) {
    auto* self = reinterpret_cast<UnkChozoWarriorCharClass*>(node);
    fn_710041a198(self);
    self->vtable = &g_unk_7101a3cab0[2];
    fn_71004923f4(self->oChozoWarriorGlaiveSpinAttackDef);
    fn_71004930c8(self->oChozoWarriorGlaiveWalljumpAttackDef);
    fn_71004917d0(self->oChozoWarriorDeflectorShieldAttackDef);
    self->bUsesShield = 1;
    self->field_0x4fc = 257;
    self->field_0x409 = 0;
    reinterpret_cast<void (*)(UnkChozoWarriorCharClass*)>(self->vtable[3])(self);
}
