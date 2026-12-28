// Copies of fn_7100434c90 (src/game/CChozoCommanderKiGrabAttack/fn_7100434c90.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_7100a9a600.
// Static initialiser of the unit of CTrainUsableComponent and ETrainDirection.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

// The original's statics with the class type 0x10 bytes nearer.
struct UnkStatics_7100a9a600 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    u8 pad_0x28[0x8];
    u8 field_0x30[8];
};
extern UnkStatics_7100a9a600 g_unk_7172752d18 __attribute__((visibility("hidden")));
enum class ETrainDirection : s32;
template <> UnkEnumType base::reflection::TypeObject<ETrainDirection, UnkEnumType>::object asm("g_type_ETrainDirection");
void fn_710042fd24(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100a98a00();
extern char g_unk_7172752cc8[];
extern TypeConverter g_unk_7172752cd0;
extern TypeConverter g_unk_7172752cf0;
void fn_7100a9a480(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100a9a48c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_7172752d10[];

void fn_7100a98b4c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void CTrainUsableComponent_InitStatics() {
    InitHeaderIds(&g_unk_7172752d18.ids);
    InitId(&g_unk_7172752d18.field_0x18, "CTrainUsableComponent");
    InitId(&g_unk_7172752d18.field_0x20, "initopen");
    InitEnum(&base::reflection::TypeObject<ETrainDirection, UnkEnumType>::object, "ETrainDirection", fn_7100a98b4c, fn_7100a98a00,
             g_unk_7172752cc8, &g_unk_7172752cd0, fn_7100a9a480, &g_unk_7172752cf0, fn_7100a9a48c);
    fn_7100a98cd0();
    fn_710009ec00(g_unk_7172752d10, g_unk_7172752d18.field_0x30);
}

