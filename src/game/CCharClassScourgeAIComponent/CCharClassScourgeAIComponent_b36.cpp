// Functions in the CCharClassScourgeAIComponent unit (tools/tu_map.py).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CCharClassBehaviorTreeAIComponent.h"
#include "types.h"

// Declared as src/game/CCharClassYamplotXAIComponent/CCharClassYamplotXAIComponent.cpp does.
struct UnkObject_7100416db8;
void fn_7100699e48(void* self);
void fn_71007089a8(void* self);
extern void* g_unk_7101a61dc8[];

struct UnkScourgeDef {
    void** vtable;
    u8 pad_0x8[0x508];
    u8 oScourgeTongueSlashAttackDef[0xf8];
    u8 oTongue[0x40];
    f32 fTentacleWidth;  // 0x648
    base::math::CVector3D vTentacleZAxisThreshold;
    f32 fTongueCheckWidth;
    f32 fTongueArcCheckBigWidth;
    f32 fTongueArcCheckSmallWidth;
    f32 fTongueScenarioCheckWidth;
    f32 fDefaultShootOffset;
    f32 fCrouchingShootOffset;
    f32 fHangingAboveVerticalShootOffset;
    f32 fHangingHorizontalShootOffset;
};

// The constructor: the base constructor fn_7100416db8, the vtable, the members at +0x510 and
// +0x608 (fn_7100699e48, fn_71007089a8), two cleared 0x14-byte runs, then the post-construction
// virtual call (slot 3).
void fn_710069e970(UnkScourgeDef* self) {
    fn_7100416db8(reinterpret_cast<UnkObject_7100416db8*>(self));
    self->vtable = g_unk_7101a61dc8 + 2;
    fn_7100699e48(self->oScourgeTongueSlashAttackDef);
    fn_71007089a8(self->oTongue);
    self->fTentacleWidth = 0.0f;
    self->vTentacleZAxisThreshold = {};
    self->fTongueCheckWidth = 0.0f;
    self->fTongueScenarioCheckWidth = 0.0f;
    self->fDefaultShootOffset = 0.0f;
    self->fCrouchingShootOffset = 0.0f;
    self->fHangingAboveVerticalShootOffset = 0.0f;
    self->fHangingHorizontalShootOffset = 0.0f;
    reinterpret_cast<void (*)(UnkScourgeDef*)>(self->vtable[3])(self);
}
