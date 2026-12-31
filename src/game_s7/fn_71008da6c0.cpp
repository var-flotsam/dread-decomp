// Static initialiser of the unit of CDoorLifeComponent::SState: the header ids, then the unit's
// own statics and registrations (helpers in UnkStaticInitS7.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "UnkStaticInitS7.h"
#include "base/color/CColor4F.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ComponentKinds.h"
#include "game/UnkDoorLifeTunable.h"
#include "game/UnkStruct_71727313a4.h"
#include "game/UnkTU1376.h"
#include "game/UnkTUProperty.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;
using base::color::CColor4F;

struct UnkStatics_71008da6c0 {
    HeaderIds ids;
    StrIdBase field_0x18;
    UnkFilePathStrIdBase field_0x20;
    UnkFilePathStrIdBase field_0x28;
    UnkFilePathStrIdBase field_0x30;
    UnkFilePathStrIdBase field_0x38;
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
    u8 pad_0xb0[0x340];
    u8 field_0x3f0[8];
    u8 pad_0x3f8[0x130];
    u8 field_0x528[8];
};
extern UnkStatics_71008da6c0 g_unk_7172731708 __attribute__((visibility("hidden")));
struct UnkStruct_7172731438;
extern StrIdBase g_unk_71727310b8;
extern void* g_unk_7101a7ea58[];
void fn_71008dbddc(void* p);
void fn_71008cac70(void* p);
namespace CDoorLifeComponent { enum class SState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object asm("g_type_CDoorLifeComponent_SState");
extern UnkProperty g_unk_71727311b0;
extern TypeConverter g_unk_7172731320;
extern TypeConverter g_unk_7172731340;
void fn_71008dbb84(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71008dbb90(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_7172731318[];
void fn_71008caef4(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71008cace8();
extern char g_unk_7172731360[];
extern char g_unk_7172731361[];
extern void* g_unk_7101a7eab0[];
void fn_71008ce190(UnkStruct_7172731438* self);  // its constructor
void fn_71008ce35c(void* self);  // its destructor, as registered

void fn_71008da6c0() {
    InitHeaderIds(&g_unk_7172731708.ids);
    InitId(&g_unk_71727310b8, "DOOR");
    InitProperty(&g_unk_71727310c0, g_unk_7101a7ea58, g_unk_71726db788, "Opened", TypeOf<base::reflection::ValueType<bool>>(), fn_71008dbddc, fn_71008cac70);
    InitProperty(&g_unk_71727310e8, g_unk_7101a7ea58, g_unk_71726db788, "Disabled", TypeOf<base::reflection::ValueType<bool>>(), fn_71008dbddc, fn_71008cac70);
    InitProperty(&g_unk_7172731110, g_unk_7101a7ea58, g_unk_71726db788, "StayOpened", TypeOf<base::reflection::ValueType<bool>>(), fn_71008dbddc, fn_71008cac70);
    InitProperty(&g_unk_7172731138, g_unk_7101a7ea58, g_unk_71726db788, "ChangeWhenVisible", TypeOf<base::reflection::ValueType<bool>>(), fn_71008dbddc, fn_71008cac70);
    InitProperty(&g_unk_7172731160, g_unk_7101a7ea58, g_unk_71726db788, "NextState", &base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object, fn_71008dbddc, fn_71008cac70);
    InitProperty(&g_unk_7172731188, g_unk_7101a7ea58, g_unk_71726db788, "ControlledByUsable", TypeOf<base::reflection::ValueType<bool>>(), fn_71008dbddc, fn_71008cac70);
    InitProperty(&g_unk_71727311b0, g_unk_7101a7ea58, g_unk_71726db788, "IsWet", TypeOf<base::reflection::ValueType<bool>>(), fn_71008dbddc, fn_71008cac70);
    InitProperty(&g_unk_71727311d8, g_unk_7101a7ea58, g_unk_71726db788, "FrozenDuringCooldown", TypeOf<base::reflection::ValueType<bool>>(), fn_71008dbddc, fn_71008cac70);
    InitId(&g_unk_7172731708.field_0x18, "door");
    InitPathId(&g_unk_7172731708.field_0x20, "props/genericdoor/mdoor_fireopened.wav");
    InitPathId(&g_unk_7172731708.field_0x28, "props/genericdoor/mdoor_fireclosed.wav");
    InitPathId(&g_unk_7172731708.field_0x30, "actors/props/door/fx/doorchargecharge_heatfx.bcptl");
    InitPathId(&g_unk_7172731708.field_0x38, "actors/props/door/fx/doorchargecharge_heatopenfx.bcptl");
    InitId(&g_unk_7172731708.field_0x40, "areafx");
    InitId(&g_unk_7172731708.field_0x48, "areaopenfx");
    InitClassIdFrom(&g_unk_7172731708.field_0x50, Kind_LIFE());
    InitId(&g_unk_7172731708.field_0x58, "sensor");
    InitId(&g_unk_7172731708.field_0x60, "sensorclose");
    InitId(&g_unk_7172731708.field_0x68, "sensorpresence");
    InitId(&g_unk_7172731708.field_0x70, "closed");
    InitId(&g_unk_7172731708.field_0x78, "opened");
    InitId(&g_unk_7172731708.field_0x80, "frozen");
    InitId(&g_unk_7172731708.field_0x88, "sabotoru_nest_slime_R");
    InitId(&g_unk_7172731708.field_0x90, "sabotoru_nest_slime_L");
    InitId(&g_unk_7172731708.field_0x98, "sabotoru_nest_eggs_R");
    InitId(&g_unk_7172731708.field_0xa0, "sabotoru_nest_eggs_L");
    InitId(&g_unk_7172731708.field_0xa8, "eggs");
    InitEnum(&base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object, "CDoorLifeComponent::SState", fn_71008caef4, fn_71008cace8, g_unk_7172731318, &g_unk_7172731320, fn_71008dbb84, &g_unk_7172731340, fn_71008dbb90);
    fn_71008cb078();
    fn_710009ec00(g_unk_7172731360, g_unk_7172731708.field_0x3f0);
    fn_71008cd2c8();
    fn_710009ec00(g_unk_7172731361, g_unk_7172731708.field_0x528);
    InitTunable(&g_tunable_door_life_component, fn_7100136ecc, g_unk_7101a7eab0, fn_7100075104);
    new (&g_unk_71727313a4) UnkStruct_71727313a4(CColor4F(1.0f, 0.8f, 0.05f, 1.0f), CColor4F(1.0f, 0.0f, 0.0f, 0.0f), CColor4F(0.07f, 0.02f, 0.0f, 1.0f));
    new (&g_unk_71727313d4) UnkStruct_71727313a4(CColor4F(0.001f, 0.001f, 0.001f, 0.0f), CColor4F(1.0f, 0.0f, 0.0f, 1.0f), CColor4F(0.003f, 0.003f, 0.003f, 1.0f));
    new (&g_unk_7172731404) UnkStruct_71727313a4(CColor4F(0.01f, 0.01f, 0.01f, 1.0f), CColor4F(1.0f, 0.0f, 0.0f, 0.0f), CColor4F(0.07f, 0.07f, 0.07f, 1.0f));
    fn_71008ce190(&g_unk_7172731438);
    __cxa_atexit(fn_71008ce35c, &g_unk_7172731438, g_unk_7101a19000);
}
