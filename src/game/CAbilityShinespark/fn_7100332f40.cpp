// Static initialiser of the unit of the EShinesparkTravellingDirection, TShinesparkTravellingDirectionFlagSet, ECoolShinesparkSituation, TCoolShinesparkSituation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkTUProperty.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_7100332f40 {
    HeaderIds ids;
    u8 pad_0x18[0x10];
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    StrIdBase field_0x38;
    StrIdBase field_0x40;
    StrIdBase field_0x48;
    StrIdBase field_0x50;
    StrIdBase field_0x58;
    u8 field_0x60[8];
    u8 pad_0x68[0x130];
    u8 field_0x198[8];
};
extern UnkStatics_7100332f40 g_unk_71726b0970 __attribute__((visibility("hidden")));
extern char g_unk_71726b0370[];
extern char g_unk_71726b0371[];
extern void* g_unk_7101a23448[];
enum class EShinesparkTravellingDirection : s32;
template <> UnkEnumType base::reflection::TypeObject<EShinesparkTravellingDirection, UnkEnumType>::object asm("g_type_EShinesparkTravellingDirection");
void fn_7100327688(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71003272fc();
extern char g_unk_71726b0528[];
extern TypeConverter g_unk_71726b0530;
extern TypeConverter g_unk_71726b0550;
void fn_710033181c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100331828(void* dst, const void* src) __attribute__((visibility("hidden")));
struct TShinesparkTravellingDirectionFlagSet;
template <> UnkEnumType base::reflection::TypeObject<TShinesparkTravellingDirectionFlagSet, UnkEnumType>::object asm("g_type_TShinesparkTravellingDirectionFlagSet");
void fn_7100327808(UnkEnumType* type, const CStrId& name, void* arg);
extern char g_unk_71726b0660[];
extern TypeConverter g_unk_71726b0668;
extern TypeConverter g_unk_71726b0688;
void fn_7100331834(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100331840(void* dst, const void* src) __attribute__((visibility("hidden")));
enum class ECoolShinesparkSituation : s32;
template <> UnkEnumType base::reflection::TypeObject<ECoolShinesparkSituation, UnkEnumType>::object asm("g_type_ECoolShinesparkSituation");
void fn_7100327a44(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100327958();
extern char g_unk_71726b07c0[];
extern TypeConverter g_unk_71726b07c8;
extern TypeConverter g_unk_71726b07e8;
void fn_710033184c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100331858(void* dst, const void* src) __attribute__((visibility("hidden")));
struct TCoolShinesparkSituation;
template <> UnkEnumType base::reflection::TypeObject<TCoolShinesparkSituation, UnkEnumType>::object asm("g_type_TCoolShinesparkSituation");
void fn_7100327bc4(UnkEnumType* type, const CStrId& name, void* arg);
extern char g_unk_71726b08f8[];
extern TypeConverter g_unk_71726b0900;
extern TypeConverter g_unk_71726b0920;
void fn_7100331864(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100331870(void* dst, const void* src) __attribute__((visibility("hidden")));

void CAbilityShinespark_InitStatics() {
    InitHeaderIds(&g_unk_71726b0970.ids);
    fn_71003255a4();
    fn_710009ec00(g_unk_71726b0370, g_unk_71726b0970.field_0x60);
    fn_7100325824();
    fn_710009ec00(g_unk_71726b0371, g_unk_71726b0970.field_0x198);
    InitTunable(&g_tunable_ability_shinespark, fn_7100136ecc, g_unk_7101a23448, fn_7100075104);
    InitEnum(&base::reflection::TypeObject<EShinesparkTravellingDirection, UnkEnumType>::object, "EShinesparkTravellingDirection", fn_7100327688, fn_71003272fc, g_unk_71726b0528, &g_unk_71726b0530, fn_710033181c, &g_unk_71726b0550, fn_7100331828);
    InitFlagSet(&base::reflection::TypeObject<TShinesparkTravellingDirectionFlagSet, UnkEnumType>::object, "TShinesparkTravellingDirectionFlagSet", fn_7100327808, fn_710009a368, g_unk_71726b0660, TypeOf<base::reflection::ValueType<u32>>, &g_unk_71726b0668, fn_7100331834, &g_unk_71726b0688, fn_7100331840);
    InitEnum(&base::reflection::TypeObject<ECoolShinesparkSituation, UnkEnumType>::object, "ECoolShinesparkSituation", fn_7100327a44, fn_7100327958, g_unk_71726b07c0, &g_unk_71726b07c8, fn_710033184c, &g_unk_71726b07e8, fn_7100331858);
    InitFlagSet(&base::reflection::TypeObject<TCoolShinesparkSituation, UnkEnumType>::object, "TCoolShinesparkSituation", fn_7100327bc4, fn_710009a368, g_unk_71726b08f8, TypeOf<base::reflection::ValueType<u32>>, &g_unk_71726b0900, fn_7100331864, &g_unk_71726b0920, fn_7100331870);
    InitId(&g_unk_71726b0970.field_0x28, "Shinespark");
    InitId(&g_unk_71726b0970.field_0x30, "CharacterShinespark");
    InitId(&g_unk_71726b0970.field_0x38, "CharacterNotSupported");
    InitId(&g_unk_71726b0970.field_0x40, "Shinespark");
    InitId(&g_unk_71726b0970.field_0x48, "SPIDER_IMPULSE_END");
    InitId(&g_unk_71726b0970.field_0x50, "ShinesparkCollisionAngle");
    InitId(&g_unk_71726b0970.field_0x58, "ShinesparkLaunchAngle");
}
