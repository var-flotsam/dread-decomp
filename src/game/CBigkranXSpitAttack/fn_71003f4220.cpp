// Static initialiser of the unit of the CBigkranXSpitAttack::EState.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/TypeObject.h"
#include "game/UnkWord12.h"

using namespace unk_static_init;

struct UnkStatics_71003f4220 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    u8 field_0x30[8];
};
extern UnkStatics_71003f4220 g_unk_71726c2868 __attribute__((visibility("hidden")));
extern char g_unk_71726c26f0[];
namespace CBigkranXSpitAttack { enum class EState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CBigkranXSpitAttack::EState, UnkEnumType>::object asm("g_unk_71726c26f8");
void fn_71003f127c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71003f1070();
extern char g_unk_71726c2810[];
extern TypeConverter g_unk_71726c2818;
extern TypeConverter g_unk_71726c2838;
void fn_71003f3ae8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71003f3af4(void* dst, const void* src) __attribute__((visibility("hidden")));
extern UnkWord12 g_unk_71726c2858;

void CBigkranXSpitAttack_InitStatics() {
    InitHeaderIds(&g_unk_71726c2868.ids);
    fn_71003f0df4();
    fn_710009ec00(g_unk_71726c26f0, g_unk_71726c2868.field_0x30);
    InitEnum(&base::reflection::TypeObject<CBigkranXSpitAttack::EState, UnkEnumType>::object, "CBigkranXSpitAttack::EState", fn_71003f127c, fn_71003f1070,
             g_unk_71726c2810, &g_unk_71726c2818, fn_71003f3ae8, &g_unk_71726c2838, fn_71003f3af4);
    InitId(&g_unk_71726c2868.field_0x20, "attack_magmarain_attack-init");
    InitId(&g_unk_71726c2868.field_0x28, "attack_magmarain_attack-init_fromrelax");
    const UnkWord12& zero = reinterpret_cast<const UnkWord12&>(g_unk_710164779c);  // copied as two words
    u64 a = zero.field_0x0;
    u32 b = zero.field_0x8;
    g_unk_71726c2858.field_0x0 = a;
    g_unk_71726c2858.field_0x8 = b;
}
