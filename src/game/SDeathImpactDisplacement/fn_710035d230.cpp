// Static initialiser of the unit of the ECutPathMode, EXpawnAngPolicy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "../../game_s7/UnkStatics_710035d230.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/SDeathImpactDisplacement.h"

using namespace unk_static_init;
#include "base/reflection/TypeObject.h"
enum class ECutPathMode : s32;
template <> base::reflection::CType base::reflection::TypeObject<ECutPathMode>::object asm("g_unk_71726b1db0");
enum class EXpawnAngPolicy : s32;
template <> base::reflection::CType base::reflection::TypeObject<EXpawnAngPolicy>::object asm("g_unk_71726b1f10");

extern UnkStatics_710035d230 g_unk_71726b2078 __attribute__((visibility("hidden")));
void fn_710035c5fc(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_710035c4b0();
extern char g_unk_71726b1ec8[];
extern TypeConverter g_unk_71726b1ed0;
extern TypeConverter g_unk_71726b1ef0;
void fn_710035d094(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710035d0a0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710035c9e8(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_710035c77c();
extern char g_unk_71726b2028[];
extern TypeConverter g_unk_71726b2030;
extern TypeConverter g_unk_71726b2050;
void fn_710035d0ac(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710035d0b8(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726b2070[];

void SDeathImpactDisplacement_InitStatics() {
    InitHeaderIds(&g_unk_71726b2078.ids);
    InitEnum(&reinterpret_cast<UnkEnumType&>(base::reflection::TypeObject<ECutPathMode>::object), "ECutPathMode", fn_710035c5fc, fn_710035c4b0,
             g_unk_71726b1ec8, &g_unk_71726b1ed0, fn_710035d094, &g_unk_71726b1ef0, fn_710035d0a0);
    InitEnum(&reinterpret_cast<UnkEnumType&>(base::reflection::TypeObject<EXpawnAngPolicy>::object), "EXpawnAngPolicy", fn_710035c9e8, fn_710035c77c,
             g_unk_71726b2028, &g_unk_71726b2030, fn_710035d0ac, &g_unk_71726b2050, fn_710035d0b8);
    fn_710035cb6c();
    fn_710009ec00(g_unk_71726b2070, g_unk_71726b2078.field_0x20);
}
