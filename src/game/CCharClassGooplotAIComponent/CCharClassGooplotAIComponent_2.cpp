// A second constructor in the CCharClassGooplotAIComponent unit, like fn_7100599434
// (CCharClassGooplotAIComponent.cpp) without the post-construction virtual call: the base
// constructor fn_7100416db8, the vtable, the members at +0x510 and +0x600, the float at +0x3ac set
// to pi.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassBehaviorTreeAIComponent.h"
#include "game/CCharClassGooplotAIComponent.h"
#include "game/CCharClassGooplotJumpAttack.h"
#include "game/CCharClassGooplotUndoJumpAttack.h"
#include "reflected/CCharClassGooplotAIComponent.h"
#include "types.h"

// Declared as src/game/CCharClassGooplotAIComponent/CCharClassGooplotAIComponent.cpp does.
struct UnkObject_7100416db8;

struct UnkGooplotDef2;

void fn_7100599150(UnkGooplotDef2* self_) {
    auto* self = reinterpret_cast<CCharClassGooplotAIComponent*>(self_);
    fn_7100416db8(reinterpret_cast<UnkObject_7100416db8*>(self));
    *reinterpret_cast<void***>(self) = g_unk_7101a4cfa8 + 2;
    fn_71005931d8(&self->oGooplotJumpAttackDef);
    fn_7100593de8(&self->oGooplotUndoJumpAttackDef);
    self->aim_angle_range = 3.14159274f;
}
