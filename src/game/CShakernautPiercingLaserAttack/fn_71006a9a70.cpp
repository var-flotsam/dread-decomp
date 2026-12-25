// Static initialiser of the unit of the CShakernautPiercingLaserAttack::EState, CShakernautPiercingLaserAttack::ESide enums.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71006a9a70 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    StrIdBase field_0x38;
    StrIdBase field_0x40;
    StrIdBase field_0x48;
    StrIdBase field_0x50;
    StrIdBase field_0x58;
    StrIdBase field_0x60;
    StrIdBase field_0x68;
    StrIdBase field_0x70;
    StrIdBase field_0x78;
    StrIdBase field_0x80;
    StrIdBase field_0x88;
    StrIdBase field_0x90;
    StrIdBase field_0x98;
    StrIdBase field_0xa0;
    UnkFilePathStrIdBase field_0xa8;
    u8 pad_0xb0[0x20];
    u8 field_0xd0[8];
};
extern UnkStatics_71006a9a70 g_unk_7172705c50 __attribute__((visibility("hidden")));
extern char g_unk_7172705988[];
namespace CShakernautPiercingLaserAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CShakernautPiercingLaserAttack::EState, UnkEnumType>::object asm("g_unk_7172705990");
void fn_71006a6938(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006a65ac();
extern char g_unk_7172705aa8[];
extern TypeConverter g_unk_7172705ab0;
extern TypeConverter g_unk_7172705ad0;
void fn_71006a93a0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006a93ac(void* dst, const void* src) __attribute__((visibility("hidden")));
namespace CShakernautPiercingLaserAttack { enum class ESide : s32; }
template <> UnkEnumType base::reflection::TypeObject<CShakernautPiercingLaserAttack::ESide, UnkEnumType>::object asm("g_unk_7172705af0");
void fn_71006a6c64(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006a6ab8();
extern char g_unk_7172705c08[];
extern TypeConverter g_unk_7172705c10;
extern TypeConverter g_unk_7172705c30;
void fn_71006a93b8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006a93c4(void* dst, const void* src) __attribute__((visibility("hidden")));

void CShakernautPiercingLaserAttack_InitStatics() {
    InitHeaderIds(&g_unk_7172705c50.ids);
    fn_71006a6330();
    fn_710009ec00(g_unk_7172705988, g_unk_7172705c50.field_0xd0);
    InitEnum(&base::reflection::TypeObject<CShakernautPiercingLaserAttack::EState, UnkEnumType>::object, "CShakernautPiercingLaserAttack::EState", fn_71006a6938, fn_71006a65ac,
             g_unk_7172705aa8, &g_unk_7172705ab0, fn_71006a93a0, &g_unk_7172705ad0, fn_71006a93ac);
    InitEnum(&base::reflection::TypeObject<CShakernautPiercingLaserAttack::ESide, UnkEnumType>::object, "CShakernautPiercingLaserAttack::ESide", fn_71006a6c64, fn_71006a6ab8,
             g_unk_7172705c08, &g_unk_7172705c10, fn_71006a93b8, &g_unk_7172705c30, fn_71006a93c4);
    InitId(&g_unk_7172705c50.field_0x20, "right_attack_piercinglaser_relaxtoattack");
    InitId(&g_unk_7172705c50.field_0x28, "left_attack_piercinglaser_relaxtoattack");
    InitId(&g_unk_7172705c50.field_0x30, "attack_piercinglaser_chargeloop");
    InitId(&g_unk_7172705c50.field_0x38, "attack_piercinglaser_shot");
    InitId(&g_unk_7172705c50.field_0x40, "attack_piercinglaser_shotloop");
    InitId(&g_unk_7172705c50.field_0x48, "attack_piercinglaser_endtorelax");
    InitId(&g_unk_7172705c50.field_0x50, "attack_piercinglaser_endturn");
    InitId(&g_unk_7172705c50.field_0x58, "attack_piercinglaser_relocate");
    InitId(&g_unk_7172705c50.field_0x60, "ChargeAim");
    InitId(&g_unk_7172705c50.field_0x68, "ChargeLoopAim");
    InitId(&g_unk_7172705c50.field_0x70, "ShotAim");
    InitId(&g_unk_7172705c50.field_0x78, "ShotloopAim");
    InitId(&g_unk_7172705c50.field_0x80, "EyeLaserDamageID");
    InitId(&g_unk_7172705c50.field_0x88, "left_");
    InitId(&g_unk_7172705c50.field_0x90, "right_");
    InitId(&g_unk_7172705c50.field_0x98, "relax");
    InitId(&g_unk_7172705c50.field_0xa0, "floorslide");
    InitPathId(&g_unk_7172705c50.field_0xa8, "actors/characters/shakernaut/fx/piercinglaser_impact.bcptl");
}
