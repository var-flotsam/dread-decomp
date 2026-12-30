// A constructor in the CCharClassGooplotAIComponent unit: the base constructor fn_7100416db8, the
// vtable, the members at +0x510 and +0x600 (fn_71005931d8, fn_7100593de8), the float at +0x3ac
// set to pi, then the post-construction virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassBehaviorTreeAIComponent.h"
#include "game/CCharClassGooplotAIComponent.h"
#include "game/CCharClassGooplotJumpAttack.h"
#include "game/CCharClassGooplotUndoJumpAttack.h"
#include "reflected/CCharClassGooplotAIComponent.h"
#include "types.h"

// Declared as src/game/CCharClassYamplotXAIComponent/CCharClassYamplotXAIComponent.cpp does.
struct UnkObject_7100416db8;

struct UnkGooplotDef;

void fn_7100599434(UnkGooplotDef* self_) {
    auto* self = reinterpret_cast<CCharClassGooplotAIComponent*>(self_);
    fn_7100416db8(reinterpret_cast<UnkObject_7100416db8*>(self));
    *reinterpret_cast<void***>(self) = g_unk_7101a4cfa8 + 2;
    fn_71005931d8(&self->oGooplotJumpAttackDef);
    fn_7100593de8(&self->oGooplotUndoJumpAttackDef);
    self->aim_angle_range = 3.14159274f;
    reinterpret_cast<void (***)(CCharClassGooplotAIComponent*)>(self)[0][3](self);
}
