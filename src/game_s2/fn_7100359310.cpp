// Static initialiser of the unit of the EInputAimDir.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../game_s7/UnkStaticInitS7.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkTU437.h"
#include "base/reflection/TypeObject.h"
#include "game/UnkAimTunable.h"

using namespace unk_static_init;

struct UnkStatics_7100359310 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    StrIdBase field_0x38;
    StrIdBase field_0x40;
    u8 pad_0x48[0x180];
    u8 field_0x1c8[8];
    u8 pad_0x1d0[0x130];
    u8 field_0x300[8];
};
extern UnkStatics_7100359310 g_unk_71726b16a0 __attribute__((visibility("hidden")));
extern char g_unk_71726b1430[];
extern char g_unk_71726b1431[];
// UnkAimTunable is the full (packed) view of a tunable; fn_7100136ecc (game/UnkTUProperty.h) builds its base.
extern void* g_unk_7101a23c28[];
enum class EInputAimDir : s32;
template <> UnkEnumType base::reflection::TypeObject<EInputAimDir, UnkEnumType>::object asm("g_unk_71726b1508");
void fn_7100342d64(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100342a38();
extern char g_unk_71726b1620[];
extern TypeConverter g_unk_71726b1628;
extern TypeConverter g_unk_71726b1648;
void fn_7100353968(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100353974(void* dst, const void* src) __attribute__((visibility("hidden")));

void EInputAimDir_InitStatics() {
    InitHeaderIds(&g_unk_71726b16a0.ids);
    InitId(&g_unk_71726b16a0.field_0x18, "MELEE_COUNTER");
    InitId(&g_unk_71726b16a0.field_0x20, "MELEE");
    InitId(&g_unk_71726b16a0.field_0x28, "diss");
    InitId(&g_unk_71726b16a0.field_0x30, "SPRCHARGE_WEAPON_BOOST");
    InitId(&g_unk_71726b16a0.field_0x38, "SPRSHOT_WEAPON_BOOST");
    InitId(&g_unk_71726b16a0.field_0x40, "AutoLockOn");
    fn_710033ff68();
    fn_710009ec00(g_unk_71726b1430, g_unk_71726b16a0.field_0x1c8);
    fn_71003412a0();
    fn_710009ec00(g_unk_71726b1431, g_unk_71726b16a0.field_0x300);
    {
        UnkAimTunable* t = reinterpret_cast<UnkAimTunable*>(&g_tunable_aim);
        fn_7100136ecc(reinterpret_cast<UnkTunable*>(t));
        t->vtable = g_unk_7101a23c28 + 2;
        t->field_0x24 = 0;
        t->field_0x2c = 0;
        t->field_0x34 = 0;
        t->field_0x3c = 0;
        t->field_0x44 = 0;
        t->field_0x4c = 0;
        t->field_0x54 = 0;
        t->field_0x64 = 0;
        t->field_0x6c = 0;
        t->field_0x74 = 0;
        t->field_0x7c = 0;
        t->field_0x84 = 0;
        t->field_0x8c = 0;
        __cxa_atexit(fn_7100075104, t, g_unk_7101a19000);
    }
    InitEnum(&base::reflection::TypeObject<EInputAimDir, UnkEnumType>::object, "EInputAimDir", fn_7100342d64, fn_7100342a38,
             g_unk_71726b1620, &g_unk_71726b1628, fn_7100353968, &g_unk_71726b1648, fn_7100353974);
}
