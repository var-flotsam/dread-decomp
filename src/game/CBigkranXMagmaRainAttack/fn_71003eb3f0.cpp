// Static initialiser of the unit of the CBigkranXMagmaRainAttack::EState.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71003eb3f0 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    u8 field_0x28[8];
};
extern UnkStatics_71003eb3f0 g_unk_71726c1800 __attribute__((visibility("hidden")));
extern char g_unk_71726c1698[];
namespace CBigkranXMagmaRainAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CBigkranXMagmaRainAttack::EState, UnkEnumType>::object asm("g_unk_71726c16a0");
void fn_71003ea384(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71003ea178();
extern char g_unk_71726c17b8[];
extern TypeConverter g_unk_71726c17c0;
extern TypeConverter g_unk_71726c17e0;
void fn_71003eaf60(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71003eaf6c(void* dst, const void* src) __attribute__((visibility("hidden")));

void CBigkranXMagmaRainAttack_InitStatics() {
    InitHeaderIds(&g_unk_71726c1800.ids);
    fn_71003e9efc();
    fn_710009ec00(g_unk_71726c1698, g_unk_71726c1800.field_0x28);
    InitEnum(&base::reflection::TypeObject<CBigkranXMagmaRainAttack::EState, UnkEnumType>::object, "CBigkranXMagmaRainAttack::EState", fn_71003ea384, fn_71003ea178,
             g_unk_71726c17b8, &g_unk_71726c17c0, fn_71003eaf60, &g_unk_71726c17e0, fn_71003eaf6c);
    InitId(&g_unk_71726c1800.field_0x20, "attack_magmarain_attack-init");
}
