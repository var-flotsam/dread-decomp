// Static initialiser of the unit of the EFollowPathRotationMode, EFollowInPathOrientation enums.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71006f7e70 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    u8 field_0x20[8];
};
extern UnkStatics_71006f7e70 g_unk_717270cbc8 __attribute__((visibility("hidden")));
enum class EFollowPathRotationMode : s32;
template <> UnkEnumType base::reflection::TypeObject<EFollowPathRotationMode, UnkEnumType>::object asm("g_type_EFollowPathRotationMode");
void fn_71006f5aac(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006f57e0();
extern char g_unk_717270ca18[];
extern TypeConverter g_unk_717270ca20;
extern TypeConverter g_unk_717270ca40;
void fn_71006f7934(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006f7940(void* dst, const void* src) __attribute__((visibility("hidden")));
enum class EFollowInPathOrientation : s32;
template <> UnkEnumType base::reflection::TypeObject<EFollowInPathOrientation, UnkEnumType>::object asm("g_unk_717270ca60");
void fn_71006f5e38(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006f5c2c();
extern char g_unk_717270cb78[];
extern TypeConverter g_unk_717270cb80;
extern TypeConverter g_unk_717270cba0;
void fn_71006f794c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006f7958(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_717270cbc0[];

void CCharClassAINavigationComponent_InitStatics() {
    InitHeaderIds(&g_unk_717270cbc8.ids);
    InitEnum(&base::reflection::TypeObject<EFollowPathRotationMode, UnkEnumType>::object, "EFollowPathRotationMode", fn_71006f5aac, fn_71006f57e0,
             g_unk_717270ca18, &g_unk_717270ca20, fn_71006f7934, &g_unk_717270ca40, fn_71006f7940);
    InitEnum(&base::reflection::TypeObject<EFollowInPathOrientation, UnkEnumType>::object, "EFollowInPathOrientation", fn_71006f5e38, fn_71006f5c2c,
             g_unk_717270cb78, &g_unk_717270cb80, fn_71006f794c, &g_unk_717270cba0, fn_71006f7958);
    fn_71006f5fbc();
    fn_710009ec00(g_unk_717270cbc0, g_unk_717270cbc8.field_0x20);
}
