// Static initialiser of the unit of the CChozoWarriorXUltimateGrabAttack::SState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkTUProperty.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_710048c680 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    u8 pad_0x28[0x10];
    u8 field_0x38[8];
    u8 pad_0x40[0x130];
    u8 field_0x170[8];
};
extern UnkStatics_710048c680 g_unk_71726cf4d0 __attribute__((visibility("hidden")));
namespace CChozoWarriorXUltimateGrabAttack { enum class SState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CChozoWarriorXUltimateGrabAttack::SState, UnkEnumType>::object asm("g_unk_71726cf338");
void fn_7100486004(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100485a98();
extern char g_unk_71726cf450[];
extern TypeConverter g_unk_71726cf458;
extern TypeConverter g_unk_71726cf478;
void fn_710048a930(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710048a93c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726cf498[];
extern char g_unk_71726cf499[];
extern UnkTunable g_unk_71726cf4a0;
extern void* g_unk_7101a3b530[];

void CChozoWarriorXUltimateGrabAttack_InitStatics() {
    InitHeaderIds(&g_unk_71726cf4d0.ids);
    InitId(&g_unk_71726cf4d0.field_0x18, "ugrabsamuswarriorxintroground");
    InitId(&g_unk_71726cf4d0.field_0x20, "ugrabsamuswarriorxintrowall");
    InitEnum(&base::reflection::TypeObject<CChozoWarriorXUltimateGrabAttack::SState, UnkEnumType>::object, "CChozoWarriorXUltimateGrabAttack::SState", fn_7100486004, fn_7100485a98,
             g_unk_71726cf450, &g_unk_71726cf458, fn_710048a930, &g_unk_71726cf478, fn_710048a93c);
    fn_7100486188();
    fn_710009ec00(g_unk_71726cf498, g_unk_71726cf4d0.field_0x38);
    fn_7100486408();
    fn_710009ec00(g_unk_71726cf499, g_unk_71726cf4d0.field_0x170);
    InitTunable(&g_unk_71726cf4a0, fn_7100136ecc, g_unk_7101a3b530, fn_7100075104);
}
