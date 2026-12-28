// Static initialiser of the unit of the CCharClassFlockingSwarmControllerComponent::SRotationMode enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_7100732a50 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    u8 field_0x20[8];
};
extern UnkStatics_7100732a50 g_unk_7172710500 __attribute__((visibility("hidden")));
namespace CCharClassFlockingSwarmControllerComponent { enum class SRotationMode : s32; }
template <> UnkEnumType base::reflection::TypeObject<CCharClassFlockingSwarmControllerComponent::SRotationMode, UnkEnumType>::object asm("g_type_CCharClassFlockingSwarmControllerComponent_SRotationMode");
void fn_71007314ec(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71007313a0();
extern char g_unk_71727104b0[];
extern TypeConverter g_unk_71727104b8;
extern TypeConverter g_unk_71727104d8;
void fn_7100732900(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710073290c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71727104f8[];

void CCharClassFlockingSwarmControllerComponent_InitStatics() {
    InitHeaderIds(&g_unk_7172710500.ids);
    InitEnum(&base::reflection::TypeObject<CCharClassFlockingSwarmControllerComponent::SRotationMode, UnkEnumType>::object, "CCharClassFlockingSwarmControllerComponent::SRotationMode", fn_71007314ec, fn_71007313a0,
             g_unk_71727104b0, &g_unk_71727104b8, fn_7100732900, &g_unk_71727104d8, fn_710073290c);
    fn_7100731670();
    fn_710009ec00(g_unk_71727104f8, g_unk_7172710500.field_0x20);
}
