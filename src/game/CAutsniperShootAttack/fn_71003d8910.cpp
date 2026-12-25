// Static initialiser of the unit of the CAutsniperShootAttack::ELaserState, CAutsniperShootAttack::EAutsniperState.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71003d8910 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    UnkFilePathStrIdBase field_0x38;
    UnkFilePathStrIdBase field_0x40;
    UnkFilePathStrIdBase field_0x48;
    UnkFilePathStrIdBase field_0x50;
    StrIdBase field_0x58;
    StrIdBase field_0x60;
    u8 pad_0x68[0x10];
    u8 field_0x78[8];
};
extern UnkStatics_71003d8910 g_unk_71726bf7f8 __attribute__((visibility("hidden")));
extern char g_unk_71726bf530[];
namespace CAutsniperShootAttack { enum class ELaserState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CAutsniperShootAttack::ELaserState, UnkEnumType>::object asm("g_unk_71726bf538");
void fn_71003d32d0(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71003d2f44();
extern char g_unk_71726bf650[];
extern TypeConverter g_unk_71726bf658;
extern TypeConverter g_unk_71726bf678;
void fn_71003d8448(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71003d8454(void* dst, const void* src) __attribute__((visibility("hidden")));
namespace CAutsniperShootAttack { enum class EAutsniperState : s32; }
template <> UnkEnumType base::reflection::TypeObject<CAutsniperShootAttack::EAutsniperState, UnkEnumType>::object asm("g_unk_71726bf698");
void fn_71003d35fc(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71003d3450();
extern char g_unk_71726bf7b0[];
extern TypeConverter g_unk_71726bf7b8;
extern TypeConverter g_unk_71726bf7d8;
void fn_71003d8460(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71003d846c(void* dst, const void* src) __attribute__((visibility("hidden")));

void CAutsniperShootAttack_InitStatics() {
    InitHeaderIds(&g_unk_71726bf7f8.ids);
    fn_71003d2cd4();
    fn_710009ec00(g_unk_71726bf530, g_unk_71726bf7f8.field_0x78);
    InitEnum(&base::reflection::TypeObject<CAutsniperShootAttack::ELaserState, UnkEnumType>::object, "CAutsniperShootAttack::ELaserState", fn_71003d32d0, fn_71003d2f44, g_unk_71726bf650, &g_unk_71726bf658, fn_71003d8448, &g_unk_71726bf678, fn_71003d8454);
    InitEnum(&base::reflection::TypeObject<CAutsniperShootAttack::EAutsniperState, UnkEnumType>::object, "CAutsniperShootAttack::EAutsniperState", fn_71003d35fc, fn_71003d3450, g_unk_71726bf7b0, &g_unk_71726bf7b8, fn_71003d8460, &g_unk_71726bf7d8, fn_71003d846c);
    InitId(&g_unk_71726bf7f8.field_0x20, "CannonMixer");
    InitId(&g_unk_71726bf7f8.field_0x28, "Aim");
    InitId(&g_unk_71726bf7f8.field_0x30, "Shoot");
    InitPathId(&g_unk_71726bf7f8.field_0x38, "actors/autsniper/autsniper_loop_charge_laser.wav");
    InitPathId(&g_unk_71726bf7f8.field_0x40, "actors/autsniper/walk_slowly_loop_01.wav");
    InitPathId(&g_unk_71726bf7f8.field_0x48, "actors/characters/autsniper/fx/autimpact.bcptl");
    InitPathId(&g_unk_71726bf7f8.field_0x50, "actors/characters/autsniper/fx/autlaser.bcptl");
    InitId(&g_unk_71726bf7f8.field_0x58, "Shoot");
    InitId(&g_unk_71726bf7f8.field_0x60, "AutsniperLaserDamageID");
}
