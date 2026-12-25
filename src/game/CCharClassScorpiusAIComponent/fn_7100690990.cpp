// Static initialiser of the unit of the EForceOpticCamouflageMode enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassScorpiusAIComponent.h"
#include "game/UnkTUProperty.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_7100690990 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    u8 pad_0x28[0x10];
    u8 field_0x38[8];
    u8 pad_0x40[0x130];
    u8 field_0x170[8];
};
extern UnkStatics_7100690990 g_unk_7172703f08 __attribute__((visibility("hidden")));
enum class EForceOpticCamouflageMode : s32;
template <> UnkEnumType base::reflection::TypeObject<EForceOpticCamouflageMode, UnkEnumType>::object asm("g_type_EForceOpticCamouflageMode");
void fn_710068de8c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_710068dce0();
extern char g_unk_7172703e38[];
extern TypeConverter g_unk_7172703e40;
extern TypeConverter g_unk_7172703e60;
void fn_71006907c4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006907d0(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_7172703e80[];
extern void* g_unk_7101a60f28[];
extern char g_unk_7172703ee9[];
extern StrIdBase g_unk_7172703ef0;

void CCharClassScorpiusAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_7172703f08.ids);
    InitId(&g_unk_7172703f08.field_0x18, "Life|CTunableCharClassLifeComponent");
    InitId(&g_unk_7172703f08.field_0x20, "fLifeScorpiusStage1");
    InitEnum(&base::reflection::TypeObject<EForceOpticCamouflageMode, UnkEnumType>::object, "EForceOpticCamouflageMode", fn_710068de8c, fn_710068dce0,
             g_unk_7172703e38, &g_unk_7172703e40, fn_71006907c4, &g_unk_7172703e60, fn_71006907d0);
    fn_710068e010();
    fn_710009ec00(g_unk_7172703e80, g_unk_7172703f08.field_0x38);
    InitTunable(&g_tunable_char_class_scorpius_ai_component, fn_7100136ecc, g_unk_7101a60f28, fn_7100075104);
    fn_710068f63c();
    fn_710009ec00(g_unk_7172703ee9, g_unk_7172703f08.field_0x170);
    InitId(&g_unk_7172703ef0, "STAGE_1");
    InitId(&g_unk_7172703ef8, "STAGE_2");
    InitId(&g_unk_7172703f00, "STAGE_3");
}
