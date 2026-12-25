// Static initialiser of the unit of the CSluggerSpitAttack::EState enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/TypeObject.h"
#include "game/CSluggerSpitAttack.h"

using namespace unk_static_init;

struct UnkStatics_71006c4230 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    StrIdBase field_0x38;
    StrIdBase field_0x40;
    StrIdBase field_0x48;
    StrIdBase field_0x50;
    u8 field_0x58[8];
};
extern UnkStatics_71006c4230 g_unk_7172707ba0 __attribute__((visibility("hidden")));
extern char g_unk_7172707a28[];
namespace CSluggerSpitAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CSluggerSpitAttack::EState, UnkEnumType>::object asm("g_unk_7172707a30");
void fn_71006c06bc(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006c0450();
extern char g_unk_7172707b48[];
extern TypeConverter g_unk_7172707b50;
extern TypeConverter g_unk_7172707b70;
void fn_71006c3b84(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006c3b90(void* dst, const void* src) __attribute__((visibility("hidden")));

void CSluggerSpitAttack_InitStatics() {
    InitHeaderIds(&g_unk_7172707ba0.ids);
    fn_71006c01d4();
    fn_710009ec00(g_unk_7172707a28, g_unk_7172707ba0.field_0x58);
    InitEnum(&base::reflection::TypeObject<CSluggerSpitAttack::EState, UnkEnumType>::object, "CSluggerSpitAttack::EState", fn_71006c06bc, fn_71006c0450,
             g_unk_7172707b48, &g_unk_7172707b50, fn_71006c3b84, &g_unk_7172707b70, fn_71006c3b90);
    InitId(&g_unk_7172707ba0.field_0x20, "fAngle");
    InitId(&g_unk_7172707ba0.field_0x28, "relax");
    InitId(&g_unk_7172707ba0.field_0x30, "attack_acidball_fromwalk_init");
    InitId(&g_unk_7172707ba0.field_0x38, "attack_acidball_init");
    InitId(&g_unk_7172707ba0.field_0x40, "attack_acidball_fromwalk_turn_init");
    InitId(&g_unk_7172707ba0.field_0x48, "attack_acidball_turn_init");
    InitId(&g_unk_7172707ba0.field_0x50, "attack_acidball");
    g_unk_7172707b90 = g_unk_710164779c;
}
