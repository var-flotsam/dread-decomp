// Static initialiser of the unit of the CScourgeTongueSlashAttack::EState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_710069cd80 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    StrIdBase field_0x38;
    StrIdBase field_0x40;
    StrIdBase field_0x48;
    u8 field_0x50[8];
};
extern UnkStatics_710069cd80 g_unk_7172704928 __attribute__((visibility("hidden")));
extern char g_unk_71727047c0[];
namespace CScourgeTongueSlashAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CScourgeTongueSlashAttack::EState, UnkEnumType>::object asm("g_unk_71727047c8");
void fn_710069a57c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_710069a250();
extern char g_unk_71727048e0[];
extern TypeConverter g_unk_71727048e8;
extern TypeConverter g_unk_7172704908;
void fn_710069c7cc(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710069c7d8(void* dst, const void* src) __attribute__((visibility("hidden")));

void CScourgeTongueSlashAttack_InitStatics() {
    InitHeaderIds(&g_unk_7172704928.ids);
    fn_7100699fd4();
    fn_710009ec00(g_unk_71727047c0, g_unk_7172704928.field_0x50);
    InitEnum(&base::reflection::TypeObject<CScourgeTongueSlashAttack::EState, UnkEnumType>::object, "CScourgeTongueSlashAttack::EState", fn_710069a57c, fn_710069a250,
             g_unk_71727048e0, &g_unk_71727048e8, fn_710069c7cc, &g_unk_7172704908, fn_710069c7d8);
    InitId(&g_unk_7172704928.field_0x20, "tongue_slash_attack_init");
    InitId(&g_unk_7172704928.field_0x28, "tongue_slash_attack_1");
    InitId(&g_unk_7172704928.field_0x30, "tongue_slash_attack_straight_1");
    InitId(&g_unk_7172704928.field_0x38, "tongue_slash_attack_reversearc_1");
    InitId(&g_unk_7172704928.field_0x40, "TongueBreakableTileBlocker");
    InitId(&g_unk_7172704928.field_0x48, "TongueBreakableTileBlocker");
}
