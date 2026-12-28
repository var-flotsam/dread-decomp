// Static initialiser of the unit of the CShakernautDoubleGroundShockAttack::EState, CShakernautDoubleGroundShockAttack::ESide enums.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71006a5da0 {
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
    StrIdBase field_0xa8;
    u8 field_0xb0[8];
};
extern UnkStatics_71006a5da0 g_unk_71727057a0 __attribute__((visibility("hidden")));
extern char g_unk_71727054d8[];
namespace CShakernautDoubleGroundShockAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CShakernautDoubleGroundShockAttack::EState, UnkEnumType>::object asm("g_unk_71727054e0");
void fn_71006a3d0c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006a37a0();
extern char g_unk_71727055f8[];
extern TypeConverter g_unk_7172705600;
extern TypeConverter g_unk_7172705620;
void fn_71006a5780(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006a578c(void* dst, const void* src) __attribute__((visibility("hidden")));
namespace CShakernautDoubleGroundShockAttack { enum class ESide : s32; }
template <> UnkEnumType base::reflection::TypeObject<CShakernautDoubleGroundShockAttack::ESide, UnkEnumType>::object asm("g_unk_7172705640");
void fn_71006a4038(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006a3e8c();
extern char g_unk_7172705758[];
extern TypeConverter g_unk_7172705760;
extern TypeConverter g_unk_7172705780;
void fn_71006a5798(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006a57a4(void* dst, const void* src) __attribute__((visibility("hidden")));

void CShakernautDoubleGroundShockAttack_InitStatics() {
    InitHeaderIds(&g_unk_71727057a0.ids);
    fn_71006a3524();
    fn_710009ec00(g_unk_71727054d8, g_unk_71727057a0.field_0xb0);
    InitEnum(&base::reflection::TypeObject<CShakernautDoubleGroundShockAttack::EState, UnkEnumType>::object, "CShakernautDoubleGroundShockAttack::EState", fn_71006a3d0c, fn_71006a37a0,
             g_unk_71727055f8, &g_unk_7172705600, fn_71006a5780, &g_unk_7172705620, fn_71006a578c);
    InitEnum(&base::reflection::TypeObject<CShakernautDoubleGroundShockAttack::ESide, UnkEnumType>::object, "CShakernautDoubleGroundShockAttack::ESide", fn_71006a4038, fn_71006a3e8c,
             g_unk_7172705758, &g_unk_7172705760, fn_71006a5798, &g_unk_7172705780, fn_71006a57a4);
    InitId(&g_unk_71727057a0.field_0x20, "left_attack_groundshock_relaxtoattack");
    InitId(&g_unk_71727057a0.field_0x28, "right_attack_groundshock_relaxtoattack");
    InitId(&g_unk_71727057a0.field_0x30, "right_lasertogroundshock_init");
    InitId(&g_unk_71727057a0.field_0x38, "left_lasertogroundshock_init");
    InitId(&g_unk_71727057a0.field_0x40, "left_");
    InitId(&g_unk_71727057a0.field_0x48, "right_");
    InitId(&g_unk_71727057a0.field_0x50, "attack_groundshock_shotinit_firstarm");
    InitId(&g_unk_71727057a0.field_0x58, "attack_groundshock_shotinit_secondarm");
    InitId(&g_unk_71727057a0.field_0x60, "attack_groundshock_chargeloop_firstarm");
    InitId(&g_unk_71727057a0.field_0x68, "attack_groundshock_chargeloop_secondarm");
    InitId(&g_unk_71727057a0.field_0x70, "attack_groundshock_shot_firstarm");
    InitId(&g_unk_71727057a0.field_0x78, "attack_groundshock_shot_secondarm");
    InitId(&g_unk_71727057a0.field_0x80, "attack_groundshock_shotend_firstarm");
    InitId(&g_unk_71727057a0.field_0x88, "attack_groundshock_shotend_secondarm");
    InitId(&g_unk_71727057a0.field_0x90, "attack_groundshock_changearm");
    InitId(&g_unk_71727057a0.field_0x98, "attack_groundshock_endtorelax");
    InitId(&g_unk_71727057a0.field_0xa0, "attack_groundshock_turn_secondarm");
    InitId(&g_unk_71727057a0.field_0xa8, "relax");
}
