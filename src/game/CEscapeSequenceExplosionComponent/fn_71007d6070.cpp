// Static initialiser of SmallExplosion's unit (with the CEscapeSequenceExplosionComponent::EExplosionType enum).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71007d6070 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    u8 field_0x38[8];
};
extern UnkStatics_71007d6070 g_unk_717271e2b0 __attribute__((visibility("hidden")));
namespace CEscapeSequenceExplosionComponent { enum class EExplosionType : s32; }
template <> UnkEnumType base::reflection::TypeObject<CEscapeSequenceExplosionComponent::EExplosionType, UnkEnumType>::object asm("g_type_CEscapeSequenceExplosionComponent_EExplosionType");
void fn_71007d573c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71007d5590();
extern char g_unk_717271e250[];
extern TypeConverter g_unk_717271e258;
extern TypeConverter g_unk_717271e278;
void fn_71007d5f58(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71007d5f64(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_717271e298[];

void CEscapeSequenceExplosionComponent_InitStatics() {
    InitHeaderIds(&g_unk_717271e2b0.ids);
    InitEnum(&base::reflection::TypeObject<CEscapeSequenceExplosionComponent::EExplosionType, UnkEnumType>::object, "CEscapeSequenceExplosionComponent::EExplosionType", fn_71007d573c, fn_71007d5590,
             g_unk_717271e250, &g_unk_717271e258, fn_71007d5f58, &g_unk_717271e278, fn_71007d5f64);
    fn_71007d58c0();
    fn_710009ec00(g_unk_717271e298, g_unk_717271e2b0.field_0x38);
    InitClassId(&g_unk_717271e2b0.field_0x20, "SmallExplosion");
    InitClassId(&g_unk_717271e2b0.field_0x28, "MidExplosion");
    InitClassId(&g_unk_717271e2b0.field_0x30, "BigExplosion");
}
