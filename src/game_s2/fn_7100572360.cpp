// Static initialiser of the unit of the EEmmyAlertLevel, EGrabEmmySamusQTEMode.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../game_s7/UnkStaticInitS7.h"
#include "../game_s7/UnkStatics_7100572360.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

extern UnkStatics_7100572360 g_unk_71726e3390 __attribute__((visibility("hidden")));
enum class EEmmyAlertLevel : s32;
template <> UnkEnumType base::reflection::TypeObject<EEmmyAlertLevel, UnkEnumType>::object asm("g_unk_71726e30d0");
void fn_7100571cc4(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100571b18();
extern char g_unk_71726e31e8[];
extern TypeConverter g_unk_71726e31f0;
extern TypeConverter g_unk_71726e3210;
void fn_710057223c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100572248(void* dst, const void* src) __attribute__((visibility("hidden")));
enum class EGrabEmmySamusQTEMode : s32;
template <> UnkEnumType base::reflection::TypeObject<EGrabEmmySamusQTEMode, UnkEnumType>::object asm("g_unk_71726e3230");
void fn_7100571f90(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100571e44();
extern char g_unk_71726e3348[];
extern TypeConverter g_unk_71726e3350;
extern TypeConverter g_unk_71726e3370;
void fn_7100572254(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100572260(void* dst, const void* src) __attribute__((visibility("hidden")));

void InitStatics_EEmmyAlertLevel_EGrabEmmySamusQTEMode() {
    InitHeaderIds(&g_unk_71726e3390.ids);
    InitEnum(&base::reflection::TypeObject<EEmmyAlertLevel, UnkEnumType>::object, "EEmmyAlertLevel", fn_7100571cc4, fn_7100571b18,
             g_unk_71726e31e8, &g_unk_71726e31f0, fn_710057223c, &g_unk_71726e3210, fn_7100572248);
    InitEnum(&base::reflection::TypeObject<EGrabEmmySamusQTEMode, UnkEnumType>::object, "EGrabEmmySamusQTEMode", fn_7100571f90, fn_7100571e44,
             g_unk_71726e3348, &g_unk_71726e3350, fn_7100572254, &g_unk_71726e3370, fn_7100572260);
}
