// Static initialiser of the unit of the EJumpType.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71003bbc20 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    u8 pad_0x30[0x10];
    u8 field_0x40[8];
};
extern UnkStatics_71003bbc20 g_unk_71726bd8b0 __attribute__((visibility("hidden")));
enum class EJumpType : s32;
template <> UnkEnumType base::reflection::TypeObject<EJumpType, UnkEnumType>::object asm("g_type_EJumpType");
void fn_71003badfc(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71003bacb0();
extern char g_unk_71726bd860[];
extern TypeConverter g_unk_71726bd868;
extern TypeConverter g_unk_71726bd888;
void fn_71003bbaf4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71003bbb00(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726bd8a8[];

void CAutectorAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726bd8b0.ids);
    InitEnum(&base::reflection::TypeObject<EJumpType, UnkEnumType>::object, "EJumpType", fn_71003badfc, fn_71003bacb0,
             g_unk_71726bd860, &g_unk_71726bd868, fn_71003bbaf4, &g_unk_71726bd888, fn_71003bbb00);
    fn_71003baf80();
    fn_710009ec00(g_unk_71726bd8a8, g_unk_71726bd8b0.field_0x40);
    InitId(&g_unk_71726bd8b0.field_0x20, "HurtboxHidden");
    InitId(&g_unk_71726bd8b0.field_0x28, "Hurtbox");
}
