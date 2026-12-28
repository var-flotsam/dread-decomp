// Static initialiser of the unit of CEnvironmentData::SFog,
// base::global::CRntVector<CEnvironmentData::SFogTransition>, CEnvironmentData::SAmbient and
// others: the header ids, then the unit's own statics and registrations (helpers in
// UnkStaticInitS7.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkStaticInitS7.h"
#include "base/reflection.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "game/UnkTUInit.h"

using namespace unk_static_init;

struct UnkStatics_7100f7b200 {
    HeaderIds ids;
    u8 pad_0x18[0x60];
    u8 field_0x78[8];
    u8 pad_0x80[0x130];
    u8 field_0x1b0[8];
    u8 pad_0x1b8[0x130];
    u8 field_0x2e8[8];
    u8 pad_0x2f0[0x130];
    u8 field_0x420[8];
    u8 pad_0x428[0x130];
    u8 field_0x558[8];
    u8 pad_0x560[0x130];
    u8 field_0x690[8];
    u8 pad_0x698[0x130];
    u8 field_0x7c8[8];
    u8 pad_0x7d0[0x130];
    u8 field_0x900[8];
    u8 pad_0x908[0x130];
    u8 field_0xa38[8];
    u8 pad_0xa40[0x130];
    u8 field_0xb70[8];
    u8 pad_0xb78[0x130];
    u8 field_0xca8[8];
    u8 pad_0xcb0[0x130];
    u8 field_0xde0[8];
};
extern UnkStatics_7100f7b200 g_unk_71729e7958 __attribute__((visibility("hidden")));
struct UnkStruct_71729e0ab0;
extern UnkEnumType g_unk_71729dc6c8;
void fn_7100f19cf8(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f18890();
extern char g_unk_71729dc800[];
extern char g_unk_71729dc801[];
UnkEnumType* fn_7100f1abd8();
extern char g_unk_71729dc802[];
UnkEnumType* fn_7100f1acb4();
extern char g_unk_71729dc803[];
extern char g_unk_71729dc804[];
UnkEnumType* fn_7100f1bb68();
extern char g_unk_71729dc805[];
UnkEnumType* fn_7100f1bc44();
extern UnkEnumType g_unk_71729dc808;
void fn_7100f1c0b0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f1bd20();
extern char g_unk_71729dc940[];
extern char g_unk_71729dc941[];
UnkEnumType* fn_7100f1c234();
extern UnkEnumType g_unk_71729dc948;
void fn_7100f1c6a0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f1c310();
extern char g_unk_71729dca80[];
extern char g_unk_71729dca81[];
UnkEnumType* fn_7100f1c824();
extern UnkEnumType g_unk_71729dca88;
void fn_7100f1c900(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729dcbf8[];
extern char g_unk_71729dcbf9[];
UnkEnumType* fn_7100f1caf8();
extern char g_unk_71729dcbfa[];
UnkEnumType* fn_7100f1cbd4();
extern UnkEnumType g_unk_71729dcc00;
void fn_7100f1d118(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f1ccb0();
extern char g_unk_71729dcd38[];
extern char g_unk_71729dcd39[];
UnkEnumType* fn_7100f1d594();
extern char g_unk_71729dcd3a[];
UnkEnumType* fn_7100f1d670();
extern char g_unk_71729dcd3b[];
extern char g_unk_71729dcd3c[];
UnkEnumType* fn_7100f1ddbc();
extern char g_unk_71729dcd3d[];
UnkEnumType* fn_7100f1de98();
extern UnkEnumType g_unk_71729dcd40;
void fn_7100f1e304(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f1df74();
extern char g_unk_71729dce78[];
extern char g_unk_71729dce79[];
UnkEnumType* fn_7100f1e488();
extern UnkEnumType g_unk_71729dce80;
void fn_7100f1e8f4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f1e564();
extern char g_unk_71729dcfb8[];
extern char g_unk_71729dcfb9[];
UnkEnumType* fn_7100f1ea78();
extern UnkEnumType g_unk_71729dcfc0;
void fn_7100f1eb54(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729dd130[];
extern char g_unk_71729dd131[];
UnkEnumType* fn_7100f1ed4c();
extern char g_unk_71729dd132[];
UnkEnumType* fn_7100f1ee28();
extern UnkEnumType g_unk_71729dd138;
void fn_7100f2000c(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f1ef04();
extern char g_unk_71729dd270[];
extern char g_unk_71729dd271[];
UnkEnumType* fn_7100f20eec();
extern char g_unk_71729dd272[];
UnkEnumType* fn_7100f20fc8();
extern char g_unk_71729dd273[];
extern char g_unk_71729dd274[];
UnkEnumType* fn_7100f21714();
extern char g_unk_71729dd275[];
UnkEnumType* fn_7100f217f0();
extern UnkEnumType g_unk_71729dd278;
void fn_7100f21c5c(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f218cc();
extern char g_unk_71729dd3b0[];
extern char g_unk_71729dd3b1[];
UnkEnumType* fn_7100f21de0();
extern UnkEnumType g_unk_71729dd3b8;
void fn_7100f2224c(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f21ebc();
extern char g_unk_71729dd4f0[];
extern char g_unk_71729dd4f1[];
UnkEnumType* fn_7100f223d0();
extern UnkEnumType g_unk_71729dd4f8;
void fn_7100f224ac(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729dd668[];
extern char g_unk_71729dd669[];
UnkEnumType* fn_7100f226a4();
extern char g_unk_71729dd66a[];
UnkEnumType* fn_7100f22780();
extern UnkEnumType g_unk_71729dd670;
void fn_7100f230fc(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f2285c();
extern char g_unk_71729dd7a8[];
extern char g_unk_71729dd7a9[];
UnkEnumType* fn_7100f23870();
extern char g_unk_71729dd7aa[];
UnkEnumType* fn_7100f2394c();
extern char g_unk_71729dd7ab[];
extern char g_unk_71729dd7ac[];
UnkEnumType* fn_7100f243e8();
extern char g_unk_71729dd7ad[];
UnkEnumType* fn_7100f244c4();
extern UnkEnumType g_unk_71729dd7b0;
void fn_7100f24930(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f245a0();
extern char g_unk_71729dd8e8[];
extern char g_unk_71729dd8e9[];
UnkEnumType* fn_7100f24ab4();
extern UnkEnumType g_unk_71729dd8f0;
void fn_7100f24f20(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f24b90();
extern char g_unk_71729dda28[];
extern char g_unk_71729dda29[];
UnkEnumType* fn_7100f250a4();
extern UnkEnumType g_unk_71729dda30;
void fn_7100f25180(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729ddba0[];
extern char g_unk_71729ddba1[];
UnkEnumType* fn_7100f25378();
extern char g_unk_71729ddba2[];
UnkEnumType* fn_7100f25454();
extern UnkEnumType g_unk_71729ddba8;
void fn_7100f261e0(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f25530();
extern char g_unk_71729ddce0[];
extern char g_unk_71729ddce1[];
UnkEnumType* fn_7100f26c4c();
extern char g_unk_71729ddce2[];
UnkEnumType* fn_7100f26d28();
extern char g_unk_71729ddce3[];
extern char g_unk_71729ddce4[];
UnkEnumType* fn_7100f277c4();
extern char g_unk_71729ddce5[];
UnkEnumType* fn_7100f278a0();
extern UnkEnumType g_unk_71729ddce8;
void fn_7100f27d0c(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f2797c();
extern char g_unk_71729dde20[];
extern char g_unk_71729dde21[];
UnkEnumType* fn_7100f27e90();
extern UnkEnumType g_unk_71729dde28;
void fn_7100f282fc(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f27f6c();
extern char g_unk_71729ddf60[];
extern char g_unk_71729ddf61[];
UnkEnumType* fn_7100f28480();
extern UnkEnumType g_unk_71729ddf68;
void fn_7100f2855c(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729de0d8[];
extern char g_unk_71729de0d9[];
UnkEnumType* fn_7100f28754();
extern char g_unk_71729de0da[];
UnkEnumType* fn_7100f28830();
extern UnkEnumType g_unk_71729de0e0;
void fn_7100f291b0(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f2890c();
extern char g_unk_71729de218[];
extern char g_unk_71729de219[];
UnkEnumType* fn_7100f29924();
extern char g_unk_71729de21a[];
UnkEnumType* fn_7100f29a00();
extern char g_unk_71729de21b[];
extern char g_unk_71729de21c[];
UnkEnumType* fn_7100f2a49c();
extern char g_unk_71729de21d[];
UnkEnumType* fn_7100f2a578();
extern UnkEnumType g_unk_71729de220;
void fn_7100f2a9e4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f2a654();
extern char g_unk_71729de358[];
extern char g_unk_71729de359[];
UnkEnumType* fn_7100f2ab68();
extern UnkEnumType g_unk_71729de360;
void fn_7100f2afd4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f2ac44();
extern char g_unk_71729de498[];
extern char g_unk_71729de499[];
UnkEnumType* fn_7100f2b158();
extern UnkEnumType g_unk_71729de4a0;
void fn_7100f2b234(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729de610[];
extern char g_unk_71729de611[];
UnkEnumType* fn_7100f2b42c();
extern char g_unk_71729de612[];
UnkEnumType* fn_7100f2b508();
extern UnkEnumType g_unk_71729de618;
void fn_7100f2ba64(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f2b5e4();
extern char g_unk_71729de750[];
extern char g_unk_71729de751[];
UnkEnumType* fn_7100f2bee0();
extern char g_unk_71729de752[];
UnkEnumType* fn_7100f2bfbc();
extern char g_unk_71729de753[];
extern char g_unk_71729de754[];
UnkEnumType* fn_7100f2c708();
extern char g_unk_71729de755[];
UnkEnumType* fn_7100f2c7e4();
extern UnkEnumType g_unk_71729de758;
void fn_7100f2cc50(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f2c8c0();
extern char g_unk_71729de890[];
extern char g_unk_71729de891[];
UnkEnumType* fn_7100f2cdd4();
extern UnkEnumType g_unk_71729de898;
void fn_7100f2d240(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f2ceb0();
extern char g_unk_71729de9d0[];
extern char g_unk_71729de9d1[];
UnkEnumType* fn_7100f2d3c4();
extern UnkEnumType g_unk_71729de9d8;
void fn_7100f2d4a0(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729deb48[];
extern char g_unk_71729deb49[];
UnkEnumType* fn_7100f2d698();
extern char g_unk_71729deb4a[];
UnkEnumType* fn_7100f2d774();
extern UnkEnumType g_unk_71729deb50;
void fn_7100f2f6c0(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f2d850();
extern char g_unk_71729dec88[];
extern char g_unk_71729dec89[];
UnkEnumType* fn_7100f30d0c();
extern char g_unk_71729dec8a[];
UnkEnumType* fn_7100f30de8();
extern char g_unk_71729dec8b[];
extern char g_unk_71729dec8c[];
UnkEnumType* fn_7100f3233c();
extern char g_unk_71729dec8d[];
UnkEnumType* fn_7100f32418();
extern UnkEnumType g_unk_71729dec90;
void fn_7100f32884(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f324f4();
extern char g_unk_71729dedc8[];
extern char g_unk_71729dedc9[];
UnkEnumType* fn_7100f32a08();
extern UnkEnumType g_unk_71729dedd0;
void fn_7100f32e74(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f32ae4();
extern char g_unk_71729def08[];
extern char g_unk_71729def09[];
UnkEnumType* fn_7100f32ff8();
extern UnkEnumType g_unk_71729def10;
void fn_7100f330d4(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729df080[];
extern char g_unk_71729df081[];
UnkEnumType* fn_7100f332cc();
extern char g_unk_71729df082[];
UnkEnumType* fn_7100f333a8();
extern UnkEnumType g_unk_71729df088;
void fn_7100f33bd0(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f33484();
extern char g_unk_71729df1c0[];
extern char g_unk_71729df1c1[];
UnkEnumType* fn_7100f341c8();
extern char g_unk_71729df1c2[];
UnkEnumType* fn_7100f342a4();
extern char g_unk_71729df1c3[];
extern char g_unk_71729df1c4[];
UnkEnumType* fn_7100f349f0();
extern char g_unk_71729df1c5[];
UnkEnumType* fn_7100f34acc();
extern UnkEnumType g_unk_71729df1c8;
void fn_7100f34f38(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f34ba8();
extern char g_unk_71729df300[];
extern char g_unk_71729df301[];
UnkEnumType* fn_7100f350bc();
extern UnkEnumType g_unk_71729df308;
void fn_7100f35528(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f35198();
extern char g_unk_71729df440[];
extern char g_unk_71729df441[];
UnkEnumType* fn_7100f356ac();
extern UnkEnumType g_unk_71729df448;
void fn_7100f35788(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729df5b8[];
extern char g_unk_71729df5b9[];
UnkEnumType* fn_7100f35980();
extern char g_unk_71729df5ba[];
UnkEnumType* fn_7100f35a5c();
extern UnkEnumType g_unk_71729df5c0;
void fn_7100f3687c(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f35b38();
extern char g_unk_71729df6f8[];
extern char g_unk_71729df6f9[];
UnkEnumType* fn_7100f36e74();
extern char g_unk_71729df6fa[];
UnkEnumType* fn_7100f36f50();
extern char g_unk_71729df6fb[];
extern char g_unk_71729df6fc[];
UnkEnumType* fn_7100f3769c();
extern char g_unk_71729df6fd[];
UnkEnumType* fn_7100f37778();
extern UnkEnumType g_unk_71729df700;
void fn_7100f37be4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f37854();
extern char g_unk_71729df838[];
extern char g_unk_71729df839[];
UnkEnumType* fn_7100f37d68();
extern UnkEnumType g_unk_71729df840;
void fn_7100f381d4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f37e44();
extern char g_unk_71729df978[];
extern char g_unk_71729df979[];
UnkEnumType* fn_7100f38358();
extern UnkEnumType g_unk_71729df980;
void fn_7100f38434(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729dfaf0[];
extern char g_unk_71729dfaf1[];
UnkEnumType* fn_7100f3862c();
extern char g_unk_71729dfaf2[];
UnkEnumType* fn_7100f38708();
extern UnkEnumType g_unk_71729dfaf8;
void fn_7100f39c60(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f387e4();
extern char g_unk_71729dfc30[];
extern char g_unk_71729dfc31[];
UnkEnumType* fn_7100f3ab40();
extern char g_unk_71729dfc32[];
UnkEnumType* fn_7100f3ac1c();
extern char g_unk_71729dfc33[];
extern char g_unk_71729dfc34[];
UnkEnumType* fn_7100f3b368();
extern char g_unk_71729dfc35[];
UnkEnumType* fn_7100f3b444();
extern UnkEnumType g_unk_71729dfc38;
void fn_7100f3b8b0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f3b520();
extern char g_unk_71729dfd70[];
extern char g_unk_71729dfd71[];
UnkEnumType* fn_7100f3ba34();
extern UnkEnumType g_unk_71729dfd78;
void fn_7100f3bea0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f3bb10();
extern char g_unk_71729dfeb0[];
extern char g_unk_71729dfeb1[];
UnkEnumType* fn_7100f3c024();
extern UnkEnumType g_unk_71729dfeb8;
void fn_7100f3c100(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729e0028[];
extern char g_unk_71729e0029[];
UnkEnumType* fn_7100f3c2f8();
extern char g_unk_71729e002a[];
UnkEnumType* fn_7100f3c3d4();
extern UnkEnumType g_unk_71729e0030;
void fn_7100f3cde0(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f3c4b0();
extern char g_unk_71729e0168[];
extern char g_unk_71729e0169[];
UnkEnumType* fn_7100f3d554();
extern char g_unk_71729e016a[];
UnkEnumType* fn_7100f3d630();
extern char g_unk_71729e016b[];
extern char g_unk_71729e016c[];
UnkEnumType* fn_7100f3dd7c();
extern char g_unk_71729e016d[];
UnkEnumType* fn_7100f3de58();
extern UnkEnumType g_unk_71729e0170;
void fn_7100f3e2c4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f3df34();
extern char g_unk_71729e02a8[];
extern char g_unk_71729e02a9[];
UnkEnumType* fn_7100f3e448();
extern UnkEnumType g_unk_71729e02b0;
void fn_7100f3e8b4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f3e524();
extern char g_unk_71729e03e8[];
extern char g_unk_71729e03e9[];
UnkEnumType* fn_7100f3ea38();
extern UnkEnumType g_unk_71729e03f0;
void fn_7100f3eb14(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729e0560[];
extern char g_unk_71729e0561[];
UnkEnumType* fn_7100f3ed0c();
extern char g_unk_71729e0562[];
UnkEnumType* fn_7100f3ede8();
extern UnkEnumType g_type_CEnvironmentData;
void fn_7100f412bc(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100f3eec4();
extern char g_unk_71729e06a0[];
extern char g_unk_71729e06a1[];
UnkEnumType* fn_7100f415bc();
extern char g_unk_71729e06a2[];
UnkEnumType* fn_7100f41698();
extern char g_unk_71729e06a3[];
UnkEnumType* fn_7100f41774();
extern char g_unk_71729e06a4[];
UnkEnumType* fn_7100f41850();
extern UnkEnumType g_unk_71729e06a8;
void fn_7100f41cb0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f4192c();
extern char g_unk_71729e07e0[];
extern char g_unk_71729e07e1[];
UnkEnumType* fn_7100f41e34();
extern UnkEnumType g_unk_71729e07e8;
void fn_7100f42294(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100f41f10();
extern char g_unk_71729e0920[];
extern char g_unk_71729e0921[];
UnkEnumType* fn_7100f42418();
extern UnkEnumType g_type_CRntDictionary_CStrId_CEnvironmentData;
void fn_7100f424f4(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729e0a98[];
extern char g_unk_71729e0a99[];
UnkEnumType* fn_7100f426c8();
extern char g_unk_71729e0a9a[];
UnkEnumType* fn_7100f427a4();
extern UnkNamedValue g_unk_71729e0aa0;
extern UnkStruct_71729e0ab0 g_unk_71729e0ab0;
void ConstructErasedValueVectorFromArray(UnkStruct_71729e0ab0* self, UnkNamedValueTmp* values, u64 count);

void fn_7100f7b200() {
    InitHeaderIds(&g_unk_71729e7958.ids);
    {
        CStrId n("CEnvironmentData::SFog", true);
        fn_7100f19cf8(&g_unk_71729dc6c8, n, nullptr, nullptr, fn_7100f18890, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dc6c8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dc800, &g_unk_71729dc6c8);
    fn_710009ec00(g_unk_71729dc801, fn_7100f1abd8());
    fn_710009ec00(g_unk_71729dc802, fn_7100f1acb4());
    fn_7100f1ad94();
    fn_710009ec00(g_unk_71729dc803, g_unk_71729e7958.field_0x78);
    fn_710009ec00(g_unk_71729dc804, fn_7100f1bb68());
    fn_710009ec00(g_unk_71729dc805, fn_7100f1bc44());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SFogTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f1c0b0(&g_unk_71729dc808, n, &g_unk_7101d5e2e0, nullptr, fn_7100f1bd20, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dc808, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dc940, &g_unk_71729dc808);
    fn_710009ec00(g_unk_71729dc941, fn_7100f1c234());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SFogTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f1c6a0(&g_unk_71729dc948, n, &g_unk_7101d5e2e0, nullptr, fn_7100f1c310, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dc948, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dca80, &g_unk_71729dc948);
    fn_710009ec00(g_unk_71729dca81, fn_7100f1c824());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SFogTransition>", true);
        fn_7100f1c900(&g_unk_71729dca88, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729dca88, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dcbf8, &g_unk_71729dca88);
    fn_710009ec00(g_unk_71729dcbf9, fn_7100f1caf8());
    fn_710009ec00(g_unk_71729dcbfa, fn_7100f1cbd4());
    {
        CStrId n("CEnvironmentData::SAmbient", true);
        fn_7100f1d118(&g_unk_71729dcc00, n, nullptr, nullptr, fn_7100f1ccb0, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dcc00, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dcd38, &g_unk_71729dcc00);
    fn_710009ec00(g_unk_71729dcd39, fn_7100f1d594());
    fn_710009ec00(g_unk_71729dcd3a, fn_7100f1d670());
    fn_7100f1d750();
    fn_710009ec00(g_unk_71729dcd3b, g_unk_71729e7958.field_0x1b0);
    fn_710009ec00(g_unk_71729dcd3c, fn_7100f1ddbc());
    fn_710009ec00(g_unk_71729dcd3d, fn_7100f1de98());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SAmbientTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f1e304(&g_unk_71729dcd40, n, &g_unk_7101d5e2e0, nullptr, fn_7100f1df74, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dcd40, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dce78, &g_unk_71729dcd40);
    fn_710009ec00(g_unk_71729dce79, fn_7100f1e488());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SAmbientTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f1e8f4(&g_unk_71729dce80, n, &g_unk_7101d5e2e0, nullptr, fn_7100f1e564, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dce80, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dcfb8, &g_unk_71729dce80);
    fn_710009ec00(g_unk_71729dcfb9, fn_7100f1ea78());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SAmbientTransition>", true);
        fn_7100f1eb54(&g_unk_71729dcfc0, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729dcfc0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dd130, &g_unk_71729dcfc0);
    fn_710009ec00(g_unk_71729dd131, fn_7100f1ed4c());
    fn_710009ec00(g_unk_71729dd132, fn_7100f1ee28());
    {
        CStrId n("CEnvironmentData::SDepthTint", true);
        fn_7100f2000c(&g_unk_71729dd138, n, nullptr, nullptr, fn_7100f1ef04, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dd138, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dd270, &g_unk_71729dd138);
    fn_710009ec00(g_unk_71729dd271, fn_7100f20eec());
    fn_710009ec00(g_unk_71729dd272, fn_7100f20fc8());
    fn_7100f210a8();
    fn_710009ec00(g_unk_71729dd273, g_unk_71729e7958.field_0x2e8);
    fn_710009ec00(g_unk_71729dd274, fn_7100f21714());
    fn_710009ec00(g_unk_71729dd275, fn_7100f217f0());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SDepthTintTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f21c5c(&g_unk_71729dd278, n, &g_unk_7101d5e2e0, nullptr, fn_7100f218cc, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dd278, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dd3b0, &g_unk_71729dd278);
    fn_710009ec00(g_unk_71729dd3b1, fn_7100f21de0());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SDepthTintTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f2224c(&g_unk_71729dd3b8, n, &g_unk_7101d5e2e0, nullptr, fn_7100f21ebc, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dd3b8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dd4f0, &g_unk_71729dd3b8);
    fn_710009ec00(g_unk_71729dd4f1, fn_7100f223d0());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SDepthTintTransition>", true);
        fn_7100f224ac(&g_unk_71729dd4f8, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729dd4f8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dd668, &g_unk_71729dd4f8);
    fn_710009ec00(g_unk_71729dd669, fn_7100f226a4());
    fn_710009ec00(g_unk_71729dd66a, fn_7100f22780());
    {
        CStrId n("CEnvironmentData::SMaterialTint", true);
        fn_7100f230fc(&g_unk_71729dd670, n, nullptr, nullptr, fn_7100f2285c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dd670, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dd7a8, &g_unk_71729dd670);
    fn_710009ec00(g_unk_71729dd7a9, fn_7100f23870());
    fn_710009ec00(g_unk_71729dd7aa, fn_7100f2394c());
    fn_7100f23a2c();
    fn_710009ec00(g_unk_71729dd7ab, g_unk_71729e7958.field_0x420);
    fn_710009ec00(g_unk_71729dd7ac, fn_7100f243e8());
    fn_710009ec00(g_unk_71729dd7ad, fn_7100f244c4());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SMaterialTintTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f24930(&g_unk_71729dd7b0, n, &g_unk_7101d5e2e0, nullptr, fn_7100f245a0, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dd7b0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dd8e8, &g_unk_71729dd7b0);
    fn_710009ec00(g_unk_71729dd8e9, fn_7100f24ab4());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SMaterialTintTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f24f20(&g_unk_71729dd8f0, n, &g_unk_7101d5e2e0, nullptr, fn_7100f24b90, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dd8f0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dda28, &g_unk_71729dd8f0);
    fn_710009ec00(g_unk_71729dda29, fn_7100f250a4());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SMaterialTintTransition>", true);
        fn_7100f25180(&g_unk_71729dda30, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729dda30, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729ddba0, &g_unk_71729dda30);
    fn_710009ec00(g_unk_71729ddba1, fn_7100f25378());
    fn_710009ec00(g_unk_71729ddba2, fn_7100f25454());
    {
        CStrId n("CEnvironmentData::SPlayerLight", true);
        fn_7100f261e0(&g_unk_71729ddba8, n, nullptr, nullptr, fn_7100f25530, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729ddba8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729ddce0, &g_unk_71729ddba8);
    fn_710009ec00(g_unk_71729ddce1, fn_7100f26c4c());
    fn_710009ec00(g_unk_71729ddce2, fn_7100f26d28());
    fn_7100f26e08();
    fn_710009ec00(g_unk_71729ddce3, g_unk_71729e7958.field_0x558);
    fn_710009ec00(g_unk_71729ddce4, fn_7100f277c4());
    fn_710009ec00(g_unk_71729ddce5, fn_7100f278a0());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SPlayerLightTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f27d0c(&g_unk_71729ddce8, n, &g_unk_7101d5e2e0, nullptr, fn_7100f2797c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729ddce8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dde20, &g_unk_71729ddce8);
    fn_710009ec00(g_unk_71729dde21, fn_7100f27e90());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SPlayerLightTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f282fc(&g_unk_71729dde28, n, &g_unk_7101d5e2e0, nullptr, fn_7100f27f6c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dde28, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729ddf60, &g_unk_71729dde28);
    fn_710009ec00(g_unk_71729ddf61, fn_7100f28480());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SPlayerLightTransition>", true);
        fn_7100f2855c(&g_unk_71729ddf68, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729ddf68, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729de0d8, &g_unk_71729ddf68);
    fn_710009ec00(g_unk_71729de0d9, fn_7100f28754());
    fn_710009ec00(g_unk_71729de0da, fn_7100f28830());
    {
        CStrId n("CEnvironmentData::SHemisphericalLight", true);
        fn_7100f291b0(&g_unk_71729de0e0, n, nullptr, nullptr, fn_7100f2890c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729de0e0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729de218, &g_unk_71729de0e0);
    fn_710009ec00(g_unk_71729de219, fn_7100f29924());
    fn_710009ec00(g_unk_71729de21a, fn_7100f29a00());
    fn_7100f29ae0();
    fn_710009ec00(g_unk_71729de21b, g_unk_71729e7958.field_0x690);
    fn_710009ec00(g_unk_71729de21c, fn_7100f2a49c());
    fn_710009ec00(g_unk_71729de21d, fn_7100f2a578());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SHemisphericalLightTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f2a9e4(&g_unk_71729de220, n, &g_unk_7101d5e2e0, nullptr, fn_7100f2a654, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729de220, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729de358, &g_unk_71729de220);
    fn_710009ec00(g_unk_71729de359, fn_7100f2ab68());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SHemisphericalLightTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f2afd4(&g_unk_71729de360, n, &g_unk_7101d5e2e0, nullptr, fn_7100f2ac44, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729de360, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729de498, &g_unk_71729de360);
    fn_710009ec00(g_unk_71729de499, fn_7100f2b158());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SHemisphericalLightTransition>", true);
        fn_7100f2b234(&g_unk_71729de4a0, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729de4a0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729de610, &g_unk_71729de4a0);
    fn_710009ec00(g_unk_71729de611, fn_7100f2b42c());
    fn_710009ec00(g_unk_71729de612, fn_7100f2b508());
    {
        CStrId n("CEnvironmentData::SBloom", true);
        fn_7100f2ba64(&g_unk_71729de618, n, nullptr, nullptr, fn_7100f2b5e4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729de618, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729de750, &g_unk_71729de618);
    fn_710009ec00(g_unk_71729de751, fn_7100f2bee0());
    fn_710009ec00(g_unk_71729de752, fn_7100f2bfbc());
    fn_7100f2c09c();
    fn_710009ec00(g_unk_71729de753, g_unk_71729e7958.field_0x7c8);
    fn_710009ec00(g_unk_71729de754, fn_7100f2c708());
    fn_710009ec00(g_unk_71729de755, fn_7100f2c7e4());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SBloomTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f2cc50(&g_unk_71729de758, n, &g_unk_7101d5e2e0, nullptr, fn_7100f2c8c0, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729de758, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729de890, &g_unk_71729de758);
    fn_710009ec00(g_unk_71729de891, fn_7100f2cdd4());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SBloomTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f2d240(&g_unk_71729de898, n, &g_unk_7101d5e2e0, nullptr, fn_7100f2ceb0, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729de898, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729de9d0, &g_unk_71729de898);
    fn_710009ec00(g_unk_71729de9d1, fn_7100f2d3c4());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SBloomTransition>", true);
        fn_7100f2d4a0(&g_unk_71729de9d8, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729de9d8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729deb48, &g_unk_71729de9d8);
    fn_710009ec00(g_unk_71729deb49, fn_7100f2d698());
    fn_710009ec00(g_unk_71729deb4a, fn_7100f2d774());
    {
        CStrId n("CEnvironmentData::SVerticalFog", true);
        fn_7100f2f6c0(&g_unk_71729deb50, n, nullptr, nullptr, fn_7100f2d850, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729deb50, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dec88, &g_unk_71729deb50);
    fn_710009ec00(g_unk_71729dec89, fn_7100f30d0c());
    fn_710009ec00(g_unk_71729dec8a, fn_7100f30de8());
    fn_7100f30ec8();
    fn_710009ec00(g_unk_71729dec8b, g_unk_71729e7958.field_0x900);
    fn_710009ec00(g_unk_71729dec8c, fn_7100f3233c());
    fn_710009ec00(g_unk_71729dec8d, fn_7100f32418());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SVerticalFogTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f32884(&g_unk_71729dec90, n, &g_unk_7101d5e2e0, nullptr, fn_7100f324f4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dec90, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dedc8, &g_unk_71729dec90);
    fn_710009ec00(g_unk_71729dedc9, fn_7100f32a08());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SVerticalFogTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f32e74(&g_unk_71729dedd0, n, &g_unk_7101d5e2e0, nullptr, fn_7100f32ae4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dedd0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729def08, &g_unk_71729dedd0);
    fn_710009ec00(g_unk_71729def09, fn_7100f32ff8());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SVerticalFogTransition>", true);
        fn_7100f330d4(&g_unk_71729def10, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729def10, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729df080, &g_unk_71729def10);
    fn_710009ec00(g_unk_71729df081, fn_7100f332cc());
    fn_710009ec00(g_unk_71729df082, fn_7100f333a8());
    {
        CStrId n("CEnvironmentData::SCubeMap", true);
        fn_7100f33bd0(&g_unk_71729df088, n, nullptr, nullptr, fn_7100f33484, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729df088, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729df1c0, &g_unk_71729df088);
    fn_710009ec00(g_unk_71729df1c1, fn_7100f341c8());
    fn_710009ec00(g_unk_71729df1c2, fn_7100f342a4());
    fn_7100f34384();
    fn_710009ec00(g_unk_71729df1c3, g_unk_71729e7958.field_0xa38);
    fn_710009ec00(g_unk_71729df1c4, fn_7100f349f0());
    fn_710009ec00(g_unk_71729df1c5, fn_7100f34acc());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SCubeMapTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f34f38(&g_unk_71729df1c8, n, &g_unk_7101d5e2e0, nullptr, fn_7100f34ba8, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729df1c8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729df300, &g_unk_71729df1c8);
    fn_710009ec00(g_unk_71729df301, fn_7100f350bc());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SCubeMapTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f35528(&g_unk_71729df308, n, &g_unk_7101d5e2e0, nullptr, fn_7100f35198, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729df308, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729df440, &g_unk_71729df308);
    fn_710009ec00(g_unk_71729df441, fn_7100f356ac());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SCubeMapTransition>", true);
        fn_7100f35788(&g_unk_71729df448, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729df448, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729df5b8, &g_unk_71729df448);
    fn_710009ec00(g_unk_71729df5b9, fn_7100f35980());
    fn_710009ec00(g_unk_71729df5ba, fn_7100f35a5c());
    {
        CStrId n("CEnvironmentData::SSSAO", true);
        fn_7100f3687c(&g_unk_71729df5c0, n, nullptr, nullptr, fn_7100f35b38, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729df5c0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729df6f8, &g_unk_71729df5c0);
    fn_710009ec00(g_unk_71729df6f9, fn_7100f36e74());
    fn_710009ec00(g_unk_71729df6fa, fn_7100f36f50());
    fn_7100f37030();
    fn_710009ec00(g_unk_71729df6fb, g_unk_71729e7958.field_0xb70);
    fn_710009ec00(g_unk_71729df6fc, fn_7100f3769c());
    fn_710009ec00(g_unk_71729df6fd, fn_7100f37778());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SSSAOTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f37be4(&g_unk_71729df700, n, &g_unk_7101d5e2e0, nullptr, fn_7100f37854, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729df700, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729df838, &g_unk_71729df700);
    fn_710009ec00(g_unk_71729df839, fn_7100f37d68());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SSSAOTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f381d4(&g_unk_71729df840, n, &g_unk_7101d5e2e0, nullptr, fn_7100f37e44, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729df840, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729df978, &g_unk_71729df840);
    fn_710009ec00(g_unk_71729df979, fn_7100f38358());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SSSAOTransition>", true);
        fn_7100f38434(&g_unk_71729df980, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729df980, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dfaf0, &g_unk_71729df980);
    fn_710009ec00(g_unk_71729dfaf1, fn_7100f3862c());
    fn_710009ec00(g_unk_71729dfaf2, fn_7100f38708());
    {
        CStrId n("CEnvironmentData::SToneMapping", true);
        fn_7100f39c60(&g_unk_71729dfaf8, n, nullptr, nullptr, fn_7100f387e4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dfaf8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dfc30, &g_unk_71729dfaf8);
    fn_710009ec00(g_unk_71729dfc31, fn_7100f3ab40());
    fn_710009ec00(g_unk_71729dfc32, fn_7100f3ac1c());
    fn_7100f3acfc();
    fn_710009ec00(g_unk_71729dfc33, g_unk_71729e7958.field_0xca8);
    fn_710009ec00(g_unk_71729dfc34, fn_7100f3b368());
    fn_710009ec00(g_unk_71729dfc35, fn_7100f3b444());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SToneMappingTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f3b8b0(&g_unk_71729dfc38, n, &g_unk_7101d5e2e0, nullptr, fn_7100f3b520, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dfc38, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dfd70, &g_unk_71729dfc38);
    fn_710009ec00(g_unk_71729dfd71, fn_7100f3ba34());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SToneMappingTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f3bea0(&g_unk_71729dfd78, n, &g_unk_7101d5e2e0, nullptr, fn_7100f3bb10, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729dfd78, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729dfeb0, &g_unk_71729dfd78);
    fn_710009ec00(g_unk_71729dfeb1, fn_7100f3c024());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SToneMappingTransition>", true);
        fn_7100f3c100(&g_unk_71729dfeb8, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729dfeb8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729e0028, &g_unk_71729dfeb8);
    fn_710009ec00(g_unk_71729e0029, fn_7100f3c2f8());
    fn_710009ec00(g_unk_71729e002a, fn_7100f3c3d4());
    {
        CStrId n("CEnvironmentData::SIBLAttenuation", true);
        fn_7100f3cde0(&g_unk_71729e0030, n, nullptr, nullptr, fn_7100f3c4b0, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729e0030, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729e0168, &g_unk_71729e0030);
    fn_710009ec00(g_unk_71729e0169, fn_7100f3d554());
    fn_710009ec00(g_unk_71729e016a, fn_7100f3d630());
    fn_7100f3d710();
    fn_710009ec00(g_unk_71729e016b, g_unk_71729e7958.field_0xde0);
    fn_710009ec00(g_unk_71729e016c, fn_7100f3dd7c());
    fn_710009ec00(g_unk_71729e016d, fn_7100f3de58());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SIBLAttenuationTransition>>::TKeyElementIterator::value_type", true);
        fn_7100f3e2c4(&g_unk_71729e0170, n, &g_unk_7101d5e2e0, nullptr, fn_7100f3df34, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729e0170, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729e02a8, &g_unk_71729e0170);
    fn_710009ec00(g_unk_71729e02a9, fn_7100f3e448());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CEnvironmentData::SIBLAttenuationTransition>>::TKeyElementConstIterator::value_type", true);
        fn_7100f3e8b4(&g_unk_71729e02b0, n, &g_unk_7101d5e2e0, nullptr, fn_7100f3e524, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729e02b0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729e03e8, &g_unk_71729e02b0);
    fn_710009ec00(g_unk_71729e03e9, fn_7100f3ea38());
    {
        CStrId n("base::global::CRntVector<CEnvironmentData::SIBLAttenuationTransition>", true);
        fn_7100f3eb14(&g_unk_71729e03f0, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729e03f0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729e0560, &g_unk_71729e03f0);
    fn_710009ec00(g_unk_71729e0561, fn_7100f3ed0c());
    fn_710009ec00(g_unk_71729e0562, fn_7100f3ede8());
    {
        CStrId n("CEnvironmentData", true);
        fn_7100f412bc(&g_type_CEnvironmentData, n, nullptr, nullptr, fn_7100f3eec4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_CEnvironmentData, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729e06a0, &g_type_CEnvironmentData);
    fn_710009ec00(g_unk_71729e06a1, fn_7100f415bc());
    fn_710009ec00(g_unk_71729e06a2, fn_7100f41698());
    fn_710009ec00(g_unk_71729e06a3, fn_7100f41774());
    fn_710009ec00(g_unk_71729e06a4, fn_7100f41850());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CStrId, CEnvironmentData>>::TKeyElementIterator::value_type", true);
        fn_7100f41cb0(&g_unk_71729e06a8, n, &g_unk_7101d5e2e0, nullptr, fn_7100f4192c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729e06a8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729e07e0, &g_unk_71729e06a8);
    fn_710009ec00(g_unk_71729e07e1, fn_7100f41e34());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CStrId, CEnvironmentData>>::TKeyElementConstIterator::value_type", true);
        fn_7100f42294(&g_unk_71729e07e8, n, &g_unk_7101d5e2e0, nullptr, fn_7100f41f10, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729e07e8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729e0920, &g_unk_71729e07e8);
    fn_710009ec00(g_unk_71729e0921, fn_7100f42418());
    {
        CStrId n("base::global::CRntDictionary<base::global::CStrId, CEnvironmentData>", true);
        fn_7100f424f4(&g_type_CRntDictionary_CStrId_CEnvironmentData, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntDictionary_CStrId_CEnvironmentData, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729e0a98, &g_type_CRntDictionary_CStrId_CEnvironmentData);
    fn_710009ec00(g_unk_71729e0a99, fn_7100f426c8());
    fn_710009ec00(g_unk_71729e0a9a, fn_7100f427a4());
    InitNamedValue(&g_unk_71729e0aa0, "sID", TypeOf<base::reflection::ValueType<base::global::CStrId>>, fn_710010c424);
    InitFromNamedValue(&g_unk_71729e0ab0, g_unk_71729e0aa0, ConstructErasedValueVectorFromArray, fn_7100d8ce3c);
}
