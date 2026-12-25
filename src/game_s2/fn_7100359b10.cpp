// Static initialiser of the unit of the EAimDirection.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../game_s7/UnkStaticInitS7.h"
#include "../game_s7/UnkStatics_7100359b10.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

extern UnkStatics_7100359b10 g_unk_71726b1c38 __attribute__((visibility("hidden")));
enum class EAimDirection : s32;
template <> UnkEnumType base::reflection::TypeObject<EAimDirection, UnkEnumType>::object asm("g_type_EAimDirection");
void fn_71003598f8(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_710035962c();
extern char g_unk_71726b1bf0[];
extern TypeConverter g_unk_71726b1bf8;
extern TypeConverter g_unk_71726b1c18;
void fn_7100359a78(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100359a84(void* dst, const void* src) __attribute__((visibility("hidden")));

void EAimDirection_InitStatics() {
    InitHeaderIds(&g_unk_71726b1c38.ids);
    InitEnum(&base::reflection::TypeObject<EAimDirection, UnkEnumType>::object, "EAimDirection", fn_71003598f8, fn_710035962c,
             g_unk_71726b1bf0, &g_unk_71726b1bf8, fn_7100359a78, &g_unk_71726b1c18, fn_7100359a84);
}
