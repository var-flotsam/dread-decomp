// Node routine that calls fn_710047ba88, fn_710047c6b4, fn_710047d830, fn_710047e698, fn_710047f4d4, fn_7100480114, fn_7100497584, sets its vtable and makes a virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CCharClassChozoWarriorAIComponent.h"
#include "game/CCharClassChozoWarriorXAIComponent.h"
#include "game/CCharClassChozoWarriorXChangeWallAttack.h"
#include "game/CCharClassChozoWarriorXGlaiveSpinAttack.h"
#include "game/CCharClassChozoWarriorXLandAttack.h"
#include "game/CCharClassChozoWarriorXSpitAttack.h"
#include "game/CCharClassChozoWarriorXUltimateGrabAttack.h"
#include "game/CCharClassChozoWarriorXWallClimbAttack.h"
#include "game/UnkChozoWarriorCharClass.h"
#include "reflected/CCharClassChozoWarriorXAIComponent.h"
#include "types.h"

using base::global::CStrId;

// The Chozo Warrior X's char class: the Chozo Warrior's, with its own attack definitions after it.
struct UnkChozoWarriorXCharClass_48da20 : UnkChozoWarriorCharClass {};

void fn_710048da20(UnkChozoWarriorXCharClass_48da20* self) {
    fn_7100497584(self);
    self->vtable = &g_unk_7101a3b748[2];
    auto* char_class = reinterpret_cast<CCharClassChozoWarriorXAIComponent*>(self);
    fn_710047c6b4(reinterpret_cast<char*>(&char_class->oChozoWarriorXGlaiveSpinAttackDef));
    fn_7100480114(reinterpret_cast<char*>(&char_class->oChozoWarriorXWallClimbAttackDef));
    fn_710047d830(reinterpret_cast<char*>(&char_class->oChozoWarriorXLandAttackDef));
    fn_710047ba88(reinterpret_cast<char*>(&char_class->oChozoWarriorXChangeWallAttackDef));
    fn_710047e698(reinterpret_cast<char*>(&char_class->oChozoWarriorXSpitAttackDef));
    fn_710047f4d4(reinterpret_cast<char*>(&char_class->oChozoWarriorXUltimateGrabAttackDef));
    reinterpret_cast<void (*)(UnkChozoWarriorXCharClass_48da20*)>(self->vtable[3])(self);
}
