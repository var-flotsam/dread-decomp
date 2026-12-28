// Constructor of a component in the CCharClassKraidAIComponent unit (the shape of fn_710044e048):
// the boss base constructor, the vtable, then eleven members constructed in place (the launch
// patterns of src/game/CAcidBlobsLaunchPattern among them) and three flags. Names are
// placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CDamageSourceFactor.h"
#include "game/UnkBossAIComponent.h"
#include "types.h"

extern void* g_unk_7101a542f0[];

struct UnkKraidAIComponent_5fa760 {
    void** vtable;
    u8 pad_0x8[0x401];
    u8 field_0x409;
    u8 pad_0x40a[0xd2];
    bool field_0x4dc;
    u8 pad_0x4dd[0x1f];
    u8 field_0x4fc;
    u8 field_0x4fd;
    u8 pad_0x4fe[0x52];
    u8 oGrabDamageSourceFactor[0x70];  // 0x550
    u8 oFierceswipeActingDamageSourceFactor[0x70];  // 0x5c0
    u8 oKraidSpinningNailsAttackDef[0x140];  // 0x630
    u8 oKraidBackSlapAttackDef[0xf0];  // 0x770
    u8 oKraidFierceSwipeAttackDef[0xf0];  // 0x860
    u8 oKraidAcidBlobsAttackDef[0x138];  // 0x950
    u8 oKraidFlyingSpikesAttackDef[0x108];  // 0xa88
    u8 oKraidTripleFlyingSpikesAttackDef[0x108];  // 0xb90
    u8 oKraidBouncingCreaturesAttackDef[0x120];  // 0xc98
    u8 oKraidShockerSplashAttackDef[1];  // 0xdb8
};
static_assert(__builtin_offsetof(UnkKraidAIComponent_5fa760, field_0x4dc) == 0x4dc, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_5fa760, field_0x4fc) == 0x4fc, "layout");
static_assert(__builtin_offsetof(UnkKraidAIComponent_5fa760, oKraidShockerSplashAttackDef) == 0xdb8, "layout");

struct UnkLaunchPattern_71005d69b8;
struct UnkLaunchPattern_71005dfcc4;
void CCharClassKraidSpinningNailsAttack_Construct(void* member);
void fn_71005dc924(void* member);
void fn_71005e56bc(void* member);
void fn_71005d69b8(UnkLaunchPattern_71005d69b8* self);
void fn_71005e662c(void* member);
void fn_71005f0cd0(void* member);
void fn_71005dfcc4(UnkLaunchPattern_71005dfcc4* self);
void fn_71005e718c(void* member);

void fn_71005fa760(UnkKraidAIComponent_5fa760* self) {
    fn_710041a198(reinterpret_cast<UnkBossAIComponent*>(self));
    self->vtable = g_unk_7101a542f0 + 2;
    fn_71008c2da8(self->oGrabDamageSourceFactor);
    fn_71008c2da8(self->oFierceswipeActingDamageSourceFactor);
    CCharClassKraidSpinningNailsAttack_Construct(self->oKraidSpinningNailsAttackDef);
    fn_71005dc924(self->oKraidBackSlapAttackDef);
    fn_71005e56bc(self->oKraidFierceSwipeAttackDef);
    fn_71005d69b8(reinterpret_cast<UnkLaunchPattern_71005d69b8*>(self->oKraidAcidBlobsAttackDef));
    fn_71005e662c(self->oKraidFlyingSpikesAttackDef);
    fn_71005f0cd0(self->oKraidTripleFlyingSpikesAttackDef);
    fn_71005dfcc4(reinterpret_cast<UnkLaunchPattern_71005dfcc4*>(self->oKraidBouncingCreaturesAttackDef));
    fn_71005e718c(self->oKraidShockerSplashAttackDef);
    self->field_0x409 = 0;
    self->field_0x4fc = 1;
    self->field_0x4fd = 1;
    self->field_0x4dc = true;
}
