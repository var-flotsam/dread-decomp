// Copies of fn_7100572360 (src/game_s2/fn_7100572360.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_71008c18b0, fn_7100217bb0.
// Static initialiser of the unit of the EEmmyAlertLevel, EGrabEmmySamusQTEMode.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../game_s7/UnkStaticInitS7.h"
#include "UnkStatics_7100572360.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

extern UnkStatics_7100572360 g_unk_71727306e0 __attribute__((visibility("hidden")));
extern UnkStatics_7100572360 g_unk_716e599400 __attribute__((visibility("hidden")));
enum class EDamageType : s32;
template <> UnkEnumType base::reflection::TypeObject<EDamageType, UnkEnumType>::object asm("g_type_EDamageType");
namespace engine::utils { enum class EMaterialConstantColor : s32; }
template <> UnkEnumType base::reflection::TypeObject<engine::utils::EMaterialConstantColor, UnkEnumType>::object asm("g_type_engine_utils_EMaterialConstantColor");
void fn_7100571cc4(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71008c04fc();
void fn_710021701c();
extern char g_unk_7172730538[];
extern char g_unk_716e599258[];
extern TypeConverter g_unk_7172730540;
extern TypeConverter g_unk_716e599260;
extern TypeConverter g_unk_7172730560;
extern TypeConverter g_unk_716e599280;
void fn_71008c1798(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100217a94(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71008c17a4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100217aa0(void* dst, const void* src) __attribute__((visibility("hidden")));
enum class EForcedDamageMode : s32;
template <> UnkEnumType base::reflection::TypeObject<EForcedDamageMode, UnkEnumType>::object asm("g_type_EForcedDamageMode");
namespace engine::utils { enum class ELightPreset : s32; }
template <> UnkEnumType base::reflection::TypeObject<engine::utils::ELightPreset, UnkEnumType>::object asm("g_type_engine_utils_ELightPreset");
void fn_7100571f90(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71008c0948();
void fn_7100217648();
extern char g_unk_7172730698[];
extern char g_unk_716e5993b8[];
extern TypeConverter g_unk_71727306a0;
extern TypeConverter g_unk_716e5993c0;
extern TypeConverter g_unk_71727306c0;
extern TypeConverter g_unk_716e5993e0;
void fn_71008c17b0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100217aac(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71008c17bc(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100217ab8(void* dst, const void* src) __attribute__((visibility("hidden")));

void fn_71008c07c8(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71008c0af4(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71002174c8(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100217914(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void InitEDamageTypeAndEForcedDamageModeStatics() {
    InitHeaderIds(&g_unk_71727306e0.ids);
    InitEnum(&base::reflection::TypeObject<EDamageType, UnkEnumType>::object, "EDamageType", fn_71008c07c8, fn_71008c04fc,
             g_unk_7172730538, &g_unk_7172730540, fn_71008c1798, &g_unk_7172730560, fn_71008c17a4);
    InitEnum(&base::reflection::TypeObject<EForcedDamageMode, UnkEnumType>::object, "EForcedDamageMode", fn_71008c0af4, fn_71008c0948,
             g_unk_7172730698, &g_unk_71727306a0, fn_71008c17b0, &g_unk_71727306c0, fn_71008c17bc);
}

void InitMaterialConstantColorAndLightPresetStatics() {
    InitHeaderIds(&g_unk_716e599400.ids);
    InitEnum(&base::reflection::TypeObject<engine::utils::EMaterialConstantColor, UnkEnumType>::object, "engine::utils::EMaterialConstantColor", fn_71002174c8, fn_710021701c,
             g_unk_716e599258, &g_unk_716e599260, fn_7100217a94, &g_unk_716e599280, fn_7100217aa0);
    InitEnum(&base::reflection::TypeObject<engine::utils::ELightPreset, UnkEnumType>::object, "engine::utils::ELightPreset", fn_7100217914, fn_7100217648,
             g_unk_716e5993b8, &g_unk_716e5993c0, fn_7100217aac, &g_unk_716e5993e0, fn_7100217ab8);
}

